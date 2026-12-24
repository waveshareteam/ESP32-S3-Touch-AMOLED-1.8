# 05_gpio_io

[English](README.md) | [简体中文](README_ZH.md)

## 功能

翻转输出电平并从输入端回读。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8
- 连接两个空闲 GPIO 的跳线

## 怎么运行

在 **Example GPIO configuration** 中设置输入和输出引脚。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

接好跳线后，串口显示的输入值随输出变化。

## 常见问题

默认两项均为 `-1`，程序不会驱动引脚。
