# Factory firmware

[English](README.md) | [简体中文](README_ZH.md)

Match the hardware revision: V1 uses SH8601 / FT3168; V2 uses CO5300 / CST820. Do not flash an image for the other revision.

| File | Version date | Hardware | Purpose | Flash offset |
| --- | --- | --- | --- | --- |
| [ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20261118.bin](ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20261118.bin) | 2026-11-18 | V2 | ESP-Brookesia factory recovery | `0x0` |
| [ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20260915.bin](ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20260915.bin) | 2026-09-15 | V1 | ESP-Brookesia factory recovery | `0x0` |

The original images are retained. Each canonical copy has the same SHA-256 as its corresponding original. The firmware center registers only the base model ESP32-S3-Touch-AMOLED-1.8 through [manifest.json](manifest.json), with two firmware versions identified by date. The default, latest firmware dated 20261118 is for V2 only; V1 hardware must use the 20260915 firmware.

| Original file | Hardware | SHA-256 |
| --- | --- | --- |
| [ESP32-S3-Touch-AMOLED-1.8-V2-FactoryOnly-260915.bin](ESP32-S3-Touch-AMOLED-1.8-V2-FactoryOnly-260915.bin) | V2 | `4621d61def9ec75903e447668d53e0f3d6d50317193dbfe4c25308502ba66033` |
| [ESP32-S3-Touch-AMOLED-1.8-FactoryOnly-260915.bin](ESP32-S3-Touch-AMOLED-1.8-FactoryOnly-260915.bin) | V1 | `c811100a0cc8ca4cf94eb1c5d1b9fc5e320954b70888f945a21098e4020f47d7` |

The V2 version date 2026-11-18 records this naming update. Its original image is labeled 260915; the BIN was not rebuilt or modified.

## Flashing

Run only the command for your revision from the repository root. Replace `<PORT>` with your board’s port.

### V1 · [Source](../examples/factory/original/README.md)

```bash
python -m esptool --chip esp32s3 --port <PORT> write-flash 0x0 firmware/ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20260915.bin
```

### V2 · [Source](../examples/factory/README.md)

```bash
python -m esptool --chip esp32s3 --port <PORT> write-flash 0x0 firmware/ESP32-S3-Touch-AMOLED-1.8_FactoryOnly_20261118.bin
```

## Original image checks

The recorded V1 checks covered startup, opening apps and speaker playback. V2 reached the 11-app launcher, initialized Wi-Fi buffers and the power monitor, and mounted SPIFFS with 5,679,377 bytes in use. These checks apply to the archived images only. SD media, network association, SNTP and voice operation were outside that coverage.
