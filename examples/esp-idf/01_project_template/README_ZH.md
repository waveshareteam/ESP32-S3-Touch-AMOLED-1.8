# 01_project_template

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以含托管板级支持的精简工程为起点。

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

串口显示 I²C 引脚和分辨率，随后反复输出 `template running`。

## 常见问题

模板不会启动显示屏。
