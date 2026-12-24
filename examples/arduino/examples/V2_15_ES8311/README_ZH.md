# V2_15_ES8311

[English](README.md) | [简体中文](README_ZH.md)

## 功能

播放 PCM 样本并将麦克风输入回送至 ES8311 输出。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820)
- 连接到板上的扬声器

## 怎么运行

按[仓库首页](../../../../README_ZH.md)安装对应版本的 Arduino-ESP32，将项目文件夹设为 `examples/arduino/`。选择 **ESP32S3 Dev Module**，将 **Flash Size** 设为 **16MB (128Mb)**、**Partition Scheme** 设为 **16M Flash (3MB APP/9.9MB FATFS)**，打开[草图](V2_15_ES8311.ino) 并上传。

## 预期现象

音乐片段结束后，扬声器回放麦克风声音。

## 常见问题

请让扬声器远离麦克风，减少啸叫。
