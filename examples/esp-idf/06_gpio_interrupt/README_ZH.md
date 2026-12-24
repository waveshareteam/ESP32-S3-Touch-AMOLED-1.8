# 06_gpio_interrupt

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过队列处理 GPIO 双边沿中断并消抖。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8
- 使用默认上拉，在空闲输入引脚与地之间接按键

## 怎么运行

在 **Example GPIO interrupt configuration** 中设置输入引脚。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

按下并松开按键时，串口输出引脚、电平和时间戳。

## 常见问题

默认值 `-1` 禁用中断，默认消抖时间为 50 ms。
