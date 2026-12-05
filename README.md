# Drones

Frames, mounts, tunes and flight-log analysis for my FPV builds. Each project lives in its own folder.

## New: BlueJay3D (8-bit 3D ESC firmware — testers wanted)

**[BlueJay3D](BlueJay3D/)** (`v0.22.0-3D`) backports the 3D commutation smoothness, active direction-change braking, minimum 3D duty floor, reversal startup boost, and 1 ms fast desync recovery of 32-bit **AM32** and **ESCape32** into 8-bit **Bluejay** (`EFM8BB1`, `EFM8BB2`, and `EFM8BB51`), fixing 9 compounding 3D desync and telemetry bugs in stock Bluejay `v0.21.0`.
Includes ready-to-flash `.hex` files for **[63 ESC target layouts / 135 builds](BlueJay3D/TARGETS.md)** across 24/48/96 kHz (other layouts: [request a build](https://docs.google.com/forms/d/e/1FAIpQLSegPRjFi6s6WUmWW0QfRsDMLYOeNchlNj9iVQxU-3Z2g0Upxw/viewform)), an easy 4-pack [testing guide](BlueJay3D/TESTING_GUIDE.md), the standalone [Bluejay3D Configurator](BlueJay3D/configurator/), 1-click [EEPROM presets](BlueJay3D/presets/), an 8051 machine-code emulator & [bench verification suite](BlueJay3D/tools/bench_verify.py), and [full source](BlueJay3D/firmware/src/).
8-bit 3D pilots: please test it and [send your logs](https://docs.google.com/forms/d/e/1FAIpQLSfmN5fuS82CXPKGCXlqQAUPCoa6tT8LgZesW7zxZt6WFHSnpw/viewform)!

## New: BetaFlight 3D Edition (testers wanted)

**[BetaFlight 3D Edition](BetaFlight%203D%20Edition/)** is an experimental Betaflight build (now on Betaflight 2026.6.2) with improvements for 3D
(reversible-motor) flight: it remembers the I-term trim for upright and inverted, releases it as soon as the motors have
restarted after a reversal, stops anti-gravity treating every flip as a throttle chop, makes dynamic idle work in 3D, and
fixes places where stock Betaflight sends reverse thrust in 3D (low-voltage cutoff, failsafe, `thr_mid`) and makes sag
compensation work in 3D.
**v0.3.3-test** (Betaflight 2026.6.2 base; flown on a 6S 5-inch) adds two more 3D fixes and has ready-to-flash files for **[90 boards](BetaFlight%203D%20Edition/BOARDS.md)**
(whoop AIOs and 5-inch stacks; others: [request a build](https://forms.gle/1p93ZjiqDp1PLWA96)), the full source, and two **ready-to-paste tune presets**:
a **[31 mm 3D whoop](BetaFlight%203D%20Edition/tunes/Hekate75_31mm_whoop_tune_preset_BF3D_v0.3.3.txt)** and a **[6S 5-inch](BetaFlight%203D%20Edition/tunes/Unicorn_5inch_MAIN_tune_preset_BF3D_v0.3.3.txt)**
(start with **[PRESETS.md](BetaFlight%203D%20Edition/PRESETS.md)**). Every change from stock Betaflight, how it works and why:
**[HOW_IT_WORKS.md](BetaFlight%203D%20Edition/HOW_IT_WORKS.md)**. Prefer to compare against stock first? The easy 4-pack
[testing guide](BetaFlight%203D%20Edition/TESTING_GUIDE.md).
3D pilots: please fly it and [send your logs](https://forms.gle/Vfq3c2W7Lp5FE36t5)!

## Latest project: Hekate 75mm from ZoeFPV x LadyFPV (3D whoop)

**[Hekate 75mm from ZoeFPV x LadyFPV](Hekate%2075mm%20from%20ZoeFPV%20x%20LadyFPV/)** is a 75 mm 3D (reversible-motor) whoop built around a DJI O4 Lite and a
TBS Lucid AIO. It can fly upright and inverted, flipping motor direction mid-air. The folder includes
the printable mounts, the Fusion 360 design, a Betaflight tune and the AM32 ESC configs that go with it,
plus all the blackbox logs and analysis from tuning it.

**🔌 Wiring:** the [Hekate wiring diagram](Hekate%2075mm%20from%20ZoeFPV%20x%20LadyFPV/README.md#wiring) shows the receiver and O4 Lite soldered to the Lucid AIO, pad by pad.

The frame is based on the **Fractal 65** by Fractal Engineering, and all credit for the frame goes to them.
I tested the prints on a cut-down Fractal 65/75 and a cut-down Pavo Pico, and they fit both.

### Build list

| Part | Notes |
|---|---|
| Frame | Fractal 65/75 (or Pavo Pico), cut down |
| Flight controller / ESC | TBS Lucid AIO 1-2S (AM32). The battery mount is shaped to fit around its plugs |
| Video | DJI O4 Lite. The camera mount is made for it |
| Motors | 0802, 16000 kv |
| Props | Gemfan 123D (31 mm) |
| Battery | 2S, 200–300 mAh. Both sizes fit the same battery mount ([example 1](https://www.amazon.com/dp/B0D3F5YF9L), [example 2](https://www.amazon.com/dp/B0GXZCW923)) |

### What's in the folder

```
Hekate 75mm from ZoeFPV x LadyFPV/
├── Frame Files/          Printable mounts (.obj / .stl), Fusion 360 design (.f3d + script), Lucid AIO .step
│   └── stl/              TPU standoffs (several heights)
├── Wiring/               Wiring diagram (.png) and a browser copy with Betaflight setup notes (.html)
├── Tune/
│   ├── Hekate 3D Master Tune.txt      Betaflight 4.5.1 CLI "diff all" — the current tune
│   ├── esc1-4_config.bin              AM32 settings for each ESC
│   └── Logs and Analysis/             Blackbox logs, plots, TUNING_NOTES.md, ESC_TEST_PLAN.md
├── README.md              Project info and build list
├── SETUP_GUIDE.md         Step-by-step build and setup guide
└── Hekate - Lisence Info Please Read.txt
```

### Setting it up

**Step-by-step instructions: [Hekate Setup Guide](Hekate%2075mm%20from%20ZoeFPV%20x%20LadyFPV/SETUP_GUIDE.md).** Quick version:

1. **Print the mounts** from `Frame Files/`. The standoffs are meant to be printed in TPU.
2. **ESCs (AM32 2.21):** load the `Tune/esc*_config.bin` files with [am32.ca/configurator](https://am32.ca/configurator)
   (props off, battery plugged in). The key settings are: bidirectional ON, 12 motor poles, timing 15°,
   startup power 100, min duty 3, motor KV 2200 (stock is fine), complementary PWM ON and running brake 10.
   Updating AM32 can reset these values (it changed timing to 22.5° on mine), so check them again after any flash.
3. **Betaflight 4.5.1:** paste `Tune/Hekate 3D Master Tune.txt` into the CLI and it will `save`.
   *(Want the 3D improvements? Flash [BetaFlight 3D Edition](BetaFlight%203D%20Edition/) and paste the [31 mm whoop preset](BetaFlight%203D%20Edition/tunes/Hekate75_31mm_whoop_tune_preset_BF3D_v0.3.3.txt) instead: see [PRESETS.md](BetaFlight%203D%20Edition/PRESETS.md).)*
   It turns on 3D mode (1496 low / 1500 neutral / 1504 high, with a deadband of 3), sets
   `motor_poles = 12` and enables bidirectional DShot.
   Before the first flight, check in the Motors tab (props off) that all four motors spin the right way in both directions. Change motor direction settings via CLI, using the built in motor direction change in BetaFlight is currently bugged and will cause motors to go full throttle on the bench.

The full pass-by-pass story of the tune — what was changed, why, and what the logs showed — is in
[`Tune/Logs and Analysis/TUNING_NOTES.md`](Hekate%2075mm%20from%20ZoeFPV%20x%20LadyFPV/Tune/Logs%20and%20Analysis/TUNING_NOTES.md).

## ELRS Joystick (wireless sim dongles)

**[elrs-joystick](elrs-joystick/)** turns an ExpressLRS receiver (Happymodel EP2) into a gamepad, so your ELRS radio flies simulators with
no cable and no drivers. There are two builds: an **ESP32-S3 SuperMini USB dongle** for PC sims, and an **ESP32-C3 SuperMini
Bluetooth dongle** for Android tablets and phones (FPV Freerider and others). Both give 8 16-bit axes and 16 buttons,
take 4 wires and cost about $25 in parts. Wiring, channel mapping and flashing steps are in its [README](elrs-joystick/README.md).

## How to get the files

**Download everything (easiest):** click the green **Code** button at the top of this page, then **Download ZIP**.

**Clone with git:**

```bash
git clone https://github.com/BlindingBright/Drones.git
```

**Download only one project folder** (skips the other projects):

```bash
git clone --filter=blob:none --sparse https://github.com/BlindingBright/Drones.git
cd Drones
git sparse-checkout set "BlueJay3D"   # or "BetaFlight 3D Edition", "Hekate 75mm from ZoeFPV x LadyFPV" or "elrs-joystick"
```

**Single files:** open the file on GitHub and click the download (↓) button at the top right of the file view.

The project is also updated regularly on
[Google Drive](https://drive.google.com/drive/folders/10FEdRLiF6wVrJK5k8aDCwKiYdItE1z3n?usp=drive_link).

## License

Hekate 75mm from ZoeFPV x LadyFPV is released under
**[Creative Commons BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/legalcode.en)**.
You're free to print, build, change and share it **for non-commercial use**, as long as you give credit and share
any changes under the same license. See `Hekate - Lisence Info Please Read.txt` for the full text.
