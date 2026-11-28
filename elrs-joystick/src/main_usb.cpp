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
#include "crsf.h"

static const int PIN_CRSF_RX = 13;
static const int PIN_CRSF_TX = 12;
static const int PIN_RGB = 48;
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

// CRSF 172..1811 (center 992) -> -32767..32767
static int16_t toAxis(uint16_t v) {
  int32_t x = ((int32_t)v - crsf::CENTER) * 32767 / 820;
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
  crsf::centerAll();

  Serial1.setRxBufferSize(1024);
  Serial1.begin(crsf::BAUD, SERIAL_8N1, PIN_CRSF_RX, PIN_CRSF_TX);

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
  while (Serial1.available()) crsf::feed((uint8_t)Serial1.read());

  uint32_t now = millis();
  bool linkUp = crsf::linkUp(LINK_TIMEOUT_MS);

  static uint32_t lastSendMs = 0;
  static bool wasUp = false;

  // Link lost: center everything so the sim doesn't run away
  if (!linkUp && wasUp) crsf::centerAll();
  wasUp = linkUp;

  // Send on new data, plus a keepalive every 20 ms
  if (crsf::newChannels || now - lastSendMs >= 20) {
    GamepadReport r;
    for (int i = 0; i < 8; i++) r.axes[i] = toAxis(crsf::channels[i]);
    r.buttons = crsf::buttonBits();
    if (gamepad.send(r)) {
      crsf::newChannels = false;
      lastSendMs = now;
    }
  }

  setLed(linkUp ? 0 : 16, linkUp ? 16 : 0, 0);

  static uint32_t lastLogMs = 0;
  if (Serial && now - lastLogMs >= 1000) {
    lastLogMs = now;
    Serial.printf("link=%s frames=%lu crcErr=%lu ch1-4=%u %u %u %u\n", linkUp ? "UP" : "DOWN",
                  (unsigned long)crsf::frameCount, (unsigned long)crsf::crcErrors,
                  crsf::channels[0], crsf::channels[1], crsf::channels[2], crsf::channels[3]);
  }
}
