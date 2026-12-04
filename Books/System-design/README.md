# Embedded System Design from Scratch: Bare-Metal STM32 with the Arduino IDE

Companion repository for Level 1 of the Embedded System Skillup Series.

## Introduction

This repository holds the complete code and the Lab Manual for the book. The book teaches embedded system design on the STM32F103C8 microcontroller (Arm Cortex-M3, 72 MHz, 64 KB Flash, 20 KB SRAM) on the low-cost Blue Pill board. The chapters print only short code excerpts. Every excerpt is here as a complete sketch that builds and runs.

### Approach

All code is register-level C for the STM32F103C8. Each driver writes the peripheral registers directly, as the reference manual (RM0008) describes them. The Arduino IDE is used only as the toolchain: it compiles, links and uploads the program. No Arduino API function or Arduino library is called. The one exception is the comparison sketch in `side_projects/ch01/blink_size_compare/`, which compares the Flash and SRAM use of the Arduino API with the register-level code.

This approach has two results. First, the reader sees every register write between the program and the hardware. Second, the code does not depend on the IDE: the same source tree also builds in STM32CubeIDE or with a Makefile (book Chapter 4, Appendix F).

### The main project: EnviroNode

EnviroNode is a networked environment monitor and fan controller. It runs through the whole book. Each chapter adds one milestone, and each milestone has a Git tag in `enviro_node/`:

| Milestone | Chapter | New in this milestone |
| --- | --- | --- |
| v0.1 | 1 | LED blink from direct register writes |
| v0.2 | 2 | 72 MHz system clock from the 8 MHz crystal |
| v0.3 | 3 | Heartbeat LED, alarm LED, two buttons, relay output |
| v0.4 | 4 | Layered drivers, SysTick time base, host unit tests, STM32CubeIDE port |
| v0.5 | 5 | ADC readings: setpoint, light, NTC temperature, chip temperature, supply voltage |
| v0.6 | 6 | UART debug console with a command-line interface |
| v0.7 | 7 | Interrupt-driven buttons, timers and console; non-blocking main loop |

The side projects in `side_projects/` apply the methods of each chapter to small, separate devices, such as a traffic light, a battery monitor and a rotary encoder.

### Classroom use

The Lab Manual in `lab_manual/` supports a course based on the book. Each lab has a lab sheet and a wiring diagram, with the objective, parts list, procedure, expected results, observation tables, checkpoint questions and instructor notes. The starter and solution code for each lab is in `book_code/chNN/`.

### Hardware

- STM32F103C8 Blue Pill board
- ST-Link V2 programmer (SWD), for upload and debug
- 3.3 V USB-UART adapter, for the serial console (from Chapter 5)
- Breadboard and the parts in each lab sheet
- Logic analyzer or oscilloscope, for timing measurements in several labs (from Chapter 2)

## Layout

| Folder | Content |
| --- | --- |
| `book_code/chNN/` | Every excerpt printed in chapter NN, as a complete sketch that builds |
| `enviro_node/` | The main project; one Git tag per milestone (`v0.1` ... `v1.0`) |
| `side_projects/chNN/` | Side projects for each chapter |
| `lab_manual/` | Lab Manual: one folder per lab with the lab sheet and wiring diagram |
| `tools/` | Python tools (map summary, Arduino-symbol check, NTC table generator, serial terminal; later: ENP master, log tools) |

## Sketch structure

Each sketch folder follows the same pattern, so the code moves unchanged to STM32CubeIDE or a Makefile build (book Chapter 4, Appendix F):

```text
<sketch>/
  <sketch>.ino          setup() calls app_main(); nothing else
  src/app/              app_main.c, app_main.h
  src/drivers/          register-level drivers (clock.c, chip_id.c, ...)
  src/board/            board.h pin map, board.c (EnviroNode, from Ch 4)
  src/utils/            hardware-independent modules (from Ch 4)
  tests/                host unit tests, not compiled by the IDE (from Ch 4)
```

Run the host unit tests with `make -C enviro_node/tests` (needs gcc on the PC). Side projects with pure-C modules have their own `tests/` folder. From Chapter 5 the sketches print through a USB-UART adapter on PA9/PA10 at 115200 8N1 (book Figure 5.15). From Chapter 7 every sketch has a copy of `build_opt.h`, because the book's drivers define interrupt handlers that the Arduino core would otherwise also define.

The Arduino IDE compiles all files under `src/` recursively. Drivers are copied into each sketch that uses them, because a sketch cannot include files outside its own folder.

## Board settings

Use book Table 1.4 for every sketch: Generic STM32F1 series, BluePill F103C8, STM32CubeProgrammer (SWD), U(S)ART support Disabled, USB support None, Optimize Smallest (-Os).

## Status

| Chapter | book_code | enviro_node | side_projects | lab_manual |
| --- | --- | --- | --- | --- |
| 1 | lab1_1_blink, lab1_2_chip_id | v0.1 | lab_box, blink_size_compare | Lab 1.1, 1.2 |
| 2 | lab2_1_clock_72mhz, lab2_2_mco, ex2_7_mini_header, ex2_8_disassembly | v0.2 | clock_explorer, memory_map_poster | Lab 2.1, 2.2 |
| 3 | lab3_1_led, lab3_2_button_debounce, lab3_3_relay_opto, lab3_4_r2r_dac, enviro_node_v0_3 | v0.3 | traffic_light, electronic_dice, reaction_game, binary_counter | Lab 3.1-3.4 |
| 4 | ex4_1_c_cpp_linkage, ex4_4_systick_delay | v0.4 | button_module, led_pattern, keypad_4x4 | Lab 4.1, 4.2 |
| 5 | lab5_1_pot_read, lab5_2_sample_time, lab5_3_thermistor, ex5_4_scan_injected, ex5_5_continuous_awd, ex5_6_filters, enviro_node_v0_5 | v0.5 | night_lamp, battery_monitor, joystick, soil_moisture, r2r_loopback | Lab 5.1-5.3 |
| 6 | lab6_1_hello, lab6_2_echo_console, lab6_3_two_boards, ex6_3_printf_cost, enviro_node_v0_6 | v0.6 | rgb_lamp, gps_nmea, csv_logger | Lab 6.1-6.3 |
| 7 | lab7_1_exti_button, lab7_2_systick_leds, lab7_3_uart_irq_console, lab7_4_hardfault, ex7_3_race_condition, enviro_node_v0_7 | v0.7 (current) | reaction_timer, door_alarm, rotary_encoder | Lab 7.1-7.4 |
