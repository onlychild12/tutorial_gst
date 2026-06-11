# 02 基础播放器 VideoWidget

## 课程目标
- 在 Qt QWidget 中渲染 GStreamer 视频
- 理解 `GstVideoOverlay` 接口
- 实现一个可嵌入 Qt 窗口的视频播放组件

## 核心原理

### GstVideoOverlay
GStreamer 提供了 `GstVideoOverlay` 接口用于在窗口系统中显示视频。关键函数：
```cpp
gst_video_overlay_set_window_handle(GST_VIDEO_OVERLAYS(overlay), windowId);
```

在 Qt 中：
- **Windows**: 传入 `reinterpret_cast<guintptr>(winId())`
- **X11**: 传入 `winId()`
- **macOS**: 需要特殊处理，使用 `qtvideosink` 或 `glimagesink`

### 推荐方案
| 平台 | 推荐 sink | 说明 |
|------|-----------|------|
| Windows | `d3dvideosink` 或 `glimagesink` | 性能好，支持硬件加速 |
| Linux | `xvimagesink` 或 `glimagesink` | X11/Xv 支持 |
| macOS | `glimagesink` 或 `qtvideosink` | OpenGL 渲染 |

## Demo 代码说明
- `videowidget.h/cpp` : 自定义 VideoWidget，继承 QWidget
- 支持：播放本地文件、设置窗口句柄、清理资源
- 关键：在窗口显示后（showEvent）再设置 window_handle

## 编译
```bash
qmake VideoWidget.pro
nmake  # or mingw32-make
```
