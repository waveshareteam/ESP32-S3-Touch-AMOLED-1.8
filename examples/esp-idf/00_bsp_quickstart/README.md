# 00_bsp_quickstart

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Adjust brightness and check storage from an LVGL dashboard.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8
- Optional FAT microSD card

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

Drag the slider to change brightness. Refresh checks the card and writes `/sdcard/bsp.txt`.

## Troubleshooting

The dashboard still works without a card.
