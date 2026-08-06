# Color Mixer

An interrupt-driven RGB color mixer for the TI MSP432P401R LaunchPad. Turn a potentiometer to set red, green, and blue levels one at a time, watch a live preview circle blend them in real time, then push the mixed color out to the BoosterPack's RGB LED. Unlike the other two projects in this series, this one is interrupt-driven rather than polled, and the processor spends most of its time asleep in a low-power mode — a green LED flickering on and off is the visible proof of that.

## What it does

- **Title screen** for 3 seconds, then any button press or the joystick button moves on to the menu.
- **Menu**: BB1 starts the game, BB2 shows instructions.
- **Game screen** shows four circles: a red, green, and blue reference circle with the current 0–100 value for each printed beneath, plus a larger preview circle at top that renders the actual RGB blend of all three.
- **Turning the potentiometer** changes whichever channel (R, G, or B) is currently selected. The value is sampled on the ADC, averaged over 32 samples, and normalized to a 0–100 scale.
- **BB1** advances the selection cursor to the next channel (R → G → B), so you dial in each color one at a time.
- **The preview circle updates on its own software timer**, redrawing continuously rather than only on input, so color changes appear to happen instantaneously as you turn the pot.
- **BB2** pushes the current R/G/B mix out to the BoosterPack's onboard RGB LED via PWM, so you can see the actual mixed color, not just its on-screen preview.
- **Low-power mode**: between interrupts, the processor drops into MSP432 Low Power Mode 0 (`PCM_gotoLPM0()`). A LaunchPad LED lights up only while the processor is awake handling an interrupt, then turns back off as it goes back to sleep — the flicker you see on that LED *is* the power-saving behavior, not a bug.
- **Joystick button (JSB)** toggles the BoosterPack's green LED on every tap, independent of everything else, as a simple proof that interrupts are being serviced.

## Controls

| Input | Effect |
|---|---|
| BB1, BB2, or joystick press | Advance past the title screen |
| BB1 | Start game (menu) / advance color-selection cursor (game) |
| BB2 | View instructions (menu) / apply mixed color to the RGB LED (game) / return to menu (instructions) |
| Potentiometer | Set the value (0–100) of whichever color channel is currently selected |
| Joystick press (JSB) | Toggle the BoosterPack green LED (works on any screen) |

## Hardware required

| Item | Notes |
|---|---|
| [MSP-EXP432P401R LaunchPad](https://www.ti.com/tool/MSP-EXP432P401R) | ARM Cortex-M4F MSP432P401R target board |
| [BOOSTXL-EDUMKII](https://www.ti.com/tool/BOOSTXL-EDUMKII) (Educational BoosterPack MKII) | Provides the 128×128 LCD, buttons, joystick press, and the onboard RGB LED this project drives |
| **An external potentiometer** (any linear pot, e.g. 10 kΩ) | **Not onboard the BoosterPack** — this is the one project in the series that needs external wiring |
| Breadboard + jumper wires | To wire the potentiometer in |
| USB cable | Programming and power via the onboard XDS110 debugger |

### Wiring the potentiometer

The pot's wiper needs to reach **MSP432 pin P4.7** (ADC channel A6), with the two outer legs across 3.3V and ground so the wiper sweeps a voltage between them. This pin is not part of the joystick used in the other two projects in this series, so it needs to be wired out to a breadboard separately — it isn't accessible from the BoosterPack headers pre-assigned to onboard peripherals.

## Software / tooling required

- **[Code Composer Studio (CCS)](https://www.ti.com/tool/CCSTUDIO)** — a CCS project built with **TI ARM Compiler (TI-CGT-ARM) v20.2.x**. Import via *File → Import → CCS Projects*.
- **[SimpleLink MSP432P4 SDK](https://www.ti.com/tool/SIMPLELINK-MSP432-SDK) v3.40.01.02** for `driverlib` and `grlib`.
- XDS110 drivers, normally installed with CCS.

## Building and running

1. Install CCS and the SimpleLink MSP432P4 SDK above.
2. Wire the potentiometer as described.
3. *File → Import → CCS Projects*, point it at this repository.
4. Build, then flash/run on a connected LaunchPad.

## How it's built

- **Interrupt-driven, not polled.** Unlike the other two projects here, `main()` doesn't spin a tight polling loop — it calls `sleep()` (which enters `PCM_gotoLPM0()`) and only resumes when an interrupt wakes it, at which point `updateButtons()` reports which buttons were tapped since the last wake.
- **The ADC still free-runs** in the background in auto-repeat mode (`ADC14_configureMultiSequenceMode`); `getAveragePotVal()` reads 32 samples on wake and averages them to smooth out noise, then `normalizePotVal()` maps the raw 12-bit range down to 0–100 using a calibrated min/max (`ADC_MIN`/`ADC_MAX`).
- **The preview circle's timer is intentionally short (1 tick)** rather than 1 second, so it effectively redraws every loop iteration — the report notes this was a deliberate choice over a slower refresh, so color changes feel instantaneous rather than laggy.
- **RGB packing**: the mixed preview color is built as a single 24-bit value (`(red << 16) | (green << 8) | blue`) from the three 0–100 channel values scaled to 0–255, then handed to the graphics library as one color.
- **Screen state machine** (`TITLE_SCREEN`, `MENU_SCREEN`, `GAME_SCREEN`, `INSTRUCTIONS_SCREEN`) dispatches to one `handle*Screen()` function per wake, same overall pattern as the other two projects, but driven by interrupts instead of a busy loop.

## Repository layout

```
project3_main.c           game logic, ADC/potentiometer handling, low-power sleep, screens
Application.h             FSM state struct, function declarations
HAL/                       hardware abstraction layer (interrupt-driven buttons, LEDs, timers)
LcdDriver/                 Crystalfontz ST7735 LCD driver for the BoosterPack display
ccs/, msp432p401r.cmd      CCS startup code and linker script
targetConfigs/             CCS debug target configuration
```

## Credits

The HAL layer (`HAL/HAL.*`, `LED.*`, `Timer.*`, `Graphics.*`, `LcdDriver/`) started as a template written by Matthew Zhong, and the interrupt-driven `Button.*` started as a template written by Leyla Nazhand-Ali. The color-mixing application logic, FSM design (`Application.h`), potentiometer handling, and low-power sleep integration in `project3_main.c` are my own work.

## Author

Aditya Kaki
