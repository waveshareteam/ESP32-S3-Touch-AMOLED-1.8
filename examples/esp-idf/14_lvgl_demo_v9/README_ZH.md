# 14_lvgl_demo_v9

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在触摸屏上运行 LVGL 9 控件演示。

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

触摸控件可更改数值或切换视图。

## 常见问题

工程默认启用了演示所需的 `CONFIG_LV_USE_DEMO_WIDGETS`。
