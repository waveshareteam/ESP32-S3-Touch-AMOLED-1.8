# 91_pcf85063_rtc

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Read the PCF85063A real-time clock once per second.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

Serial output shows the advancing date and time.

## Troubleshooting

Invalid clock contents trigger a sample date of 1 January 2026.
