# V1_11_LVGL_QMI8658_ui

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Plot QMI8658 acceleration in LVGL.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)

## How to Run

Install Arduino-ESP32 as listed in the [repository README](../../../../README.md) and set the sketchbook location to `examples/arduino/`. Select **ESP32S3 Dev Module**, **Flash Size → 16MB (128Mb)** and **Partition Scheme → 16M Flash (3MB APP/9.9MB FATFS)**, then open and upload [the sketch](V1_11_LVGL_QMI8658_ui.ino).

## Expected Result

Move the board to change the three colored traces.

## Troubleshooting

The sketch stops if the sensor fails to initialize.
