# 12_i2s_codec

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Send a sine wave to the ES8311 over I²S.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8
- Speaker connected to the board

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

The speaker plays a continuous 440 Hz tone at the default settings.

## Troubleshooting

The board probes touch address `0x15` for V2 and falls back to the original volume if detection fails. Adjust either preset under **Example audio configuration**.
