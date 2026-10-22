# High-Speed PID-Controlled Ball Shooting Mechanism

This repository documents the design and control logic for a high-speed, dual-rotor shooting mechanism for the Robocon competition. This system was a key component for a team that achieved All India Rank 3.

*(Note: Full source code and diagrams to be uploaded shortly.)*

## Key Contributions & Features
*   **Control System:** Distance-based automatic RPM selection with PID speed control (encoder feedback), reaching 85% scoring accuracy in live testing across multiple distances.
*   **PID Auto-Tuner:** Built on my own initiative to automate PID tuning, cutting tuning time from 30–45 minutes to 7–8 minutes per session.
*   **Firmware:** Microcontroller firmware (UART communication), including control of the pneumatic actuator that feeds the ball into the rotors.
*   **Hardware:** Selected the components for the shooting subsystem and designed the motor-side power supply (a dedicated motor battery, separated from logic power, to handle the high current).
*   **Performance:** The system was optimized for both rapid RPM ramp-up and stable, repeatable shooting.
