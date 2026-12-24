# 05_gpio_io

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Toggle an output and read it back through an input.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8
- Jumper between two unused GPIOs

## How to Run

Select both pins under **Example GPIO configuration**.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

With the jumper connected, the printed input follows the output.

## Troubleshooting

Both defaults are `-1`, which leaves the pins idle.
