# ES8311

[English](README.md) | [简体中文](README_ZH.md)

The audio service shares one full-duplex ES8311 between MusicPlayer, VideoPlayer, Recorder, SpecAnalyzer and Xiaozhi. Acquire the session before streaming and release it after closing the codec. Both revisions use ES8311 and I²S settings from Board Manager. The factory session starts at 16 kHz mono and switches rates as needed.
