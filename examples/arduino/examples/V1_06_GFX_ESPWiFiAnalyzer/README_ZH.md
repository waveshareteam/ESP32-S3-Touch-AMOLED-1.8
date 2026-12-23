# V1_06_GFX_ESPWiFiAnalyzer

[English](README.md) | [简体中文](README_ZH.md)

## 功能

扫描附近的 Wi-Fi 接入点并绘制信号强度。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V1_06_GFX_ESPWiFiAnalyzer.ino) 并上传。

## 预期现象

图表显示附近网络占用的信道。

## 常见问题

扫描无需填写网络凭据。
