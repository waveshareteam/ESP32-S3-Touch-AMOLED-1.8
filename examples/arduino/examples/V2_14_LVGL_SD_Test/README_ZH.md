# V2_14_LVGL_SD_Test

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 LVGL 中查看 microSD 卡。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820)
- FAT 格式 microSD 卡

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V2_14_LVGL_SD_Test.ino) 并上传。

## 预期现象

屏幕显示存储卡信息和根目录条目。

## 常见问题

请在复位前插卡。
