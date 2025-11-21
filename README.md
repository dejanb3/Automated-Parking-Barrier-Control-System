# Automated-Parking-Barrier-Control-System

## Project Overview

This project is a firmware implementation for an automated parking barrier system, developed from scratch for the 8051 microcontroller architecture. The firmware is designed to manage vehicle access by controlling the logic for a barrier mechanism in real-time.

This solution provides a complete, event-driven state machine that processes inputs from designated sensor pins and drives actuator output pins. The firmware also reports its internal state via the UART communication protocol, making it suitable for integration into a larger system.

---

## Key Features

*   **Automated Control Logic:** Implements the complete state machine for the 'raise', 'hold', and 'lower' sequences of a barrier mechanism.
*   **Sensor-Driven Operation:** The logic is designed to react to signals on input pins, intended for use with proximity or limit sensors.
*   **UART Status Reporting:** Transmits human-readable status updates (e.g., "Barrier Opening," "System Idle") for monitoring, logging, or debugging.
*   **Low-Level Hardware Control:** Written entirely in **Embedded C**, featuring direct hardware register manipulation for precise control over I/O pins and peripherals.
*   **Real-Time Response:** The core functionality is built around an event-driven loop that responds instantly to external triggers on its input pins.

---

## Technology Stack

*   **Core Logic:** Embedded C
*   **Target Architecture:** Intel 8051
*   **Development IDE:** Keil μVision
*   **Communication:** UART Protocol

---

## Functional Logic

The firmware operates in a continuous loop, monitoring the state of two input pins designated for sensor inputs.

1.  **Idle State:** By default, the system is in an idle state. The firmware sets the actuator output pin to 'low' and continuously transmits "SYSTEM IDLE" via UART to indicate it is operational.
2.  **Vehicle Arrival Trigger:** When a high signal is detected on the "entry sensor" pin, the program interprets this as an approaching vehicle.
3.  **'Raise' Sequence:** The firmware drives the designated motor-control output pin 'high', signaling the start of the 'raise' sequence. A status message is sent via UART. A software delay is used to allow time for the sequence to complete.
4.  **Vehicle Passed Trigger:** Once a high signal is detected on the "exit sensor" pin, the firmware registers that the vehicle has passed.
5.  **'Lower' Sequence:** The firmware then drives the motor-control output pin 'low' to initiate the 'lower' sequence. A message is transmitted, and the system returns to its idle state, ready for the next event.

### UART Communication

The UART protocol is implemented to provide a standard interface for monitoring the system's internal state. It is configured to operate at **9600 baud rate
