# ELRS Joystick (USB and Bluetooth sim dongles)

Turns an ExpressLRS receiver into a gamepad, so an ELRS radio can fly simulators wirelessly. There are two builds:

| Build | Board | Connects by | Good for |
|---|---|---|---|
| `s3-usb` | ESP32-S3 SuperMini | USB | PC simulators (Liftoff, Velocidrone, Uncrashed, …) |
| `c3-ble` | ESP32-C3 SuperMini | Bluetooth LE | Android tablets and phones (FPV Freerider, …), and PCs |

Both use the same receiver (tested with a Happymodel EP2) and the same channel mapping.

## Wiring

| EP2 | S3 SuperMini (`s3-usb`) | C3 SuperMini (`c3-ble`) |
|-----|-----------|-----------|
| 5V  | 5V        | 5V        |
| GND | GND       | GND       |
| TX  | GPIO 13   | GPIO 3 or 4 |
| RX  | GPIO 12 (optional) | the other of 3/4 (optional) |

Only the receiver's TX wire carries stick data. The RX wire is optional. On the C3, GPIO 3 and 4 can go either way round, because the firmware finds the receiver on whichever pin it's on.

The Bluetooth dongle still needs 5V on its USB-C port. A small power bank or any USB charger works, and so does the tablet's own USB port.

## Mapping

- CH1–CH8 → 8 axes, 16-bit
- CH9–CH16 → buttons 1–8
- CH5–CH8 → buttons 9–12 (they also stay available as axes 5–8)
- Link lost for 500 ms → all axes return to center

## LED

**S3 (RGB LED):**
- Red: no CRSF data from the receiver (not bound, or a wiring problem)
- Green: link up

**C3 (blue LED):**
- Fast blink: waiting for Bluetooth. Pair "ELRS BLE Joystick" from the tablet's Bluetooth settings.
- Slow blink: Bluetooth connected, no data from the receiver
- Solid: Bluetooth connected and receiver link up

## Build and flash

```
pio run -e s3-usb -t upload    # USB dongle
pio run -e c3-ble -t upload    # Bluetooth dongle
pio device monitor             # prints link status once a second
```

If an upload fails, hold BOOT, plug the board in, release BOOT, and retry. After flashing from BOOT mode, unplug and replug the board so it starts the new firmware.

On Arch-based Linux the serial port belongs to the `uucp` group. Run `sudo usermod -aG uucp $USER`, then log out and back in.

## Using it

- **USB:** the board shows up as a standard USB gamepad, so no drivers are needed.
- **Bluetooth:** pair "ELRS BLE Joystick" in the tablet's Bluetooth settings. It reconnects by itself after that.
- In the simulator, map the axes to throttle, yaw, pitch and roll, then calibrate.

**iPad / iPhone:** iOS only accepts Xbox, PlayStation and MFi controllers as game controllers, so the Bluetooth build won't work on iOS. It works on Android, Windows, macOS and Linux.

## Case

[`case/elrs-dongle-sleeve.stl`](case/elrs-dongle-sleeve.stl) is a one-piece sleeve that slides over the dongle from the USB end. It fits both the C3 and the S3 SuperMini, with the EP2 on the back. The PCB rides in a slot with light crush ribs, the USB-C port stays exposed, and the far end is closed and rounded. The outer size is 20.9 × 12.4 × 24.2 mm.

![sleeve](case/preview.png)

- **Printing:** stand it on the open end, with no supports. Use 0.2 mm layers and 3 walls. PETG or PLA both work, and a light or translucent color lets the LED glow through the 1 mm front wall.
- **Fitting:** slide it on with the chip side facing the thinner front wall and the EP2 toward the deeper back.
- **Too tight or too loose?** Open [`case/elrs-dongle-sleeve.scad`](case/elrs-dongle-sleeve.scad) in OpenSCAD and change `side_clear`, `rib_depth` or `back_h` (EP2 height), then export a new STL. Set `lanyard = true` for a keyring hole.

## Receiver

The EP2 must run ELRS 2.4GHz with the same major version and binding phrase as the radio, and output CRSF at the default 420000 baud. With no radio link it starts a Wi-Fi hotspot after about 60 s, and you can configure it from there.

## Libraries

The `c3-ble` build uses [ESP32-BLE-Gamepad](https://github.com/lemmingDev/ESP32-BLE-Gamepad) (MIT) and [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino) (Apache-2.0). PlatformIO downloads them automatically.

## License

[GPL-3.0-or-later](LICENSE). You can use, change and share this firmware, including in dongles you sell, as long as you share the source of any changes under the same license.
