# 09_sdmmc

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 SDMMC 挂载 microSD 卡并测试 FAT 文件操作。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8
- 可写的 FAT 格式 microSD 卡

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

串口输出改名后的文件内容，随后显示卸载结果。

## 常见问题

请使用测试卡，程序可能覆盖根目录中的 `hello.txt`、`foo.txt` 和 `nihao.txt`。
