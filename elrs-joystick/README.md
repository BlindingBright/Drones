# ELRS USB Joystick (ESP32-S3 SuperMini + EP2)

Turns an ExpressLRS receiver into a USB gamepad, so an ELRS radio can fly simulators wirelessly.

## Wiring

| EP2 | SuperMini |
|-----|-----------|
| 5V  | 5V        |
| GND | GND       |
| TX  | GPIO 13   |
| RX  | GPIO 12 (optional) |

## Mapping

- CH1–CH8 → axes X, Y, Z, Rx, Ry, Rz, Slider, Dial (16-bit)
- CH9–CH16 → buttons 1–8
- CH5–CH8 → buttons 9–12 (also stay available as axes 5–8)
- Link lost for 500 ms → all axes return to center

## LED

- Red: no CRSF data from the receiver (not bound, or a wiring problem)
- Green: link up

## Build and flash

```
pio run -t upload
pio device monitor   # prints link status once a second
```

If an upload fails, hold BOOT, plug the board in, release BOOT, and retry. After flashing from BOOT mode, unplug and replug the board so it starts the new firmware.

On Arch-based Linux the serial port belongs to the `uucp` group. Run `sudo usermod -aG uucp $USER`, then log out and back in.

## Using it

The board shows up as a standard USB gamepad, so no drivers are needed. In the simulator, map the axes to throttle, yaw, pitch and roll, then calibrate.

## Receiver

The EP2 must run ELRS 2.4GHz with the same major version and binding phrase as the radio, and output CRSF at the default 420000 baud. With no radio link it starts a Wi-Fi hotspot after about 60 s, and you can configure it from there.

## License

[GPL-3.0-or-later](LICENSE). You can use, change and share this firmware, including in dongles you sell, as long as you share the source of any changes under the same license.
