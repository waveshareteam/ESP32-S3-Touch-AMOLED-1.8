# 10_wifi_station

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以 Station 模式加入无线网络。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.8
- 2.4 GHz 无线接入点

## 怎么运行

在 **Example Wi-Fi station configuration** 中填写网络名称和密码。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_8
idf.py set-target esp32s3
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

串口显示分配到的 IP 地址或连接失败信息。

## 常见问题

网络凭据默认为空，默认最低认证模式为 WPA2-PSK。
