# 00_board_check

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过串口查看芯片、Flash、PSRAM 和板级功能。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

启动报告后会定期输出剩余内存。

## 常见问题

显示和音频标志来自板级配置，程序不会启动这些器件。
