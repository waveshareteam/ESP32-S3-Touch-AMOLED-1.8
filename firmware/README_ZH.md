# 出厂固件

[English](README.md) | [简体中文](README_ZH.md)

硬件版本必须与固件匹配：V1 使用 SH8601 / FT3168，V2 使用 CO5300 / CST820。两个版本不可混烧。

| 文件 | 版本日期 | 适用硬件 | 用途 | 烧录偏移 |
| --- | --- | --- | --- | --- |
| [ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20261118.bin](ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20261118.bin) | 2026-11-18 | V2 | ESP-Brookesia 出厂恢复 | `0x0` |
| [ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20260915.bin](ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20260915.bin) | 2026-09-15 | V1 | ESP-Brookesia 出厂恢复 | `0x0` |

原始镜像保留，规范命名副本与对应原文件的 SHA-256 完全一致。固件中心通过 [manifest.json](manifest.json) 只登记基础型号 ESP32-S3-Touch-AMOLED-1.8，按日期提供两个可选固件版本。默认日期最新的 20261118 固件仅适用于 V2；V1 硬件必须选择 20260915 固件。

| 原文件 | 适用硬件 | SHA-256 |
| --- | --- | --- |
| [ESP32-S3-Touch-AMOLED-1.8-V2-FactoryOnly-260915.bin](ESP32-S3-Touch-AMOLED-1.8-V2-FactoryOnly-260915.bin) | V2 | `4621d61def9ec75903e447668d53e0f3d6d50317193dbfe4c25308502ba66033` |
| [ESP32-S3-Touch-AMOLED-1.8-FactoryOnly-260915.bin](ESP32-S3-Touch-AMOLED-1.8-FactoryOnly-260915.bin) | V1 | `c811100a0cc8ca4cf94eb1c5d1b9fc5e320954b70888f945a21098e4020f47d7` |

V2 的 2026-11-18 是本次规范整理的版本日期，原始镜像标记为 260915；未重新编译或修改 BIN 内容。

## 烧录

在仓库根目录将 `<PORT>` 替换为开发板串口，仅执行与硬件版本对应的一条命令。

### V1 · [源码](../examples/factory/original/README_ZH.md)

```bash
python -m esptool --chip esp32s3 --port <PORT> write-flash 0x0 firmware/ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20260915.bin
```

### V2 · [源码](../examples/factory/README_ZH.md)

```bash
python -m esptool --chip esp32s3 --port <PORT> write-flash 0x0 firmware/ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20261118.bin
```

## 原镜像验证记录

原 V1 镜像实测覆盖启动、打开应用和扬声器播放。原 V2 镜像启动至含 11 个应用的桌面，完成 Wi-Fi 缓冲区与电源监控初始化，挂载的 SPIFFS 已用 5,679,377 字节。这些记录只适用于留存镜像，未覆盖 SD 卡媒体、联网、SNTP 和语音操作。
