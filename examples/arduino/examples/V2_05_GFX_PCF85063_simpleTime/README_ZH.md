# V2_05_GFX_PCF85063_simpleTime

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 Arduino_GFX 显示 PCF85063 时间。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820)

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V2_05_GFX_PCF85063_simpleTime.ino) 并上传。

## 预期现象

屏幕上的时间逐秒更新。

## 常见问题

每次启动时程序都会向 RTC 写入固定的初始日期和时间。
