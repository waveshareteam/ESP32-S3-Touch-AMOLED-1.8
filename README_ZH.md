<div align="center">
  <h1>ESP32-S3-Touch-AMOLED-1.8</h1>
  <p><strong>ESP32-S3 1.8 英寸 368 × 448 QSPI AMOLED 触摸开发板</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/actions/workflows/build.yml"><img alt="构建" src="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-S3-Touch-AMOLED-1.8"></a>
    <a href="LICENSE"><img alt="许可证" src="https://img.shields.io/github/license/waveshareteam/ESP32-S3-Touch-AMOLED-1.8"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-s3-touch-amoled-1.8.htm">🛒 产品</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/releases/latest">📦 固件</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.net/ESP32-S3-Touch-AMOLED-1.8/">📖 文档</a>
  </p>
  <p><img src="docs/images/ESP32-S3-Touch-AMOLED-1.8-hero.webp" alt="ESP32-S3-Touch-AMOLED-1.8 开发板" width="500"></p>
</div>

---

## ✨ 概述

首次使用可先运行串口自检，再用触摸面板调节亮度。选择 Arduino 草图和出厂镜像时，请先确认屏幕版本。

| 项目 | 器件或接口 |
| --- | --- |
| 主控 | ESP32-S3 |
| 存储 | 16 MB Flash，8 MB 八线 PSRAM |
| AMOLED | 1.8 英寸，368 × 448，QSPI |
| V1 显示与触摸 | SH8601 和 FT3168 |
| V2 显示与触摸 | CO5300 和 CST820 |
| 电源、运动与时钟 | AXP2101、QMI8658、PCF85063A |
| 音频与存储卡 | ES8311、麦克风、扬声器功放、SDMMC 接口 microSD 卡 |
| 板级支持 | ESP Board Manager 与 `waveshare/waveshare_boards` 0.4.1，V1 和 V2 共用板名 `esp32_s3_touch_amoled_1_8` |

## 📦 快速开始

1. 从[发布页](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/releases)或[构建记录](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/actions/workflows/build.yml)下载对应的 `*-combined.zip`。
2. 解压并运行 `python -m pip install esptool`。
3. 通过 USB 连接开发板，在解压目录打开终端。
4. Windows 运行 `flash_combined.bat <PORT>`，Linux 运行 `./flash_combined.sh <PORT>`，将 `<PORT>` 替换为开发板串口。

恢复出厂演示时，在 [firmware](firmware/) 目录下载带 `FactoryOnly` 的镜像。**V1 选 20260915，V2 选 20261118**。

## 🧪 示例

### ESP-IDF

在示例目录中执行选板命令 `idf.py bmgr -b esp32_s3_touch_amoled_1_8`。显示工程通过触摸地址自动区分 V1（`0x38`）与 V2（`0x15`），两版均使用单线 SDMMC。

| 示例 | 主要功能 |
| --- | --- |
| [00_board_check](examples/esp-idf/00_board_check/README_ZH.md) | 通过串口查看芯片、Flash、PSRAM 和板级功能。 |
| [00_bsp_quickstart](examples/esp-idf/00_bsp_quickstart/README_ZH.md) | 在 LVGL 面板上调节亮度并检查存储卡。 |
| [01_project_template](examples/esp-idf/01_project_template/README_ZH.md) | 以含托管板级支持的精简工程为起点。 |
| [02_hello_world](examples/esp-idf/02_hello_world/README_ZH.md) | 读取芯片和内存信息并重启。 |
| [03_nvs_counter](examples/esp-idf/03_nvs_counter/README_ZH.md) | 将启动次数保存到 NVS。 |
| [04_freertos_tasks](examples/esp-idf/04_freertos_tasks/README_ZH.md) | 通过队列在两个 FreeRTOS 任务间传递带序号的消息。 |
| [05_gpio_io](examples/esp-idf/05_gpio_io/README_ZH.md) | 翻转输出电平并从输入端回读。 |
| [06_gpio_interrupt](examples/esp-idf/06_gpio_interrupt/README_ZH.md) | 通过队列处理 GPIO 双边沿中断并消抖。 |
| [08_i2c_tools](examples/esp-idf/08_i2c_tools/README_ZH.md) | 扫描板载 I²C 总线上的应答地址。 |
| [09_sdmmc](examples/esp-idf/09_sdmmc/README_ZH.md) | 通过 SDMMC 挂载 microSD 卡并测试 FAT 文件操作。 |
| [10_wifi_station](examples/esp-idf/10_wifi_station/README_ZH.md) | 以 Station 模式加入无线网络。 |
| [12_i2s_codec](examples/esp-idf/12_i2s_codec/README_ZH.md) | 通过 I²S 向 ES8311 发送正弦波。 |
| [13_display_colorbar](examples/esp-idf/13_display_colorbar/README_ZH.md) | 通过 QSPI 绘制八条 RGB565 色条。 |
| [14_lvgl_demo_v9](examples/esp-idf/14_lvgl_demo_v9/README_ZH.md) | 在触摸屏上运行 LVGL 9 控件演示。 |
| [90_axp2101_pmu](examples/esp-idf/90_axp2101_pmu/README_ZH.md) | 查看 AXP2101 电源轨和电池状态。 |
| [91_pcf85063_rtc](examples/esp-idf/91_pcf85063_rtc/README_ZH.md) | 每秒读取一次 PCF85063A 实时时钟。 |
| [92_qmi8658_imu](examples/esp-idf/92_qmi8658_imu/README_ZH.md) | 读取 QMI8658 的加速度、角速度和温度。 |

### Arduino

| 示例 | 主要功能 |
| --- | --- |
| [V1_01_HelloWorld](examples/arduino/examples/V1_01_HelloWorld/README_ZH.md) | 用 Arduino_GFX 绘制文字。 |
| [V1_02_Drawing_board](examples/arduino/examples/V1_02_Drawing_board/README_ZH.md) | 用电容触摸屏手绘。 |
| [V1_03_GFX_AsciiTable](examples/arduino/examples/V1_03_GFX_AsciiTable/README_ZH.md) | 显示字符字形表。 |
| [V1_04_GFX_FT3168_Image](examples/arduino/examples/V1_04_GFX_FT3168_Image/README_ZH.md) | 触摸后显示内置位图。 |
| [V1_05_GFX_PCF85063_simpleTime](examples/arduino/examples/V1_05_GFX_PCF85063_simpleTime/README_ZH.md) | 用 Arduino_GFX 显示 PCF85063 时间。 |
| [V1_06_GFX_ESPWiFiAnalyzer](examples/arduino/examples/V1_06_GFX_ESPWiFiAnalyzer/README_ZH.md) | 扫描附近的 Wi-Fi 接入点并绘制信号强度。 |
| [V1_07_GFX_Clock](examples/arduino/examples/V1_07_GFX_Clock/README_ZH.md) | 用 Arduino_GFX 绘制模拟时钟。 |
| [V1_08_LVGL_Animation](examples/arduino/examples/V1_08_LVGL_Animation/README_ZH.md) | 用滑块操作带动画的 LVGL 界面。 |
| [V1_09_LVGL_change_background](examples/arduino/examples/V1_09_LVGL_change_background/README_ZH.md) | 切换两种 LVGL 背景。 |
| [V1_10_LVGL_PCF85063_simpleTime](examples/arduino/examples/V1_10_LVGL_PCF85063_simpleTime/README_ZH.md) | 在 LVGL 标签中显示 PCF85063 日期和时间。 |
| [V1_11_LVGL_QMI8658_ui](examples/arduino/examples/V1_11_LVGL_QMI8658_ui/README_ZH.md) | 用 LVGL 绘制 QMI8658 加速度曲线。 |
| [V1_12_LVGL_AXP2101_ADC_Data](examples/arduino/examples/V1_12_LVGL_AXP2101_ADC_Data/README_ZH.md) | 读取 AXP2101 电源数据并切换 ADC 测量状态。 |
| [V1_13_LVGL_Widgets](examples/arduino/examples/V1_13_LVGL_Widgets/README_ZH.md) | 运行 LVGL 音乐播放器界面。 |
| [V1_14_LVGL_SD_Test](examples/arduino/examples/V1_14_LVGL_SD_Test/README_ZH.md) | 在 LVGL 中查看 microSD 卡。 |
| [V1_15_ES8311](examples/arduino/examples/V1_15_ES8311/README_ZH.md) | 播放 PCM 样本并将麦克风输入回送至 ES8311 输出。 |
| [V1_16_LVGL_Sqprj](examples/arduino/examples/V1_16_LVGL_Sqprj/README_ZH.md) | 在 SquareLine 界面中组合网络时间、姿态和亮度控制。 |
| [V2_01_HelloWorld](examples/arduino/examples/V2_01_HelloWorld/README_ZH.md) | 用 Arduino_GFX 绘制文字。 |
| [V2_02_Drawing_board](examples/arduino/examples/V2_02_Drawing_board/README_ZH.md) | 用电容触摸屏手绘。 |
| [V2_03_GFX_AsciiTable](examples/arduino/examples/V2_03_GFX_AsciiTable/README_ZH.md) | 显示字符字形表。 |
| [V2_04_GFX_FT3168_Image](examples/arduino/examples/V2_04_GFX_FT3168_Image/README_ZH.md) | 触摸后显示内置位图。 |
| [V2_05_GFX_PCF85063_simpleTime](examples/arduino/examples/V2_05_GFX_PCF85063_simpleTime/README_ZH.md) | 用 Arduino_GFX 显示 PCF85063 时间。 |
| [V2_09_LVGL_change_background](examples/arduino/examples/V2_09_LVGL_change_background/README_ZH.md) | 切换两种 LVGL 背景。 |
| [V2_11_LVGL_QMI8658_ui](examples/arduino/examples/V2_11_LVGL_QMI8658_ui/README_ZH.md) | 用 LVGL 绘制 QMI8658 加速度曲线。 |
| [V2_13_LVGL_Widgets](examples/arduino/examples/V2_13_LVGL_Widgets/README_ZH.md) | 运行 LVGL 音乐播放器界面。 |
| [V2_14_LVGL_SD_Test](examples/arduino/examples/V2_14_LVGL_SD_Test/README_ZH.md) | 在 LVGL 中查看 microSD 卡。 |
| [V2_15_ES8311](examples/arduino/examples/V2_15_ES8311/README_ZH.md) | 播放 PCM 样本并将麦克风输入回送至 ES8311 输出。 |

两个版本共用[随附库](examples/arduino/libraries/)。V2 草图中的 CST816 系列接口用于驱动 CST820。

## 🛠️ 开发环境

| 开发框架 | 版本 | 示例数 |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 17 |
| Arduino-ESP32 | `3.3.11` | 26 |

[V1](examples/factory/original/README_ZH.md) 和 [V2](examples/factory/README_ZH.md) 出厂工程均使用 ESP-IDF v6.1.1。

## 📚 资料

- [产品页](https://www.waveshare.com/esp32-s3-touch-amoled-1.8.htm)
- [Wiki](https://docs.waveshare.net/ESP32-S3-Touch-AMOLED-1.8/)
- [开发板细节图](docs/images/ESP32-S3-Touch-AMOLED-1.8-details-1.jpg)
- [ESP Board Manager 板包](https://components.espressif.com/components/waveshare/waveshare_boards/versions/0.4.1)

## 🤝 支持

联系[微雪技术支持](https://docs.waveshare.net/ESP32-S3-Touch-AMOLED-1.8/Technical-Support/)时，请注明开发板版本和示例名称。

## 📄 许可证

本仓库采用 [Apache License 2.0](LICENSE)，另请参阅[第三方声明](docs/THIRD_PARTY_ZH.md)。
