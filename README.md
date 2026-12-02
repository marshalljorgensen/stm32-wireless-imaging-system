# STM32L452 Wireless Imaging System

Custom STM32L452 board for my ECEN 435 (Embedded Systems) class at UNL, Fall 2026. It takes pictures with an OV2640 camera, gets GPS coordinates from another board over CAN, reads a proximity sensor, and sends images over Wi-Fi to the [8051 computer](https://github.com/marshalljorgensen/8051-computer-system) I built in a previous class. The STM32 sends each image to an ESP32-C6, which sends it over Wi-Fi to an ESP-01S on the 8051 board. The ESP-01S passes it to the 8051 over UART at 19200 baud, and the 8051 draws it on its LCD.

<p align="center"><img src="images/board.jpg" width="550" alt="STM32 imaging board"></p>

## Firmware

Written in C with the STM32 HAL and FreeRTOS. There are four tasks:

- cam: captures a JPEG and sends it to the ESP32-C6 over UART using DMA
- gps: requests coordinates from the GPS board over CAN
- USB: command line over USB CDC
- prox: polls the VCNL4040 proximity sensor over I2C every 500 ms

Each shared peripheral (SPI1, I2C1, USB) has a mutex. Semaphores are used as flags between tasks and DMA callbacks, and queues pass commands to the USB and prox tasks. Status is shown on an SSD1306 OLED.

USB commands: `help`, `pic`, `gps`, `prox` (start proximity readings), `exit` (stop them).

## Hardware

2-layer surface-mount board designed in KiCad, 64.3 x 57.3 mm, with ground stitching. Main parts: STM32L452CET6, ESP32-C6-WROOM-1, ArduCAM OV2640 module, VCNL4040, SN65HVD231 CAN transceiver, IS62WVS2568 SPI SRAM, SSD1306 OLED, XC6210 LDO and a USB-C connector. The KiCad files and Gerbers are in `hardware/`.

## Building

Only my code and the CubeMX config are in this repo. To build:

1. Open `firmware/Code.ioc` in STM32CubeMX and generate code. This adds the HAL, CMSIS, FreeRTOS and USB middleware.
2. Add the third-party drivers I used: the ArduCAM driver and its STM32 SPI/DMA example code (https://github.com/ArduCAM) and the SSD1306 library (https://github.com/afiskon/stm32-ssd1306).
3. Run `make` and flash with an ST-Link.

CubeMX-generated files keep their STMicroelectronics license headers. My code is in the USER CODE sections and in `delay.c`, `gps.c`, `prox.c` and `usb.c`.
