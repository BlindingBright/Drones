// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 BlindingBright
//
// ELRS (CRSF) receiver -> Bluetooth LE HID gamepad
// Target: ESP32-C3 SuperMini
//
// Wiring:
//   EP2 5V  -> SuperMini 5V
//   EP2 GND -> SuperMini GND
//   EP2 TX  -> GPIO 3 or GPIO 4
//   EP2 RX  -> the other one (optional)
//   Either way round works: until CRSF frames arrive, the firmware swaps the
//   UART RX/TX between GPIO 3 and 4 every second and keeps whichever one hears the receiver.
//
// Mapping (same as the USB build):
//   CH1..CH8  -> 8 axes (X, Y, Z, Rx, Ry, Rz, Slider 1, Slider 2), 16-bit
//   CH9..CH16 -> buttons 1..8, CH5..CH8 -> buttons 9..12
//
// Blue LED (GPIO 8, active low):
//   fast blink = waiting for Bluetooth pairing/connection
//   slow blink = Bluetooth connected, no data from the receiver
//   solid on   = Bluetooth connected and receiver link up

#include <Arduino.h>
#include <BleGamepad.h>
#include "crsf.h"

static const int PIN_UART_A = 3;
static const int PIN_UART_B = 4;
static const uint32_t PIN_PROBE_MS = 1000;
static bool rxOnA = true;  // true: RX=GPIO3, TX=GPIO4
static const int PIN_LED = 8;  // active low
static const uint32_t LINK_TIMEOUT_MS = 500;
static const uint32_t MIN_SEND_INTERVAL_MS = 8;   // ~125 Hz, matches BLE connection interval
static const uint32_t KEEPALIVE_MS = 100;

BleGamepad bleGamepad("ELRS BLE Joystick", "DIY", 100);

// CRSF 172..1811 -> 0..32767 (library default axis range)
static int16_t toAxis(uint16_t v) {
  int32_t x = ((int32_t)v - 172) * 32767 / (1811 - 172);
  if (x < 0) x = 0;
  if (x > 32767) x = 32767;
  return (int16_t)x;
}

static void startUart() {
  int rx = rxOnA ? PIN_UART_A : PIN_UART_B;
  int tx = rxOnA ? PIN_UART_B : PIN_UART_A;
  Serial1.end();
  Serial1.begin(crsf::BAUD, SERIAL_8N1, rx, tx);
}

// Until the first valid CRSF frame, swap RX/TX between GPIO 3 and 4 every second.
static void probeUartPins(uint32_t now) {
  static uint32_t lastSwapMs = 0;
  static bool locked = false;
  if (locked) return;
  if (crsf::frameCount > 0) {
    locked = true;
    Serial.printf("receiver found: RX on GPIO %d\n", rxOnA ? PIN_UART_A : PIN_UART_B);
    return;
  }
  if (now - lastSwapMs >= PIN_PROBE_MS) {
    lastSwapMs = now;
    rxOnA = !rxOnA;
    startUart();
  }
}

static void updateLed(bool bleUp, bool linkUp, uint32_t now) {
  bool on;
  if (!bleUp) on = (now / 125) % 2;        // fast blink
  else if (!linkUp) on = (now / 500) % 2;  // slow blink
  else on = true;
  digitalWrite(PIN_LED, on ? LOW : HIGH);
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH);
  crsf::centerAll();

  Serial.begin(115200);
  Serial1.setRxBufferSize(1024);
  startUart();

  BleGamepadConfiguration cfg;
  cfg.setControllerType(CONTROLLER_TYPE_GAMEPAD);
  cfg.setAutoReport(false);
  cfg.setButtonCount(16);
  cfg.setHatSwitchCount(0);
  cfg.setIncludeStart(false);
  cfg.setIncludeSelect(false);
  cfg.setWhichAxes(true, true, true, true, true, true, true, true);  // X Y Z Rx Ry Rz S1 S2
  cfg.setAxesMin(0x0000);
  cfg.setAxesMax(0x7FFF);
  bleGamepad.begin(&cfg);
}

void loop() {
  while (Serial1.available()) crsf::feed((uint8_t)Serial1.read());

  uint32_t now = millis();
  probeUartPins(now);
  bool linkUp = crsf::linkUp(LINK_TIMEOUT_MS);
  bool bleUp = bleGamepad.isConnected();

  static bool wasUp = false;
  if (!linkUp && wasUp) crsf::centerAll();  // link lost: center everything
  wasUp = linkUp;

  static uint32_t lastSendMs = 0;
  static uint16_t lastButtons = 0;
  if (bleUp && now - lastSendMs >= MIN_SEND_INTERVAL_MS &&
      (crsf::newChannels || now - lastSendMs >= KEEPALIVE_MS)) {
    const uint16_t *c = crsf::channels;
    bleGamepad.setAxes(toAxis(c[0]), toAxis(c[1]), toAxis(c[2]), toAxis(c[3]), toAxis(c[4]),
                       toAxis(c[5]), toAxis(c[6]), toAxis(c[7]));
    uint16_t btn = crsf::buttonBits();
    uint16_t changed = btn ^ lastButtons;
    for (int i = 0; i < 16; i++) {
      if (!(changed & (1u << i))) continue;
      if (btn & (1u << i)) bleGamepad.press(i + 1);
      else bleGamepad.release(i + 1);
    }
    lastButtons = btn;
    bleGamepad.sendReport();
    crsf::newChannels = false;
    lastSendMs = now;
  }

  updateLed(bleUp, linkUp, now);

  static uint32_t lastLogMs = 0;
  if (now - lastLogMs >= 1000) {
    lastLogMs = now;
    Serial.printf("ble=%s link=%s frames=%lu crcErr=%lu ch1-4=%u %u %u %u\n",
                  bleUp ? "CONNECTED" : "ADVERTISING", linkUp ? "UP" : "DOWN",
                  (unsigned long)crsf::frameCount, (unsigned long)crsf::crcErrors,
                  crsf::channels[0], crsf::channels[1], crsf::channels[2], crsf::channels[3]);
  }
}
