# V2_11_LVGL_QMI8658_ui

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 LVGL 绘制 QMI8658 加速度曲线。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820)

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V2_11_LVGL_QMI8658_ui.ino) 并上传。

## 预期现象

移动开发板可观察三条彩色曲线变化。

## 常见问题

传感器初始化失败时程序会停止更新。
