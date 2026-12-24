# 13_display_colorbar

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Render eight RGB565 bars over QSPI.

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

The display shows vertical bars and the serial log reports the detected revision.

## Troubleshooting

The touch controller must respond for panel selection. V2 at `0x15` uses a horizontal offset of 16 pixels and V1 at `0x38` uses zero.
