# Real-Time Data Acquisition System (DAS)

This is my Embedded C project on the LPC2129 (ARM7TDMI-S) microcontroller. It reads a few sensors, adds the date and time, and shows the results on a 16×2 LCD and a serial terminal.

## How It Works

Timer1 raises an interrupt at regular intervals and sets a flag. When the main loop sees it, it reads the sensors, prints a report over UART0 and updates the LCD. The drivers work directly with the registers.

## Why I Built It

I wanted hands-on practice with on-chip and external peripherals, and to use a timer interrupt for periodic sampling in something that does a real job.

## What It Does

- Reads temperature with the on-chip 10-bit ADC and averages 20 samples
- Reads light level and a potentiometer through an MCP3204 12-bit ADC over SPI
- Detects flame and vibration (both inputs are active low)
- Gets the date and time from an I2C RTC (DS1307/DS3231-style, address `0xD0`)
- Sends a report to the PC at 9600 baud
- Shows the light level and time on the LCD

## Block Diagram

```mermaid
flowchart LR
    T[Temperature sensor] -->|AIN0| M[LPC2129]
    L[LDR] --> A[MCP3204]
    P[Potentiometer] --> A
    A -->|SPI| M
    F[Flame sensor] -->|GPIO| M
    V[Vibration sensor] -->|GPIO| M
    R[RTC] <-->|I2C| M
    M --> D[16x2 LCD]
    M -->|UART0| PC[PC terminal]
```

## Pin Connections

| Peripheral | Pins |
|---|---|
| Temperature sensor | P0.27 (AIN0) |
| MCP3204: SCK, MISO, MOSI, CS | P0.4, P0.5, P0.6, P0.7 |
| MCP3204 channels | CH1: potentiometer, CH2: LDR |
| Flame sensor | P0.16 |
| Vibration sensor | P0.17 |
| LCD: RS, RW, EN | P1.17, P1.18, P1.19 |
| LCD: D4–D7 | P1.20–P1.23 |
| UART0: TXD, RXD | P0.0, P0.1 |
| RTC: SCL, SDA | P0.2, P0.3 |

## Project Structure

| File | Purpose |
|---|---|
| `main-1.c` | Application loop |
| `header.h` | Type definitions and prototypes |
| `adc_fun.c` | On-chip ADC driver |
| `spi_Driver.c` | SPI driver |
| `mcp3204_adc_read.c` | MCP3204 read routine |
| `i2c_driver.c` | I2C driver and RTC functions |
| `Uart0_driver.c` | UART0 driver |
| `4bit_Lcd_Driver.c` | LCD driver (4-bit mode) |
| `sensors.c` | Sensor functions |
| `Timer_Intrpt.c` | Timer1 interrupt |
| `delay.c` | Timer0 delays |

## Concepts Used

GPIO, ADC, SPI, I2C, UART, timers, vectored interrupts, polling, BCD conversion and modular programming.

## Compilation and Flashing

1. Create a Keil µVision project for the LPC2129 and include the startup file.
2. Add all the `.c` files and `header.h`.
3. Enable HEX file generation and build the project.
4. Flash the HEX file using Flash Magic.
5. Open PuTTY or the Flash Magic terminal at 9600 baud, 8 data bits, no parity, 1 stop bit.

The timing values assume a peripheral clock (PCLK) of 15 MHz.

## Sample Output

Illustrative values:

```text
------------------------------------
TEMP : 28.35 C
VIBRATION : NOT DETECTED
FLAME : NO FIRE
POT : 2048.00 V
LDR : 62 % Light

 Time & Date 
Date : 17/12/26
Time : 12:10:05
------------------------------------
```

## Things I Still Need to Fix

- It samples every 2 s at the moment. I need `T1MR0 = 4` to get the 5 s I want.
- The potentiometer prints as a raw ADC count, even though it says volts.
- Every reset overwrites the RTC time.
- `flag` needs to be `volatile` and have the same type in both files.
- Only temperature is averaged so far.

## What I Would Like to Add

- Averaging for the other analogue readings
- Rotating LCD screens to show every reading
- A buzzer for flame and vibration
- Timeouts on the peripheral wait loops
