<div align="center">
  <h1>ESP32-S3-Touch-AMOLED-1.8</h1>
  <p><strong>ESP32-S3 1.8-inch 368 × 448 QSPI AMOLED touch development board</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-S3-Touch-AMOLED-1.8"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-S3-Touch-AMOLED-1.8"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-s3-touch-amoled-1.8.htm">🛒 Product</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/releases/latest">📦 Firmware</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.8/">📖 Documentation</a>
  </p>
  <p><img src="docs/images/ESP32-S3-Touch-AMOLED-1.8-hero.webp" alt="ESP32-S3-Touch-AMOLED-1.8 development board" width="500"></p>
</div>

---

## ✨ Overview

Start with the serial board check or the interactive brightness dashboard. Choose the Arduino sketch and factory image for your display revision.

| Feature | Device or interface |
| --- | --- |
| MCU | ESP32-S3 |
| Memory | 16 MB Flash, 8 MB octal PSRAM |
| AMOLED | 1.8 inches, 368 × 448, QSPI |
| V1 display and touch | SH8601 and FT3168 |
| V2 display and touch | CO5300 and CST820 |
| Power, motion and time | AXP2101, QMI8658 and PCF85063A |
| Audio and storage | ES8311, microphone, speaker amplifier and SDMMC microSD |
| Board support | ESP Board Manager with `waveshare/waveshare_boards` 0.4.1, using `esp32_s3_touch_amoled_1_8` for V1 and V2 |

## 📦 Quick Start

1. Choose a matching `*-combined.zip` from [Releases](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/releases) or the artifacts of a successful [build](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/actions/workflows/build.yml).
2. Extract the package and install esptool with `python -m pip install esptool`.
3. Connect the board over USB and open a terminal in the extracted directory.
4. Run `flash_combined.bat <PORT>` on Windows or `./flash_combined.sh <PORT>` on Linux, substituting the board’s serial port.

To restore the factory demo, download the matching `FactoryOnly` image from [firmware](firmware/). Use **20260915 for V1** and **20261118 for V2**.

## 🧪 Examples

### ESP-IDF

Run `idf.py bmgr -b esp32_s3_touch_amoled_1_8` in the example directory. Display projects detect V1 (`0x38`) or V2 (`0x15`) from the touch address. Both revisions use one-bit SDMMC.

| Example | Main feature |
| --- | --- |
| [00_board_check](examples/esp-idf/00_board_check/) | Report CPU, flash, PSRAM and board capabilities over serial. |
| [00_bsp_quickstart](examples/esp-idf/00_bsp_quickstart/) | Adjust brightness and check storage from an LVGL dashboard. |
| [01_project_template](examples/esp-idf/01_project_template/) | Start a small project with managed board support. |
| [02_hello_world](examples/esp-idf/02_hello_world/) | Read chip and memory information, then restart. |
| [03_nvs_counter](examples/esp-idf/03_nvs_counter/) | Store a boot counter in NVS. |
| [04_freertos_tasks](examples/esp-idf/04_freertos_tasks/) | Send numbered messages between two FreeRTOS tasks through a queue. |
| [05_gpio_io](examples/esp-idf/05_gpio_io/) | Toggle an output and read it back through an input. |
| [06_gpio_interrupt](examples/esp-idf/06_gpio_interrupt/) | Queue both edges of a GPIO interrupt and debounce them. |
| [08_i2c_tools](examples/esp-idf/08_i2c_tools/) | Scan the onboard I²C bus for responding addresses. |
| [09_sdmmc](examples/esp-idf/09_sdmmc/) | Mount a microSD card over SDMMC and test FAT file operations. |
| [10_wifi_station](examples/esp-idf/10_wifi_station/) | Join a wireless network in station mode. |
| [12_i2s_codec](examples/esp-idf/12_i2s_codec/) | Send a sine wave to the ES8311 over I²S. |
| [13_display_colorbar](examples/esp-idf/13_display_colorbar/) | Render eight RGB565 bars over QSPI. |
| [14_lvgl_demo_v9](examples/esp-idf/14_lvgl_demo_v9/) | Run the LVGL 9 widgets demo on the touch display. |
| [90_axp2101_pmu](examples/esp-idf/90_axp2101_pmu/) | Inspect the AXP2101 power rails and battery status. |
| [91_pcf85063_rtc](examples/esp-idf/91_pcf85063_rtc/) | Read the PCF85063A real-time clock once per second. |
| [92_qmi8658_imu](examples/esp-idf/92_qmi8658_imu/) | Read acceleration, angular velocity and temperature from the QMI8658. |

### Arduino

| Example | Main feature |
| --- | --- |
| [V1_01_HelloWorld](examples/arduino/examples/V1_01_HelloWorld/) | Draw text with Arduino_GFX. |
| [V1_02_Drawing_board](examples/arduino/examples/V1_02_Drawing_board/) | Draw freehand using capacitive touch. |
| [V1_03_GFX_AsciiTable](examples/arduino/examples/V1_03_GFX_AsciiTable/) | Display a table of character glyphs. |
| [V1_04_GFX_FT3168_Image](examples/arduino/examples/V1_04_GFX_FT3168_Image/) | Show a built-in bitmap on touch. |
| [V1_05_GFX_PCF85063_simpleTime](examples/arduino/examples/V1_05_GFX_PCF85063_simpleTime/) | Show the PCF85063 clock with Arduino_GFX. |
| [V1_06_GFX_ESPWiFiAnalyzer](examples/arduino/examples/V1_06_GFX_ESPWiFiAnalyzer/) | Scan nearby Wi-Fi access points and plot signal strength. |
| [V1_07_GFX_Clock](examples/arduino/examples/V1_07_GFX_Clock/) | Draw an analog clock with Arduino_GFX. |
| [V1_08_LVGL_Animation](examples/arduino/examples/V1_08_LVGL_Animation/) | Control an animated LVGL interface with a slider. |
| [V1_09_LVGL_change_background](examples/arduino/examples/V1_09_LVGL_change_background/) | Switch between two LVGL backgrounds. |
| [V1_10_LVGL_PCF85063_simpleTime](examples/arduino/examples/V1_10_LVGL_PCF85063_simpleTime/) | Show the PCF85063 time and date in an LVGL label. |
| [V1_11_LVGL_QMI8658_ui](examples/arduino/examples/V1_11_LVGL_QMI8658_ui/) | Plot QMI8658 acceleration in LVGL. |
| [V1_12_LVGL_AXP2101_ADC_Data](examples/arduino/examples/V1_12_LVGL_AXP2101_ADC_Data/) | Read AXP2101 power telemetry and switch ADC measurements. |
| [V1_13_LVGL_Widgets](examples/arduino/examples/V1_13_LVGL_Widgets/) | Run the LVGL music player interface. |
| [V1_14_LVGL_SD_Test](examples/arduino/examples/V1_14_LVGL_SD_Test/) | Inspect a microSD card from LVGL. |
| [V1_15_ES8311](examples/arduino/examples/V1_15_ES8311/) | Play a PCM sample and route microphone input to the ES8311 output. |
| [V1_16_LVGL_Sqprj](examples/arduino/examples/V1_16_LVGL_Sqprj/) | Combine a SquareLine UI with Wi-Fi time, motion and brightness controls. |
| [V2_01_HelloWorld](examples/arduino/examples/V2_01_HelloWorld/) | Draw text with Arduino_GFX. |
| [V2_02_Drawing_board](examples/arduino/examples/V2_02_Drawing_board/) | Draw freehand using capacitive touch. |
| [V2_03_GFX_AsciiTable](examples/arduino/examples/V2_03_GFX_AsciiTable/) | Display a table of character glyphs. |
| [V2_04_GFX_FT3168_Image](examples/arduino/examples/V2_04_GFX_FT3168_Image/) | Show a built-in bitmap on touch. |
| [V2_05_GFX_PCF85063_simpleTime](examples/arduino/examples/V2_05_GFX_PCF85063_simpleTime/) | Show the PCF85063 clock with Arduino_GFX. |
| [V2_09_LVGL_change_background](examples/arduino/examples/V2_09_LVGL_change_background/) | Switch between two LVGL backgrounds. |
| [V2_11_LVGL_QMI8658_ui](examples/arduino/examples/V2_11_LVGL_QMI8658_ui/) | Plot QMI8658 acceleration in LVGL. |
| [V2_13_LVGL_Widgets](examples/arduino/examples/V2_13_LVGL_Widgets/) | Run the LVGL music player interface. |
| [V2_14_LVGL_SD_Test](examples/arduino/examples/V2_14_LVGL_SD_Test/) | Inspect a microSD card from LVGL. |
| [V2_15_ES8311](examples/arduino/examples/V2_15_ES8311/) | Play a PCM sample and route microphone input to the ES8311 output. |

The [bundled libraries](examples/arduino/libraries/) serve both revisions. CST816-family API names in V2 sketches refer to the CST820-compatible driver.

## 🛠️ Development Environment

| Framework | Version | Examples |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 17 |
| Arduino-ESP32 | `3.3.11` | 26 |

Both [V1](examples/factory/original/) and [V2](examples/factory/) factory projects use ESP-IDF v6.1.1.

## 📚 Resources

- [Product page](https://www.waveshare.com/esp32-s3-touch-amoled-1.8.htm)
- [Wiki](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.8/)
- [Board details](docs/images/ESP32-S3-Touch-AMOLED-1.8-details-1.jpg)
- [Board definitions](https://components.espressif.com/components/waveshare/waveshare_boards/versions/0.4.1)

## 🤝 Support

- [Report an issue](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/issues/new/choose) with the board revision and example name.
- [Contact Waveshare support](https://service.waveshare.com/) for hardware or order questions.

## 📄 License

[Apache License 2.0](LICENSE) applies subject to the [third-party notices](docs/THIRD_PARTY.md).
