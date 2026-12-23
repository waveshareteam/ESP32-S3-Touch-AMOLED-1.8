# 92_qmi8658_imu

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Read acceleration, angular velocity and temperature from the QMI8658.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

Tilt the board to change the three-axis readings in the log.

## Troubleshooting

The detected address and chip ID appear in the startup log.
