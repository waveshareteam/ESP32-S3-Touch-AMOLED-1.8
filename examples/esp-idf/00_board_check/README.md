# 00_board_check

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Report CPU, flash, PSRAM and board capabilities over serial.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

The startup report is followed by free heap readings.

## Troubleshooting

The display and audio flags describe the board configuration. The test does not drive those devices.
