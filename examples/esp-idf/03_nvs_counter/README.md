# 03_nvs_counter

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Store a boot counter in NVS.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

Press reset to see a larger saved count on the serial monitor.

## Troubleshooting

Erasing NVS clears the count.
