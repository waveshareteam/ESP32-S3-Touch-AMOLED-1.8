# Brookesia 固件组件

[English](README.md)

两版出厂工程使用 `waveshare/waveshare_boards` 0.4.1。屏幕和触摸共享一次复位，随后按触摸地址选择驱动。V2 采用 16 像素水平偏移，保留电池状态读取，跳过 V1 电源轨和充电初始化。

## 应用

| 目录 | 功能 |
| --- | --- |
| [`brookesia_app_calculator/`](brookesia_app_calculator/) | 按运行时可视区域布局的计算器 |
| [`draw/`](draw/) | 全可视区域画板 |
| [`Gravitysphere/`](Gravitysphere/) | QMI8658 重力球应用 |
| [`Clock/`](Clock/) | RTC 时钟 |
| [`SpecAnalyzer/`](SpecAnalyzer/) | ES8311 单麦克风频谱分析仪 |
| [`MusicPlayer/`](MusicPlayer/) | SPIFFS MP3/WAV 播放器（SD 卡作为回退） |
| [`Gallery/`](Gallery/) | 按运行时解码边界处理的 SD 卡 JPEG 图库 |
| [`VideoPlayer/`](VideoPlayer/) | SD 卡 MJPEG/PCM AVI 播放器 |
| [`Recorder/`](Recorder/) | ES8311 单麦克风 WAV 录音机 |
| [`Settings/`](Settings/) | Wi-Fi、显示、音频、存储、电源和板级状态 |
| [`XiaozhiApp/`](XiaozhiApp/) | 原生 Wi-Fi 语音与文本应用 |
| [`brookesia_app_squareline_demo/`](brookesia_app_squareline_demo/) | 由 Brookesia 调整可视区域的 SquareLine UI 示例 |

本板没有已确认对应硬件，因此有意不包含 Camera、按键、GNSS、hosted Wi-Fi 和仅适用于
P4 的媒体路径。

## 公共服务与在线组件

| 目录或依赖 | 职责 |
| --- | --- |
| [`factory_audio/`](factory_audio/) | 面向媒体和语音应用的本地 ES8311 单编解码器音频/会话适配 |
| [`storage_service/`](storage_service/) | 媒体应用共享的 SD 卡挂载访问 |
| [`system_status/`](system_status/) | Wi-Fi，以及只读 AXP2101 与 TCA9554 presence 状态 |
| [`rtc_service/`](rtc_service/) | PCF85063A 读取与系统时钟同步 |
| [`chat_history/`](chat_history/) | 可选的 Xiaozhi 文本历史记录 |
| `waveshare/qmi8658` ^2.0.0 | Gravitysphere 使用的 IMU 驱动；板端使用本地 0x6A/0x6B 探测 |
| `waveshare/pcf85063a` ^2.0.0 | `rtc_service` 使用的 RTC 访问 |
| `espressif/esp_new_jpeg` 1.* | Gallery 使用的 JPEG 解码 |

## 媒体与启动

每次构建都会将音乐、语音提示和托管字体暂存并打包，设备从 `/spiffs/music` 和 `/spiffs/xiaozhi` 读取。请保持 LVGL 任务栈为 20 KiB，显示缓冲区为 10 行，SPIFFS 同时打开文件上限为 5。

microSD 卡的 `/music` 放 MP3 或 WAV，`/photos` 放基线 JPEG，`/video` 放低帧率 MJPEG/PCM AVI。录音与小智历史分别使用 `/Waveshare/Recordings` 和 `/Waveshare/AIChats`。RTC 时间无效时以编译时间初始化，联网后通过 SNTP 校时。
