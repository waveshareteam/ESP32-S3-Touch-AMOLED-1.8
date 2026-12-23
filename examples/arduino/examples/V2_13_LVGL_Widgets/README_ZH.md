# V2_13_LVGL_Widgets

[English](README.md) | [简体中文](README_ZH.md)

## 功能

运行 LVGL 音乐播放器界面。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820)

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V2_13_LVGL_Widgets.ino) 并上传。

## 预期现象

可触摸播放控件并浏览演示曲目。

## 常见问题

默认调用 `lv_demo_music()`，扬声器播放请使用示例 15。
