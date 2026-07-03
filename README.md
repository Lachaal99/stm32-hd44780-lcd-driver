# Bare-Metal HD44780 LCD Driver for STM32F4

A lightweight, bare-metal, dependency-free C driver library designed to interface an HD44780-based character LCD panel with STM32F4 series microcontrollers running in efficient **4-bit bus communication mode**.

## 🚀 Core Features
* **Pure Bare-Metal Construction:** Zero dependencies on ST's HAL or LL corporate code wrappers.
* **Automatic Output Configuration:** The initialization engine takes ownership of pin setup by automatically masking and setting the necessary GPIO `MODER` configuration frames.
* **Hardware Fail-Safe Polling:** Employs defensive hardware timing loops with integrated timeout parameters to prevent blocking crashes during busy flag checking.

---

## ⚠️ Critical Hardware Constraints

Before connecting your display, you must respect the following architectural rules:

1.  **Single-Port Grouping Constraint:** Every control line (`RS`, `RW`, `E`) and data line (`D4`, `D5`, `D6`, `D7`) **must reside on the exact same GPIO peripheral port bank** (e.g., all connected to PORTA or all connected to PORTB). The underlying driver optimizes communication speed by driving state transitions concurrently using a single pointer assignment address to the port's atomic Bit Set/Reset Register (`BSRR`). Cross-port pin distribution is not supported.
2.  **Pin Number Mapping Inputs:** When passing argument variables to the configuration initialization function, provide the raw, numerical integer index representing the target hardware pin channel (`0` through `15`), rather than using pre-compiler macro masks like `GPIO_PIN_5`.

---