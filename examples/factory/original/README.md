# Brookesia Phone V1

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Build the Brookesia Phone launcher, media apps, clock, settings and Xiaozhi voice client with LVGL 9.4. See the [component guide](../components/README.md) for app details.

## Hardware Required

ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168). Add a speaker for audio and a FAT microSD card for gallery, video and recording.

## How to Run

Activate ESP-IDF v6.1.1 and run these commands in this directory.

```bash
python -m pip install esp-bmgr-assist==0.8.3
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

The launcher opens with 11 apps. Music and voice prompts are included in the SPIFFS image.

## Troubleshooting

Both revisions share one board name. Touch address `0x15` selects CO5300 and CST820, and `0x38` selects SH8601 and FT3168. Check the touch connection if neither responds.
