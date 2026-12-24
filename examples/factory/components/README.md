# Brookesia firmware components

[简体中文](README_ZH.md)

Both factory projects use `waveshare/waveshare_boards` 0.4.1. The display and touch controller share a reset before address detection. V2 uses a 16-pixel horizontal offset and retains battery monitoring while skipping V1 rail and charger initialization.

## Applications

| Directory | Function |
| --- | --- |
| [`brookesia_app_calculator/`](brookesia_app_calculator/) | Calculator with a runtime visual-area layout |
| [`draw/`](draw/) | Full visual-area drawing panel |
| [`Gravitysphere/`](Gravitysphere/) | QMI8658 gravity-ball application |
| [`Clock/`](Clock/) | PCF85063A/SNTP-backed clock |
| [`SpecAnalyzer/`](SpecAnalyzer/) | ES8311 single-microphone spectrum analyzer (no title banner) |
| [`MusicPlayer/`](MusicPlayer/) | SPIFFS MP3/WAV player with an SD-card fallback |
| [`Gallery/`](Gallery/) | SD-card JPEG gallery with runtime decode bounds |
| [`VideoPlayer/`](VideoPlayer/) | SD-card MJPEG/PCM AVI player |
| [`Recorder/`](Recorder/) | ES8311 single-microphone WAV recorder |
| [`Settings/`](Settings/) | Wi-Fi, display, audio, storage, power, and board status |
| [`XiaozhiApp/`](XiaozhiApp/) | Native Wi-Fi voice and text application |
| [`brookesia_app_squareline_demo/`](brookesia_app_squareline_demo/) | Brookesia-resized SquareLine UI demonstration |

Camera, button, GNSS, hosted-Wi-Fi, and P4-only media paths are intentionally
not present: they have no confirmed matching hardware on this board.

## Shared services and online components

| Directory or dependency | Responsibility |
| --- | --- |
| [`factory_audio/`](factory_audio/) | Local ES8311 single-codec audio/session adapter for the media and voice applications |
| [`storage_service/`](storage_service/) | Shared SD-card mount access for media applications |
| [`system_status/`](system_status/) | Wi-Fi plus read-only AXP2101 and TCA9554-presence status |
| [`rtc_service/`](rtc_service/) | PCF85063A readout and system-clock synchronization |
| [`chat_history/`](chat_history/) | Optional Xiaozhi text history |
| `waveshare/qmi8658` ^2.0.0 | IMU driver used by Gravitysphere, with board-local 0x6A/0x6B probing |
| `waveshare/pcf85063a` ^2.0.0 | RTC access used by `rtc_service` |
| `espressif/esp_new_jpeg` 1.* | JPEG decoding used by Gallery |

## Media and startup

SPIFFS supplies `/spiffs/music` and `/spiffs/xiaozhi`. The build stages those files and the managed font on every build. Keep the LVGL task stack at 20 KiB, the display buffer at 10 lines and the SPIFFS open-file limit at five.

On microSD use `/music` for MP3 or WAV, `/photos` for baseline JPEG and `/video` for low-frame-rate MJPEG/PCM AVI. Recorder and Xiaozhi use `/Waveshare/Recordings` and `/Waveshare/AIChats`. The clock uses the build time when the RTC is invalid and synchronizes via SNTP after joining Wi-Fi.
