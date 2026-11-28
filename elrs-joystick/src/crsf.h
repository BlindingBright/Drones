// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 BlindingBright
//
// Minimal CRSF (ExpressLRS) RC-channels parser, shared by the USB and BLE builds.

#pragma once
#include <Arduino.h>

namespace crsf {

static const uint32_t BAUD = 420000;
static const uint8_t TYPE_RC_CHANNELS = 0x16;
static const uint8_t MAX_FRAME = 64;
static const uint16_t CENTER = 992;  // 1500 us

// CRSF 172..1811 (988..2012 us), center 992
static uint16_t channels[16];
static bool newChannels = false;
static uint32_t lastFrameMs = 0;
static uint32_t frameCount = 0;
static uint32_t crcErrors = 0;

static inline uint8_t crc8_d5(const uint8_t *data, uint8_t len) {
  uint8_t crc = 0;
  for (uint8_t i = 0; i < len; i++) {
    crc ^= data[i];
    for (uint8_t b = 0; b < 8; b++) crc = (crc & 0x80) ? (crc << 1) ^ 0xD5 : (crc << 1);
  }
  return crc;
}

static inline void centerAll() {
  for (int i = 0; i < 16; i++) channels[i] = CENTER;
  newChannels = true;
}

static inline void decodeChannels(const uint8_t *p) {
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

static inline void feed(uint8_t c) {
  static uint8_t buf[MAX_FRAME];
  static uint8_t pos = 0;

  if (pos == 0) {
    // Sync byte: 0xC8 (to FC), 0xEE/0xEA also seen
    if (c == 0xC8 || c == 0xEE || c == 0xEA) buf[pos++] = c;
    return;
  }
  if (pos == 1) {
    if (c < 2 || c > MAX_FRAME - 2) { pos = 0; return; }
    buf[pos++] = c;
    return;
  }
  buf[pos++] = c;
  uint8_t frameLen = buf[1] + 2;  // sync + len + (type..crc)
  if (pos < frameLen) return;

  // buf[2..frameLen-2] = type + payload, buf[frameLen-1] = crc
  if (crc8_d5(&buf[2], buf[1] - 1) == buf[frameLen - 1]) {
    if (buf[2] == TYPE_RC_CHANNELS && buf[1] == 24) {
      decodeChannels(&buf[3]);
      lastFrameMs = millis();
      frameCount++;
    }
  } else {
    crcErrors++;
  }
  pos = 0;
}

static inline bool linkUp(uint32_t timeoutMs) {
  return lastFrameMs != 0 && (millis() - lastFrameMs) < timeoutMs;
}

// Buttons: CH9..CH16 -> bits 0..7, CH5..CH8 -> bits 8..11 (pressed above center)
static inline uint16_t buttonBits() {
  uint16_t btn = 0;
  for (int i = 0; i < 8; i++)
    if (channels[8 + i] > 1100) btn |= (1u << i);
  for (int i = 0; i < 4; i++)
    if (channels[4 + i] > 1100) btn |= (1u << (8 + i));
  return btn;
}

}  // namespace crsf
