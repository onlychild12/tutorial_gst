# GStreamer + Qt5.15.2 完整学习课程

> 目标：从零开始掌握 GStreamer 与 Qt5 的深度集成，并精通弱网环境下的音视频处理。

## 课程目录

### 基础篇
1. [01 GStreamer + Qt5 环境搭建](01_GStreamer_Qt5_Environment/README.md)
2. [02 基础播放器 VideoWidget](02_Basic_Player_Widget/README.md)
3. [03 播放控制与状态管理](03_Playback_Controls/README.md)
4. [04 动态管道与实时切换](04_Dynamic_Pipeline/README.md)
5. [05 GstBus 与 Qt 信号槽集成](05_GstBus_Qt_Signals/README.md)

### 网络与弱网篇
6. [06 RTSP 网络播放基础](06_RTSP_Networking/README.md)
7. [07 抖动缓冲与重传机制](07_Jitter_Buffer_Retransmit/README.md)
8. [08 弱网自适应码率](08_Weak_Network_Adaptive/README.md)
9. [09 FEC 前向纠错](09_FEC_Error_Correction/README.md)

### 综合项目
10. [10 完整的 Qt 弱网播放器](10_Complete_Qt_Player/README.md)

## 环境要求
- Qt 5.15.2 (MinGW 或 MSVC)
- GStreamer 1.x (开发版，包含 gstreamer-1.0, glib-2.0)
- CMake >= 3.16 或 qmake
- Windows/Linux/macOS

## 编译运行示例 (qmake)
```bash
cd 02_Basic_Player_Widget
qmake VideoWidget.pro
make
./VideoWidget
```

## 编译运行示例 (CMake)
```bash
cd 02_Basic_Player_Widget
mkdir build && cd build
cmake ..
cmake --build .
```
