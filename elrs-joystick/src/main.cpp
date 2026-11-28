// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 BlindingBright
//
// ELRS (CRSF) receiver -> USB HID gamepad
// Target: ESP32-S3 SuperMini
//
// Wiring:
//   EP2 5V  -> SuperMini 5V
//   EP2 GND -> SuperMini GND
//   EP2 TX  -> GPIO 13 (ESP RX)
//   EP2 RX  -> GPIO 12 (ESP TX, optional)
//
// Mapping:
//   CH1..CH8  -> 8 axes (X, Y, Z, Rx, Ry, Rz, Slider, Dial), 16-bit
//   CH9..CH16 -> buttons 1..8 (pressed when channel is above center)
//   CH5..CH8  -> buttons 9..12 as well (switches on AUX1..AUX4 show up as buttons too)
//
// Onboard RGB LED (GPIO 48): green = link OK, red = no CRSF data.

#include <Arduino.h>
#include "USB.h"
#include "USBHID.h"

static const int PIN_CRSF_RX = 13;
static const int PIN_CRSF_TX = 12;
static const int PIN_RGB = 48;
static const uint32_t CRSF_BAUD = 420000;
static const uint32_t LINK_TIMEOUT_MS = 500;

// ---------- HID gamepad with 8 x 16-bit axes + 16 buttons ----------

static const uint8_t REPORT_ID = 1;

static const uint8_t report_descriptor[] = {
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x05,        // Usage (Gamepad)
    0xA1, 0x01,        // Collection (Application)
    0x85, REPORT_ID,   //   Report ID
    0x05, 0x01,        //   Usage Page (Generic Desktop)
    0x09, 0x30,        //   X
    0x09, 0x31,        //   Y
    0x09, 0x32,        //   Z
    0x09, 0x33,        //   Rx
    0x09, 0x34,        //   Ry
    0x09, 0x35,        //   Rz
    0x09, 0x36,        //   Slider
    0x09, 0x37,        //   Dial
    0x16, 0x01, 0x80,  //   Logical Min (-32767)
    0x26, 0xFF, 0x7F,  //   Logical Max (32767)
    0x75, 0x10,        //   Report Size (16)
    0x95, 0x08,        //   Report Count (8)
    0x81, 0x02,        //   Input (Data, Var, Abs)
    0x05, 0x09,        //   Usage Page (Button)
    0x19, 0x01,        //   Usage Min (1)
    0x29, 0x10,        //   Usage Max (16)
    0x15, 0x00,        //   Logical Min (0)
    0x25, 0x01,        //   Logical Max (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x10,        //   Report Count (16)
    0x81, 0x02,        //   Input (Data, Var, Abs)
    0xC0               // End Collection
};

struct __attribute__((packed)) GamepadReport {
  int16_t axes[8];
  uint16_t buttons;
};

class ElrsGamepad : public USBHIDDevice {
 public:
  ElrsGamepad() {
    static bool added = false;
    if (!added) {
      added = true;
      hid.addDevice(this, sizeof(report_descriptor));
    }
  }
  void begin() { hid.begin(); }
  uint16_t _onGetDescriptor(uint8_t *dst) override {
    memcpy(dst, report_descriptor, sizeof(report_descriptor));
    return sizeof(report_descriptor);
  }
  bool send(const GamepadReport &r) {
    if (!hid.ready()) return false;
    return hid.SendReport(REPORT_ID, &r, sizeof(r));
  }

 private:
  USBHID hid;
};

ElrsGamepad gamepad;

// ---------- CRSF parser ----------

static const uint8_t CRSF_TYPE_RC_CHANNELS = 0x16;
static const uint8_t CRSF_MAX_FRAME = 64;

static uint8_t crc8_d5(const uint8_t *data, uint8_t len) {
  uint8_t crc = 0;
  for (uint8_t i = 0; i < len; i++) {
    crc ^= data[i];
    for (uint8_t b = 0; b < 8; b++) crc = (crc & 0x80) ? (crc << 1) ^ 0xD5 : (crc << 1);
  }
  return crc;
}

static uint16_t channels[16];
static volatile bool newChannels = false;
static uint32_t lastFrameMs = 0;
static uint32_t frameCount = 0, crcErrors = 0;

static void decodeChannels(const uint8_t *p) {
  // 16 channels x 11 bits, little-endian bit packing
  uint32_t bits = 0;
  uint8_t bitCount = 0, ch = 0;
  for (uint8_t i = 0; i < 22 && ch < 16; i++) {
    bits |= (uint32_t)p[i] << bitCount;
    bitCount += 8;
    while (bitCount >= 11 && ch < 16) {
      channels[ch++] = bits & 0x7FF;
      bits >>= 11;
      bitCount -= 11;
    }
  }
  newChannels = true;
}

static void crsfFeed(uint8_t c) {
  static uint8_t buf[CRSF_MAX_FRAME];
  static uint8_t pos = 0;

  if (pos == 0) {
    // Sync byte: 0xC8 (to FC), 0xEE/0xEA also seen
    if (c == 0xC8 || c == 0xEE || c == 0xEA) buf[pos++] = c;
    return;
  }
  if (pos == 1) {
    if (c < 2 || c > CRSF_MAX_FRAME - 2) { pos = 0; return; }
    buf[pos++] = c;
    return;
  }
  buf[pos++] = c;
  uint8_t frameLen = buf[1] + 2;  // sync + len + (type..crc)
  if (pos < frameLen) return;

  // buf[2..frameLen-2] = type + payload, buf[frameLen-1] = crc
  if (crc8_d5(&buf[2], buf[1] - 1) == buf[frameLen - 1]) {
    if (buf[2] == CRSF_TYPE_RC_CHANNELS && buf[1] == 24) {
      decodeChannels(&buf[3]);
      lastFrameMs = millis();
      frameCount++;
    }
  } else {
    crcErrors++;
  }
  pos = 0;
}

// CRSF 172..1811 (center 992) -> -32767..32767
static int16_t toAxis(uint16_t v) {
  int32_t x = ((int32_t)v - 992) * 32767 / 820;
  if (x > 32767) x = 32767;
  if (x < -32767) x = -32767;
  return (int16_t)x;
}

static void setLed(uint8_t r, uint8_t g, uint8_t b) {
  static uint32_t last = 0xFFFFFFFF;
  uint32_t now = (r << 16) | (g << 8) | b;
  if (now == last) return;
  last = now;
  neopixelWrite(PIN_RGB, r, g, b);
}

void setup() {
  for (int i = 0; i < 16; i++) channels[i] = 992;

  Serial1.setRxBufferSize(1024);
  Serial1.begin(CRSF_BAUD, SERIAL_8N1, PIN_CRSF_RX, PIN_CRSF_TX);

  USB.VID(0x303A);  // Espressif VID
  USB.PID(0x8E1E);
  USB.productName("ELRS USB Joystick");
  USB.manufacturerName("DIY");
  gamepad.begin();
  Serial.begin(115200);
  USB.begin();

  setLed(16, 0, 0);
}

void loop() {
  while (Serial1.available()) crsfFeed((uint8_t)Serial1.read());

  uint32_t now = millis();
  bool linkUp = lastFrameMs != 0 && (now - lastFrameMs) < LINK_TIMEOUT_MS;

  static uint32_t lastSendMs = 0;
  static bool wasUp = false;

  if (!linkUp && wasUp) {
    // Link lost: center everything so the sim doesn't run away
    for (int i = 0; i < 16; i++) channels[i] = 992;
    newChannels = true;
  }
  wasUp = linkUp;

  // Send on new data, plus a keepalive every 20 ms
  if (newChannels || now - lastSendMs >= 20) {
    GamepadReport r;
    for (int i = 0; i < 8; i++) r.axes[i] = toAxis(channels[i]);
    uint16_t btn = 0;
    for (int i = 0; i < 8; i++)
      if (channels[8 + i] > 1100) btn |= (1u << i);   // CH9..CH16
    for (int i = 0; i < 4; i++)
      if (channels[4 + i] > 1100) btn |= (1u << (8 + i));  // CH5..CH8
    r.buttons = btn;
    if (gamepad.send(r)) {
      newChannels = false;
      lastSendMs = now;
    }
  }

  setLed(linkUp ? 0 : 16, linkUp ? 16 : 0, 0);

  static uint32_t lastLogMs = 0;
  if (Serial && now - lastLogMs >= 1000) {
    lastLogMs = now;
    Serial.printf("link=%s frames=%lu crcErr=%lu ch1-4=%u %u %u %u\n", linkUp ? "UP" : "DOWN",
                  (unsigned long)frameCount, (unsigned long)crcErrors, channels[0], channels[1],
                  channels[2], channels[3]);
  }
}
