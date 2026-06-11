# 01 GStreamer + Qt5 环境搭建

## 课程目标
- 在 Windows/Linux 上配置 GStreamer + Qt5.15.2 开发环境
- 理解 GStreamer 与 Qt 的集成原理
- 编写第一个"Hello GStreamer" Qt 程序

## 环境准备 (Windows)

### 1. 安装 GStreamer 开发包
1. 下载 GStreamer 1.x 开发安装包 (msvc 或 mingw 版本)
2. 设置环境变量:
```
GST_PLUGIN_PATH = C:\gstreamer\1.0\x86_64\lib\gstreamer-1.0
GST_PLUGIN_SYSTEM_PATH = C:\gstreamer\1.0\x86_64\lib\gstreamer-1.0
```

### 2. Qt5 项目配置 (.pro)
```qmake
QT += core gui widgets

CONFIG += c++11

# GStreamer 配置 (Windows MSVC)
GST_ROOT = C:/gstreamer/1.0/x86_64
INCLUDEPATH += $$GST_ROOT/include/gstreamer-1.0
INCLUDEPATH += $$GST_ROOT/include/glib-2.0
INCLUDEPATH += $$GST_ROOT/lib/glib-2.0/include

LIBS += -L$$GST_ROOT/lib
LIBS += -lgstreamer-1.0 -lglib-2.0 -lgobject-2.0
```

### 3. GStreamer + Qt 集成的关键注意点
- **线程安全**: GStreamer 使用 GLib 的主循环，Qt 使用自己的事件循环。需要通过 `gst_bus_add_watch()` 将 GstBus 集成到 Qt 的 GLib 主循环中。
- **视频渲染**: 使用 `QWidget` + `winId()` + `gst_video_overlay_set_window_handle()` 在 Qt 窗口中渲染视频。
- **内存管理**: GStreamer 使用 GLib 的内存管理，Qt 使用 QObject。注意交叉引用和生命周期。

## Demo 代码说明
- `hellogst/main.cpp` : 最简 GStreamer + Qt 初始化
- `hellogst/CMakeLists.txt` : CMake 构建示例
