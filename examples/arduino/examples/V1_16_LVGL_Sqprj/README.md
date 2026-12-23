# V1_16_LVGL_Sqprj

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Combine a SquareLine UI with Wi-Fi time, motion and brightness controls.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)
- 2.4 GHz Wi-Fi for network time

## How to Run

Install Arduino-ESP32 as listed in the [repository README](../../../../README.md) and set the sketchbook location to `examples/arduino/`. Select **ESP32S3 Dev Module**, **Flash Size → 16MB (128Mb)** and **Partition Scheme → 16M Flash (3MB APP/9.9MB FATFS)**, then open and upload [the sketch](V1_16_LVGL_Sqprj.ino).

## Expected Result

The arc moves and the clock updates once connected.

## Troubleshooting

Set `SSID` and `PWD` locally before uploading to enable network time.
