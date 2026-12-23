# 02_hello_world

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Read chip and memory information, then restart.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

Serial output shows the chip features and a countdown from 10.

## Troubleshooting

The restart at zero is intentional.
