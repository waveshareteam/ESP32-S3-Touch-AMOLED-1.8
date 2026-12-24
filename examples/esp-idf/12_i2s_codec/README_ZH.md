# 12_i2s_codec

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 I²S 向 ES8311 发送正弦波。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8
- 连接到板上的扬声器

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

默认设置下，扬声器持续播放 440 Hz 音调。

## 常见问题

程序通过触摸地址 `0x15` 识别 V2，探测失败时使用原版音量，可在 **Example audio configuration** 调整两版预设值。
