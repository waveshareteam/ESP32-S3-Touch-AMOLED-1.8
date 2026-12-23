# 90_axp2101_pmu

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Inspect the AXP2101 power rails and battery status.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8
- Optional battery for battery readings

## How to Run

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

The log lists enabled rails and their voltages.

## Troubleshooting

The project disables the PMU interrupt pin by default.
