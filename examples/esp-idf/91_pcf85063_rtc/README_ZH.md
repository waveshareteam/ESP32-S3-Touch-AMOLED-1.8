# 91_pcf85063_rtc

[English](README.md) | [简体中文](README_ZH.md)

## 功能

每秒读取一次 PCF85063A 实时时钟。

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

串口输出不断更新的日期和时间。

## 常见问题

时钟数据无效时，程序会写入 2026 年 1 月 1 日的示例时间。
