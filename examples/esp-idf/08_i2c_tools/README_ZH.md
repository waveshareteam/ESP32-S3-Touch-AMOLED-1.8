# 08_i2c_tools

[English](README.md) | [简体中文](README_ZH.md)

## 功能

扫描板载 I²C 总线上的应答地址。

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

串口输出十六进制地址表。

## 常见问题

复位可再次扫描，默认引脚使用板载共享总线。
