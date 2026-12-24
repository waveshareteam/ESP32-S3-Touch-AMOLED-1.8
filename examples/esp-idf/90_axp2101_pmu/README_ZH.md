# 90_axp2101_pmu

[English](README.md) | [简体中文](README_ZH.md)

## 功能

查看 AXP2101 电源轨和电池状态。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8
- 读取电池数据时可接电池

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

串口列出各电源轨的启用状态和电压。

## 常见问题

工程默认禁用 PMU 中断引脚。仅识别为 V1 时才设置充电参数。
