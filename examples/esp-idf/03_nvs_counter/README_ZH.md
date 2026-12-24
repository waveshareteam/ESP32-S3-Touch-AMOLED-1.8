# 03_nvs_counter

[English](README.md) | [简体中文](README_ZH.md)

## 功能

将启动次数保存到 NVS。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

按复位键后，串口显示的启动次数会增加。

## 常见问题

擦除 NVS 会清空计数。
