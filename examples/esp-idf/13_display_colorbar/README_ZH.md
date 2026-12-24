# 13_display_colorbar

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 QSPI 绘制八条 RGB565 色条。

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

屏幕显示竖向色条，串口报告检测到的硬件版本。

## 常见问题

选屏前需要触摸控制器应答。V2 在 `0x15` 应答，横向偏移为 16 像素，V1 在 `0x38` 应答，偏移为零。
