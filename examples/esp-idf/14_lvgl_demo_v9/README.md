# 14_lvgl_demo_v9

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the LVGL 9 widgets demo on the touch display.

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

Touch the widgets to change their values or switch views.

## Troubleshooting

The demo requires `CONFIG_LV_USE_DEMO_WIDGETS`, enabled in the project defaults.
