# V1_10_LVGL_PCF85063_simpleTime

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Show the PCF85063 time and date in an LVGL label.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)

## How to Run

Install Arduino-ESP32 as listed in the [repository README](../../../../README.md) and set the sketchbook location to `examples/arduino/`. Select **ESP32S3 Dev Module**, **Flash Size → 16MB (128Mb)** and **Partition Scheme → 16M Flash (3MB APP/9.9MB FATFS)**, then open and upload [the sketch](V1_10_LVGL_PCF85063_simpleTime.ino).

## Expected Result

The label and serial output show updated clock values.

## Troubleshooting

Setup writes a fixed starting time to the RTC.
