# Betaflight Configurator presets (Presets tab)

The same tunes as [PRESETS.md](../PRESETS.md), in the format of the official Betaflight preset library
([betaflight/firmware-presets](https://github.com/betaflight/firmware-presets)), so they show up in the Configurator's **Presets** tab with
check-boxes instead of a paste. They are built on ZoeFPV's existing 4.5 preset (`presets/4.5/other/zoefpv.txt` in that library) and are for
**2026.6**.

| Preset (file under `presets/2026.6/`) | For | Firmware |
|---|---|---|
| `tune/zoefpv/BF3D_ZoeFPV_5inch_6S_3D_tune.txt` | 6S 5-inch 3D ("Unicorn": XRotor F7, 2010 ~1950 kv, APC 5x4 3D) | **BetaFlight 3D Edition v0.3.3** |
| `tune/zoefpv/BF3D_ZoeFPV_31mm_whoop_3D_tune.txt` | 1-2S 31 mm 3D whoop ("Lil Horny": TBS Lucid AIO, AM32) | **BetaFlight 3D Edition v0.3.3** |
| `tune/zoefpv/zoefpv_3d_tuneup.txt` | 4S / 5S / 6S 3D with simplified tuning (the 4.5 preset, updated) | stock Betaflight 2026.6 (and BF3D) |
| `rates/ZoeFPV_3D_rates.txt` | ZoeFPV's four 3D rate profiles (Z' Magic, Z' Buttr, Z's OG, KittFPV) | any 2026.6 |
| `other/reset_3d.txt` | removes the 3D setup (2026.6 defaults) | any 2026.6 |
| `other/zoefpv/BF3D_3d_behaviour.txt` | the BF3D v0.3.3 3D settings, written out (hidden, used by the two BF3D tunes) | BetaFlight 3D Edition |

Options in each tune (check-boxes): 3D setup (`feature 3D`, stick deadbands 1496 / 1504 / 1500, throttle deadband 3), stick endpoints for full
reverse (`min_check 1005`, `max_check 1995`: untick if your radio endpoints are already set), BF3D 3D behaviour, dynamic idle (5000 rpm
whoop, 3000 rpm 5-inch), ZoeFPV's rates (off by default), and on the whoop blackbox settings (off by default).

## What is different from the paste-in files

- The BF3D tunes do the same job as the [paste-in tunes](../tunes/), and have been compared setting by setting: every `set` value is identical,
  plus the 3D-setup, stick-endpoint and BF3D-default lines that are now options.
- The stock-compatible `zoefpv_3d_tuneup.txt` has **no** dynamic idle and **no** sag compensation options: stock Betaflight skips both in 3D mode. Its
  values are the 4.5 preset's, moved to the 2026.6 names (`simplified_dmax_gain` is now `simplified_d_max_gain`), and it has **not been flown on stock
  2026.6**. It is marked EXPERIMENTAL.

## Checked

- `node indexer/check.js` from the official repository: `OK` with these files added.
- All options that are ticked by default were flattened and loaded into a 2026.6 SITL build of BF3D: no errors, except for the settings SITL does not
  have at all (RPM filter, dynamic notch, dynamic idle, `dshot_bidir`); those names were checked against the firmware source instead.
- **Not yet loaded onto a real quad through the Configurator.** Back up with `dump all` first.

## Using them

These files are not in the official library (it only holds presets for stock Betaflight, and the two BF3D tunes would error there). Two ways:

1. **Custom preset source**: fork `betaflight/firmware-presets`, copy the `presets/` folders from here into the fork, run
   `node indexer/indexer.js` and `node indexer/check.js`, push a branch, then in the Configurator open *Presets > Preset Sources*, set the URL to
   `https://github.com/<you>/firmware-presets/` and the branch name.
2. **Submit the stock-compatible ones** (`zoefpv_3d_tuneup.txt`, `ZoeFPV_3D_rates.txt`, `reset_3d.txt`) to the official library as separate pull requests
   (the library wants one PR per preset and a `#$ DISCUSSION:` link to it).
