# 92_qmi8658_imu

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取 QMI8658 的加速度、角速度和温度。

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

倾斜开发板即可观察串口中的三轴读数变化。

## 常见问题

可在启动日志中查看检测到的地址和芯片标识。
