# 08_i2c_tools

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Scan the onboard I²C bus for responding addresses.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

The serial monitor shows a hexadecimal address grid.

## Troubleshooting

Reset to repeat the scan. The default pins use the shared board bus.
