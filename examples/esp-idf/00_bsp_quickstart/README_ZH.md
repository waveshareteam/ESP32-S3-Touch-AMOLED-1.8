# 00_bsp_quickstart

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 LVGL 面板上调节亮度并检查存储卡。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8
- 可选 FAT 格式 microSD 卡

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

拖动滑块可改变亮度，刷新会检测存储卡并写入 `/sdcard/bsp.txt`。

## 常见问题

未插卡时仍可操作面板。
