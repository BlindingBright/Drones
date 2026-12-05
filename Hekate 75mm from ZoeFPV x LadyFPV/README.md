# Hekate 75mm from ZoeFPV x LadyFPV — Project Info

**New here? Start with the [Setup Guide](SETUP_GUIDE.md). Soldering? The [wiring diagram](#wiring) is right below.**

## Wiring

[![Hekate wiring diagram: RadioMaster RP2 and DJI O4 Lite soldered to the TBS Lucid AIO](Wiring/Hekate_75mm_wiring.png)](Wiring/Hekate_75mm_wiring.png)

Click the diagram for full size. The boards are photos drawn to roughly the same scale, and every wire goes from the pin on the device to the pad on the Lucid.

| Device pin | Lucid AIO pad | Wire |
|---|---|---|
| **RP2** RX | UART1 TX | yellow |
| **RP2** TX | UART1 RX | white |
| **RP2** 5V | 5V (top row, 1st pad) | red |
| **RP2** GND | GND (top row, 2nd pad) | black |
| **O4 Lite** TX | UART3 RX | blue |
| **O4 Lite** RX | UART3 TX | green |
| **O4 Lite** power | BAT+ | red |
| **O4 Lite** GND | battery GND pad | black |
| **O4 Lite** SBUS and the 2nd GND | not used; insulate them | |

- TX always goes to RX. The receiver is on UART1 and the O4 Lite is on UART3.
- The O4 Lite runs straight off the battery pads; DJI rates it for 3.7 to 13.2 V, so 2S is fine.
- The Lucid sits upside down in the stack (motor plugs up), so these pads end up facing the O4 Lite. Solder everything before you stack it.
- In Betaflight: UART1 is **Serial Rx** (CRSF); UART3 is **MSP** with Peripherals set to **VTX (MSP + DisplayPort)**. The master tune sets both ports for you; the 3D Edition preset leaves ports alone, so set them in the Ports tab.
- Want a copy with the Betaflight setup notes? Download [`Wiring/Hekate_75mm_wiring.html`](Wiring/Hekate_75mm_wiring.html) and open it in your browser.

Hekate 75mm from ZoeFPV x LadyFPV is released under [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/legalcode.en). Please follow that license.

All project files are in this folder, and the project is updated regularly on
[Google Drive](https://drive.google.com/drive/folders/10FEdRLiF6wVrJK5k8aDCwKiYdItE1z3n?usp=drive_link).

You can see it in action here: <https://www.youtube.com/watch?v=3YmYATX25bI>

The frame is based on the **Fractal 65**, created by Fractal Engineering; all credit goes to them.
In my testing I used a cut-down Pavo Pico frame and a cut-down Fractal 65. All prints work with both.

## Build List

- **TBS Lucid AIO 1-2S** (the battery mount is made for this and fits around the plugs)
- **DJI O4 Lite** (the camera mount is made for this)
- **Gemfan 123D** propellers
- **0802 16000kv** motors

Fits 200 mAh to 300 mAh 2S packs with the same battery mount- Tattu packs recommended.:

- <https://www.amazon.com/dp/B097BVFYLX/>
- <https://www.amazon.com/dp/B0D3F5YF9L>
- <https://www.amazon.com/dp/B0GXZCW923>

## ESC (AM32)

- AM32 updated to 2.21
- 12 pole motor count (important with smaller motors)
- Stock KV (2200) is fine

## Betaflight

- Betaflight 4.5.1 (also set to 12 pole motor count)
- 3D settings: 1504 high, 1496 low, 1500 mid
- 3D deadband in the Receiver tab set to 3

Full CLI settings: [`Tune/Hekate 3D Master Tune.txt`](Tune/Hekate%203D%20Master%20Tune.txt)

> **Want the 3D improvements? Use BetaFlight 3D Edition (Betaflight 2026.6.2 based) instead:** flash the [Lucid AIO firmware](https://github.com/BlindingBright/betaflight/releases/download/v0.3.3-3d-test/BetaFlight3DEdition_v0.3.3-test_TBS_LUCID_AIO.hex) and paste the **[31 mm whoop preset](../BetaFlight%203D%20Edition/tunes/Hekate75_31mm_whoop_tune_preset_BF3D_v0.3.3.txt)** instead of the master tune below. It is this same tune translated to 2026.6 (flown on 2026.6: felt good, logs to follow; hover-test first on your own build). Details: [PRESETS.md](../BetaFlight%203D%20Edition/PRESETS.md).

