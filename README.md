# Stair Climber Robot — Group 17

**Bluetooth-controlled stair-climbing robot with laser-cut tri-lobe wheels**

🌐 **Project website:** https://sudarshanasane.github.io/stairclimber/

![Stair climber robot](media/build-stair-climber-front.jpg)

## Overview
Ordinary wheels stop at the first step. This robot uses two large laser-cut MDF
**tri-lobe wheels**, each driven by its own geared DC motor. When a wheel meets a
step, one lobe hooks the step edge and the wheel pivots up and over it. Two small
rear wheels on a long aluminium spine stop the robot tipping backwards.
The robot is driven from a smartphone over Bluetooth (HC-05) through an
Arduino Uno and an L298N motor driver.

## Team
- Team member names to be added

**Project Guide:** To be added

## Repository contents
| Path | What it is |
|---|---|
| `index.html`, `assets/` | Project documentation website (GitHub Pages) |
| `media/` | Photographs and SolidWorks screenshots |
| `firmware/stair_climber/stair_climber.ino` | Arduino code |
| `docs/bill-of-materials.md` | Components list |
| `docs/working-principle.md` | How the tri-lobe wheel climbs |

## Hardware
- 2 × tri-lobe wheels, laser-cut MDF, with MDF hub couplers
- 2 × geared DC motors
- Aluminium T-chassis (cross-bar, spine, rear axle with 2 wheels)
- Arduino Uno, L298N motor driver, HC-05 Bluetooth module
- Battery pack and rocker ON/OFF switch

## How to run
1. Upload `firmware/stair_climber/stair_climber.ino` with the Arduino IDE (board: Arduino Uno).
2. Check the pin numbers at the top of the sketch match your wiring.
3. Pair your phone with the HC-05 (PIN `1234` or `0000`).
4. Open an "Arduino Bluetooth RC Car" app and drive: `F` forward, `B` back, `L` left, `R` right, `S` stop, `0`–`9`/`q` speed.

## Status
Prototype built and Bluetooth control working; stair-climbing tests in progress.
