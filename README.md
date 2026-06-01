# STM32 TFT Digital Portrait

Embedded digital portrait frame built with an STM32F446RE microcontroller, an ST7789-based 240x320 TFT display and an SD card module. The application reads 24-bit BMP images from the SD card using FatFs, converts each line from BGR888 to RGB565 and renders the images on the TFT display in portrait orientation.

## Overview

This project demonstrates a simple embedded graphics application using STM32CubeIDE and the STM32 HAL. Images stored on a microSD card are loaded sequentially and shown on a TFT display, creating a digital portrait/photo-frame style application.

The main goal of the project is to combine:

- SD card access through SPI and FatFs;
- BMP file parsing on a microcontroller;
- RGB888/BGR888 to RGB565 conversion;
- ST7789 TFT display control;
- UART debug messages for runtime diagnostics;
- modular display driver configuration through `st7789_conf.h`.

## Features

- Displays multiple BMP images from an SD card.
- Supports uncompressed 24-bit BMP files.
- Converts BMP BGR888 pixel data to RGB565 for the TFT display.
- Draws images line by line to reduce RAM usage.
- Uses FatFs for filesystem access.
- Uses UART logs to report mount, file, parsing and drawing status.
- Includes a configurable ST7789 driver with support for SPI or 8-bit 8080 parallel interface.
- Current project configuration targets the 8-bit parallel interface for the TFT display.

## Hardware

Tested project target:

- **Microcontroller board:** STM32 Nucleo-F446RE / STM32F446RETx
- **Display:** ST7789 TFT, 240x320 pixels
- **Storage:** microSD card module using SPI
- **Debug interface:** USART2 at 115200 baud

## Current Pin Configuration

### SD Card

| Signal | STM32 Pin |
| --- | --- |
| SPI bus | SPI1 |
| CS | PB6 |

### ST7789 TFT - 8-bit Parallel Interface

| Signal | STM32 Pin |
| --- | --- |
| CS | PB0 |
| RS / DC | PA4 |
| WR | PA1 |
| RD | PA0 |
| RST | PC1 |
| D0 | PA9 |
| D1 | PC7 |
| D2 | PA10 |
| D3 | PB3 |
| D4 | PB5 |
| D5 | PB4 |
| D6 | PB10 |
| D7 | PA8 |

> The backlight pin is currently disabled in `st7789_conf.h` and should be wired or controlled externally depending on the display module.

## SD Card Image Format

The application expects image files in the following path pattern:

```text
/images/img0.bmp
/images/img1.bmp
/images/img2.bmp
...
```

The number of images is configured in `Core/Src/main.c`:

```c
#define IMAGES_COUNT     23U
#define IMAGES_DELAY_MS  3000U
```

Supported BMP format:

- uncompressed BMP;
- 24 bits per pixel;
- maximum size: 240x320 pixels;
- image dimensions must not exceed the active display resolution.

## How It Works

1. The MCU initializes HAL, system clock, GPIO, SPI1, USART2 and FatFs.
2. The ST7789 display is initialized and cleared.
3. The application loops through the configured image list.
4. For each image, the firmware:
   - mounts the SD card filesystem;
   - opens the BMP file;
   - reads and validates the BMP header;
   - checks image size, bit depth and compression;
   - reads each BMP row;
   - converts pixels from BGR888 to RGB565;
   - writes each line to the TFT display;
   - closes the file and unmounts the filesystem.

## Project Structure

```text
Core/
  Inc/
    st7789.h          Public API for the ST7789 display driver
    st7789_conf.h     Display driver configuration
    fatfs_sd.h        SD card low-level interface header
  Src/
    main.c            Main application and BMP drawing routine
    st7789.c          ST7789 display driver implementation
    fatfs_sd.c        SD card SPI low-level implementation
    fonts.c           Font data used by the display driver
FATFS/                CubeMX FatFs glue code
Drivers/              STM32 HAL and CMSIS drivers
Middlewares/          FatFs middleware
*.ioc                 STM32CubeMX project configuration
```

## Building and Running

1. Open the project folder with **STM32CubeIDE**.
2. Confirm that the target MCU is **STM32F446RETx**.
3. Build the project.
4. Format a microSD card with a FAT-compatible filesystem.
5. Create an `images` folder in the root of the SD card.
6. Add the BMP files using the expected names: `img0.bmp`, `img1.bmp`, etc.
7. Flash the firmware to the board.
8. Open a serial monitor at **115200 baud** to view debug messages.

## Notes

- The display driver is configured in `Core/Inc/st7789_conf.h`.
- The current TFT interface is configured as `ST7789_INTERFACE_PARALLEL`.
- SPI1 is used by the SD card interface.
- If the display appears mirrored, inverted or shifted, adjust the MADCTL and offset definitions in `st7789.h` and `st7789_conf.h`.
- Large images are rendered line by line to avoid allocating a full framebuffer in RAM.

## Possible Improvements

- Mount the SD card once during initialization instead of mounting/unmounting for every image.
- Replace repeated `sprintf` calls with `snprintf` for safer string formatting.
- Add support for top-down BMP files with negative height.
- Add support for image scaling or centering.
- Add a default error screen on the TFT when an image cannot be loaded.
- Add DMA support for faster display transfers when using SPI mode.
- Add a sample `/images` folder with small placeholder BMPs or document the expected assets separately.

## License

This repository contains STM32Cube-generated files and STMicroelectronics HAL/CMSIS components, which keep their original license terms. Add a project-level license only for your own application and driver code if you intend to publish it as open source.
