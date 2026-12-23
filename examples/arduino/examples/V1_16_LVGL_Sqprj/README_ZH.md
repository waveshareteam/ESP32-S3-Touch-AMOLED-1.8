# V1_16_LVGL_Sqprj

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 SquareLine 界面中组合网络时间、姿态和亮度控制。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)
- 网络校时需要 2.4 GHz Wi-Fi

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V1_16_LVGL_Sqprj.ino) 并上传。

## 预期现象

圆弧持续变化，联网后时钟更新。

## 常见问题

使用网络时间前请在本地设置 `SSID` 和 `PWD` 再上传。
