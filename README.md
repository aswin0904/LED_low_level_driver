# STM32F103C8T6 Blue Pill – Bare-Metal LED Driver

## 1. Project Overview

This project demonstrates low-level GPIO programming on the **STM32F103C8T6 (Blue Pill)** microcontroller without using STM32 HAL or CMSIS libraries.

The onboard LED connected to GPIO pin PC13 is controlled directly through memory-mapped peripheral registers.

The project uses:
- Bare-metal C programming
- Direct register-level GPIO configuration
- ARM GCC toolchain
- Custom startup file
- Custom linker script
- Makefile-based build system
- USB-to-TTL UART bootloader for flashing

## 2. Hardware Requirements

- STM32F103C8T6 Blue Pill development board
- USB-to-TTL converter (CP2102 / CH340 / FT232)
- Jumper wires
- USB cable or regulated 3.3V power supply

## 3. Software Requirements

Install the ARM GCC toolchain and flashing utility:

```bash
sudo apt update
sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi make stm32flash
```

Verify installation:

```bash
arm-none-eabi-gcc --version
stm32flash --version
```

## 4. Hardware Configuration

The onboard LED is connected to **PC13**.

### LED Logic

The onboard LED is active LOW.

| PC13 State | LED State |
|---|---|
| LOW (0) | ON |
| HIGH (1) | OFF |

### GPIO Registers

| Register | Address | Purpose |
|---|---|---|
| RCC_APB2ENR | 0x40021018 | Enable GPIOC clock |
| GPIOC_CRH | 0x40011004 | Configure PC13 |
| GPIOC_ODR | 0x4001100C | Control LED output |

### Enable GPIOC Clock

```c
#define RCC_APB2ENR ((volatile uint32_t *)0x40021018)

*RCC_APB2ENR |= (1U << 4);
```

### Configure PC13 as Output Push-Pull

```c
#define GPIOC_CRH ((volatile uint32_t *)0x40011004)

*GPIOC_CRH &= ~(0xFU << 20);
*GPIOC_CRH |=  (0x2U << 20);
```

PC13 uses bits 23:20 in the GPIOC_CRH register.

Configuration value `0010` selects general-purpose push-pull output at 2 MHz.

### Turn LED ON

```c
#define GPIOC_ODR ((volatile uint32_t *)0x4001100C)

*GPIOC_ODR &= ~(1U << 13);
```

### Turn LED OFF

```c
*GPIOC_ODR |= (1U << 13);
```

## 5. Project Structure

```text
fastbit_video_demo/
│
├── main.c
├── led.c
├── led.h
├── stm32_startup.c
├── stm32_ls.ld
├── Makefile
│
├── main.o
├── led.o
├── stm32_startup.o
│
└── final.elf
```

## 6. Build Instructions

Navigate to the project directory:

```bash
cd ~/bare_metal_learning/fastbit_video_demo
```

Clean previous build files:

```bash
make clean
```

Compile and link:

```bash
make
```

The generated firmware is:

```text
final.elf
```

Convert ELF to Intel HEX:

```bash
arm-none-eabi-objcopy -O ihex final.elf final.hex
```

## 7. Flashing Using USB-to-TTL

The STM32F103C8T6 supports UART programming through its built-in system bootloader.

### UART Connections

| USB-to-TTL | STM32 Blue Pill |
|---|---|
| TX | PA10 (USART1_RX) |
| RX | PA9 (USART1_TX) |
| GND | GND |
| 3.3V | 3.3V (optional power connection) |

Use 3.3V UART logic levels.

### Boot Configuration

| Pin | Configuration |
|---|---|
| BOOT0 | HIGH |
| BOOT1 (PB2) | LOW |

Set the boot pins and reset the board.

### Identify Serial Port

```bash
ls /dev/ttyUSB*
```

Example:

```text
/dev/ttyUSB0
```

### Detect STM32 Bootloader

```bash
sudo stm32flash /dev/ttyUSB0
```

### Flash Firmware

```bash
sudo stm32flash -w final.hex -v -g 0x0 /dev/ttyUSB0
```

After successful programming:

1. Set BOOT0 LOW.
2. Keep BOOT1 LOW.
3. Press RESET.

The application will start executing from internal Flash.

## 8. Expected Output

The onboard PC13 LED should blink continuously.

```text
LED ON  → Delay
LED OFF → Delay
Repeat
```

## 9. Learning Outcomes

Through this project, the following embedded concepts are demonstrated:

- STM32 memory-mapped peripheral registers
- RCC peripheral clock configuration
- GPIO register programming
- GPIO input/output configuration
- Active-LOW LED control
- ARM Cortex-M3 bare-metal development
- Startup code and linker script basics
- Compilation and linking using ARM GCC
- UART system bootloader programming

## 10. Future Improvements

- Implement GPIO toggle functionality.
- Add support for multiple LEDs.
- Implement button input using GPIO.
- Replace software delay with SysTick timer.
- Implement interrupt-driven GPIO control.
- Create a reusable GPIO low-level driver.

---

**Platform:** STM32F103C8T6 Blue Pill  
**Core:** ARM Cortex-M3  
**Programming Language:** Embedded C  
**Toolchain:** GNU Arm Embedded Toolchain  
**Development Style:** Bare-metal / Register-level programming  
**Flashing Method:** UART System Bootloader
