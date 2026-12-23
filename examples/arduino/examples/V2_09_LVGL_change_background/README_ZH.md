# V2_09_LVGL_change_background

[English](README.md) | [简体中文](README_ZH.md)

## 功能

切换两种 LVGL 背景。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820)

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V2_09_LVGL_change_background.ino) 并上传。

## 预期现象

点击按钮可在两个画面之间渐变切换。

## 常见问题

此草图使用随附的 `ui_b` 库。
