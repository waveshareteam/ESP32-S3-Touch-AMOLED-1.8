# 09_sdmmc

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mount a microSD card over SDMMC and test FAT file operations.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8
- Writable FAT microSD card

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

The log shows file contents after a rename, then reports unmounting.

## Troubleshooting

Use a test card. The example can replace `hello.txt`, `foo.txt` and `nihao.txt` in the root directory.
