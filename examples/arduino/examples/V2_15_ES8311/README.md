# V2_15_ES8311

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Play a PCM sample and route microphone input to the ES8311 output.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.8 V2 (CO5300 / CST820)
- Speaker connected to the board

## How to Run

Install Arduino-ESP32 as listed in the [repository README](../../../../README.md) and set the sketchbook location to `examples/arduino/`. Select **ESP32S3 Dev Module**, **Flash Size → 16MB (128Mb)** and **Partition Scheme → 16M Flash (3MB APP/9.9MB FATFS)**, then open and upload [the sketch](V2_15_ES8311.ino).

## Expected Result

After the music clip, the speaker echoes microphone input.

## Troubleshooting

Keep the speaker away from the microphone to limit feedback.
