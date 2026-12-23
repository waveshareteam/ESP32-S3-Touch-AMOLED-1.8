# 10_wifi_station

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Join a wireless network in station mode.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8
- 2.4 GHz access point

## How to Run

Enter the SSID and password under **Example Wi-Fi station configuration**.

```bash
idf.py set-target esp32s3
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The log shows the assigned IP address or a connection failure.

## Troubleshooting

Credentials start empty and the default minimum authentication mode is WPA2-PSK.
