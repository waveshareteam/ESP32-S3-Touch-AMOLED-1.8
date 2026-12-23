# 13_display_colorbar

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Render eight RGB565 bars over QSPI.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

The display shows vertical bars and the serial log reports the detected revision.

## Troubleshooting

The V2 horizontal offset depends on the touch controller responding at `0x15`.
