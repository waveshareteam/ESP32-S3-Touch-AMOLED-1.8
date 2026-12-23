# V1_14_LVGL_SD_Test

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Inspect a microSD card from LVGL.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)
- FAT microSD card

## How to Run

Install Arduino-ESP32 as listed in the [repository README](../../../../README.md) and set the sketchbook location to `examples/arduino/`. Select **ESP32S3 Dev Module**, **Flash Size → 16MB (128Mb)** and **Partition Scheme → 16M Flash (3MB APP/9.9MB FATFS)**, then open and upload [the sketch](V1_14_LVGL_SD_Test.ino).

## Expected Result

The display lists card information and root directory entries.

## Troubleshooting

Insert the card before resetting the board.
