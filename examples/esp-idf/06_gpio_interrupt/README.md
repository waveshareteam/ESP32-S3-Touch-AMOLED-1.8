# 06_gpio_interrupt

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Queue both edges of a GPIO interrupt and debounce them.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8
- Button between a spare input and ground with the default pull-up

## How to Run

Set the pin under **Example GPIO interrupt configuration**.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

Press and release the button to print the pin, level and timestamp.

## Troubleshooting

The default `-1` disables the interrupt. The default debounce interval is 50 ms.
