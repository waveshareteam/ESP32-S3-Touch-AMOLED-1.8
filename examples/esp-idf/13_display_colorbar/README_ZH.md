# 13_display_colorbar

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 QSPI 绘制八条 RGB565 色条。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8

## 怎么运行

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

屏幕显示竖向色条，串口报告检测到的硬件版本。

## 常见问题

V2 的水平偏移取决于触摸控制器是否在 `0x15` 应答。
