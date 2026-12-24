# 03_nvs_counter

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Store a boot counter in NVS.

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

Press reset to see a larger saved count on the serial monitor.

## Troubleshooting

Erasing NVS clears the count.
