# 02_hello_world

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取芯片和内存信息并重启。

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

串口显示芯片特性和从 10 开始的倒计时。

## 常见问题

倒计时结束后程序会主动重启。
