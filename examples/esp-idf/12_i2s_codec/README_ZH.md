# 12_i2s_codec

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 I²S 向 ES8311 发送正弦波。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8
- 连接到板上的扬声器

## 怎么运行

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

默认设置下，扬声器持续播放 440 Hz 音调。

## 常见问题

程序探测触摸地址 `0x15` 选择音量，可在 **Example audio configuration** 调整两版预设值。
