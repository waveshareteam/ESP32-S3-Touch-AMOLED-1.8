# V1_12_LVGL_AXP2101_ADC_Data

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取 AXP2101 电源数据并切换 ADC 测量状态。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V1_12_LVGL_AXP2101_ADC_Data.ino) 并上传。

## 预期现象

屏幕随 ADC 状态变化显示电源读数。

## 常见问题

读取电池数据时需要连接电池。
