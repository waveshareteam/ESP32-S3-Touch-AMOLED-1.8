# V1_10_LVGL_PCF85063_simpleTime

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 LVGL 标签中显示 PCF85063 日期和时间。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V1_10_LVGL_PCF85063_simpleTime.ino) 并上传。

## 预期现象

屏幕标签和串口显示更新后的时钟读数。

## 常见问题

启动时会向 RTC 写入固定的初始时间。
