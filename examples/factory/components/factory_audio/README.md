# ES8311

[English](README.md) | [简体中文](README_ZH.md)

The audio service shares one full-duplex ES8311 between MusicPlayer, VideoPlayer, Recorder, SpecAnalyzer and Xiaozhi. Acquire the session before streaming and release it after closing the codec. V1 takes its wiring from Board Manager and V2 from its managed BSP.
