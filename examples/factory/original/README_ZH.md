# Brookesia Phone V1

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 LVGL 9.4 构建 Brookesia Phone 桌面、媒体应用、时钟、设置和小智语音客户端，详见[组件说明](../components/README_ZH.md)。

## 硬件需求

ESP32-S3-Touch-AMOLED-1.8 V1 (SH8601 / FT3168)。播放音频需接扬声器，使用相册、视频和录音需准备 FAT 格式的 microSD 卡。

## 怎么运行

激活 ESP-IDF v6.1.1 后在当前目录运行下列命令。

```bash
python -m pip install esp-bmgr-assist==0.8.3
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

桌面显示 11 个应用，SPIFFS 镜像内含音乐和语音提示。

## 常见问题

V1 使用 waveshare/waveshare_boards 0.3.9，CO5300 硬件请改用 [V2 工程](../README_ZH.md)。
