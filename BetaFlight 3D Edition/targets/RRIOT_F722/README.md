# Rotor Riot Brave F7 / Brave F7 V2: `RRIOT_F722` (2026.6 target)

The Brave F7 is Rotor Riot's own flight controller, and it's in most of their Built & Tuned 5-inch quads (Tanq 2, Tanq 2
Pro-Spec, CL2-AIR, Skyliner). The 3D Edition supports it with a **modernised target** for the Betaflight 2026.6.2 base:
[2026.6/config.h](2026.6/config.h). The pre-built file is
[v0.3.3-test release](https://github.com/BlindingBright/betaflight/releases/download/v0.3.3-3d-test/BetaFlight3DEdition_v0.3.3-test_RRIOT_F722.hex) (v0.3.3-test, `fb947bea1`).

| | |
|---|---|
| MCU | STM32F722 |
| Gyro | BMI270 (SPI1) |
| Baro | BMP388 / BMP390 (I2C1, shared with the GPS connector) |
| Blackbox | 16 MB flash (SPI3) |
| OSD | MAX7456 analog (SPI2), plus MSP DisplayPort for HD |
| Board name | `RRIOT_F722` (same as the official target and Rotor Riot's 4.5.1 firmware) |

## What's different from the official target

Pins, timers and the board name are the same as the official `RRIOT_F722` target, so this flashes over the official target and
over Rotor Riot's stock 4.5.1 firmware. On top of that it builds in what Rotor Riot's
[Brave F7 V2 Help Manual](https://cdn.shopify.com/s/files/1/0123/4406/6148/files/Brave_F7_V2_Help_Manual_-_082026.pdf) asks users to
paste by hand:

| Setting | Official target | This target | Source |
|---|---|---|---|
| PIT MODE (analog VTX power) | `PINIO1_BOX` set, but **no pin**, so the switch does nothing | `PINIO1` on `PB0`, USER1 | Manual p.3: `resource PINIO 1 B00` |
| Current sensor | Betaflight default scale | `ibata_scale = 112`, offset 0 | Manual p.5 |
| Voltage | Betaflight default scale | `vbat_scale = 101` | Manual p.5 |
| Receiver | none | UART1, CRSF (ELRS) | RX connector |
| GPS | none | UART3 | GPS connector |
| HD VTX OSD | none | MSP DisplayPort on UART4 | HDVTX connector |
| ESC telemetry | none | UART5 RX | ESC connector |
| Bidirectional DShot | off | **on** (the 3D Edition's RPM release and 3D dynamic idle need it) | |
| Blackbox device | Betaflight default | onboard flash | |
| Magnetometer | none | QMC5883 / HMC5883 / IST8310 on I2C1 | GPS connector |

Not changed: the analog VTX on UART2 needs its protocol (SmartAudio / Tramp) set in the Ports tab, same as before. The manual's
`ibat_lpf_period = 30` has no target define; paste it if you want it.

Gyro alignment isn't in either target. Check that the 3D model in the Setup tab moves the right way before flying.

## Rotor Riot: plan to retune every Brave F7 quad

**Don't paste the stock Built & Tuned diff and fly 3D on it.** The Rotor Riot tunes were made for Betaflight 4.5.1, normal (2D)
flight and their stock props. Three things change at once on this firmware, and all three hit the **D-term** hardest.

### 1. The D-term settings were renamed between 4.5 and 2026.6

In 4.5, `d_roll` is the **maximum** D and `d_min_roll` is the base. In 2026.6, `d_roll` is the **base** D and `d_max_roll` is the
maximum. A 4.5 diff pasted into 2026.6:
- **Moves the 4.5 maximum D into the new base.** The quad runs its old peak D all the time, plus the 2026.6 default
  `d_max` on top.
- **Rejects every `d_min_*` line** (they no longer exist), so the base values you meant are lost.

More D than intended means hot motors (a user review on Rotor Riot's Brave F7 page already mentions heat). Translate the lines
by hand:

| 4.5.1 (Rotor Riot stock diff) | 2026.6 / 3D Edition |
|---|---|
| `set d_min_roll = X` | `set d_roll = X` |
| `set d_roll = Y` | `set d_max_roll = Y` |
| `set d_min_pitch = X` | `set d_pitch = X` |
| `set d_pitch = Y` | `set d_max_pitch = Y` |
| `set simplified_dmax_gain = N` | `set simplified_d_max_gain = N` |
| `set dshot_idle_value = N` | `set motor_idle = N` |

`d_max_gain` and `d_max_advance` keep their names. Ports, receiver, OSD, VTX and modes still have to be rebuilt by hand.

### 2. 3D reversals are a D-term event

In 3D, every pass through center stick stops and reverses all four motors. For a few tens of milliseconds the props make almost no
thrust, then the mixer's sign flips (see [HOW_IT_WORKS.md](../../HOW_IT_WORKS.md#background-what-happens-when-a-3d-quad-reverses)).
D reacts to the gyro disturbance of that changeover. With a 2D tune's D, every flip turns into a burst of D on motors that are
already working hard to restart. Symmetrical 3D props are also less efficient than the stock tri-blades, so the PID authority and
the noise the D-term sees both change.

The flown 3D tunes run much lower D than stock:

| | Base D / D max, roll | Base D / D max, pitch | D-term low-pass |
|---|---|---|---|
| Betaflight 2026.6 defaults | 30 / 40 | 34 / 46 | dynamic 75-150 Hz, LPF2 150 Hz |
| ZoeFPV 5-inch 3D preset ([PRESETS.md](../../PRESETS.md)) | 20 / 25 | 21 / 27 | biquad dynamic 70-140 Hz, LPF2 135 Hz |

Start from the [5-inch preset](../../tunes/Unicorn_5inch_MAIN_tune_preset_BF3D_v0.3.3.txt), not from the 2D tune, then tune D
up from logs.

### 3. The BMI270 gyro

The BMI270 samples at 3.2 kHz. That's a lower rate than the 8 kHz gyros the 3D presets were flown on, and it's noisier, which
mostly shows up in the D-term.
- Keep `pid_process_denom = 1`. Presets don't touch it.
- Don't raise the D-term low-pass to chase sharpness.
- Check the noise in the first log before raising D.

### Retune checklist (per quad)

1. Back up `diff all` from the stock 4.5.1 firmware.
2. Flash `RRIOT_F722` with **full chip erase**.
3. Rebuild ports, receiver, modes, OSD and VTX by hand, using the D-term table above for any tune lines you keep.
4. Paste the 3D overlay, then the 5-inch preset.
5. Props-off check: about 10 fast reversals, all four motors restart cleanly.
6. Hover, then fly one short pack. **Land and feel the motors.** If they're hot, lower base D first (`d_roll` / `d_pitch`), then
   `d_max_*`.
7. Fly the [testing guide](../../TESTING_GUIDE.md) packs with blackbox on. Tune D up from the logs, not by feel.
8. Send `diff all` and the logs back [through the form](https://forms.gle/Vfq3c2W7Lp5FE36t5).

This target is built and its defaults are checked against the firmware source, but **it hasn't been flown yet**.
