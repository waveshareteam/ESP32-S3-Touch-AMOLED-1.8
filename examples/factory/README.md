# Brookesia Phone V2

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Build the Brookesia Phone launcher, media apps, clock, settings and Xiaozhi voice client with LVGL 9.4. See the [component guide](components/README.md) for app details.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820). Add a speaker for audio and a FAT microSD card for gallery, video and recording.

## How to Run

Activate ESP-IDF v6.1.1 and run these commands in this directory.

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

The launcher opens with 11 apps. Music and voice prompts are included in the SPIFFS image.

## Troubleshooting

V2 uses the managed BSP 2.0.3. For SH8601 hardware use the [V1 project](original/).
