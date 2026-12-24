# V2_13_LVGL_Widgets

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the LVGL music player interface.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820)

## How to Run

Install Arduino-ESP32 as listed in the [repository README](../../../../README.md) and set the sketchbook location to `examples/arduino/`. Select **ESP32S3 Dev Module**, **Flash Size → 16MB (128Mb)** and **Partition Scheme → 16M Flash (3MB APP/9.9MB FATFS)**, then open and upload [the sketch](V2_13_LVGL_Widgets.ino).

## Expected Result

Touch the playback controls and browse the demo tracks.

## Troubleshooting

The active call is `lv_demo_music()`. Use example 15 for speaker playback.
