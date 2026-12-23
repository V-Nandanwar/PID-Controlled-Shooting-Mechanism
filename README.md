# PID-Controlled Dual-Rotor Ball Shooter (Robocon India 2024-25, All India Rank 3)

Firmware for the shooting subsystem of a basketball-playing Robocon robot. Two flywheel rotors, each run by a 12 V brushed DC motor, launch the ball. A PID loop holds each rotor at its target RPM using encoder feedback, and a pneumatic piston feeds the ball into the rotors.

I owned this subsystem on a 14-person team. The team placed **All India Rank 3**.

## My role
- **Firmware (this repo):** encoder RPM measurement, PID speed control for both rotors, the pneumatic ball feed, and the serial command interface.
- **Hardware:** chose every component in the subsystem and designed the motor-side power path: a dedicated 24 V motor battery, kept separate from logic power because of the high motor current.
- **Tuning tool:** on my own initiative, built a PID auto-tuner that cut tuning time from 30-45 min to 7-8 min per session (not included in this repo).
- **Result:** 85% scoring accuracy across multiple distances in live testing.

## How the firmware works (v7)
| Part | File | What it does |
|---|---|---|
| Command interface | `rotors_v7.ino` | Reads single-character commands over serial (38400 baud). `S` keeps the rotors spinning under PID control; `R` fires one ball and returns to `S`. |
| RPM measurement | `RPM_calc.h` | Encoder pulses are counted in interrupts. Every 80 ms the count becomes RPM: `pulses × 60000 / (80 ms × PPR)`. |
| Speed control | `PID_calc.h` | PID for each rotor with two gain sets: one while far from the setpoint (fast ramp-up), one within 200 RPM of it (steady hold). The integral term is clamped against windup, and PWM is limited to 8 bits. |
| Distance to RPM | `Setpoint_calc.h` | Fitted curves map the shot distance to a setpoint for each rotor. Commented-out lines keep earlier quadratic and cubic fits. |
| Ball feed | `Pneumatics.h` | Non-blocking solenoid sequence timed with `millis()`: extend 1.5 s, retract 200 ms, then release both valves. The PID loop keeps running during the shot. |
| Setup / debug | `rotors_setup.h`, `Printing.h` | Pin and interrupt setup; serial print of RPM and PWM for tuning. |

Target board: Arduino Mega 2560 (encoder interrupts on pins 2 and 3).

## Version history
The folders keep each stage of development. v1 to v6 were uploaded in February 2025:

| Version | What changed |
|---|---|
| `rotors_v1` | First working sketch. One shared PID function for both motors; the integral only accumulates within 300 RPM of the setpoint; ball feed uses blocking `delay()`. |
| `rotors_v2` | Standalone test with PWM capped at 127 (50%) so 12 V motors could run from the 24 V battery. |
| `rotors_v3` | Separate sample timers for RPM measurement and PID; motor-driver enable pins; feed mechanism pins. |
| `rotors_v4` | Split into modules: `PID_calc.h`, `RPM_calc.h`, `Setpoint_calc.h`. |
| `rotors_v5` | Setup and shooting logic moved into their own headers. |
| `rotors_v6` | Serial command state machine, non-blocking pneumatic feed, gain scheduling, distance-to-RPM fits. |
| `rotors_v7` | Bug-fix pass on v6 (Dec 2026): the PID sample timer and previous error now update each sample, PWM is clamped in both gain ranges, the lower motor no longer uses the upper motor's PWM value, and the debug print shows the lower motor's RPM. Gains are left at 0 as placeholders, as in v6; set them for your own rotors. |

## Not in this repo
The motor driver, the communication buffer board (UART to RS-485) and logic power came from teammates or were bought in. The phone apps (robot control, and the AR app that measured distance to the basket) were built by teammates.
