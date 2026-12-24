# V1_09_LVGL_change_background

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Switch between two LVGL backgrounds.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)

## How to Run

Install Arduino-ESP32 as listed in the [repository README](../../../../README.md) and set the sketchbook location to `examples/arduino/`. Select **ESP32S3 Dev Module**, **Flash Size → 16MB (128Mb)** and **Partition Scheme → 16M Flash (3MB APP/9.9MB FATFS)**, then open and upload [the sketch](V1_09_LVGL_change_background.ino).

## Expected Result

Tap the buttons to fade between screens.

## Troubleshooting

The sketch uses the bundled `ui_b` library.
