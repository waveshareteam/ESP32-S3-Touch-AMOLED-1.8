# 04_freertos_tasks

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过队列在两个 FreeRTOS 任务间传递带序号的消息。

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

生产者和消费者输出对应序号，消费者还会打印时间。

## 常见问题

暂无。
