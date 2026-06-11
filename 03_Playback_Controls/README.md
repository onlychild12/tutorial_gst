# 03 播放控制与状态管理

## 课程目标
- 掌握 GStreamer 管道状态机 (NULL -> READY -> PAUSED -> PLAYING)
- 实现播放/暂停/停止/进度控制
- 在 Qt 中同步 GStreamer 状态到 UI

## GStreamer 状态机
```
GST_STATE_NULL    : 初始状态，无资源分配
GST_STATE_READY   : 资源已分配，但未启动
GST_STATE_PAUSED  : 管道准备就绪，已暂停在第一帧
GST_STATE_PLAYING : 正常播放
```

状态转换规则：
- NULL -> READY: 分配资源
- READY -> PAUSED: 预加载数据 (preroll)
- PAUSED -> PLAYING: 开始播放
- PLAYING -> PAUSED: 暂停（视频暂停在当前帧）
- PAUSED -> READY: 释放流数据，保留资源
- READY -> NULL: 释放所有资源

## 核心 API
```cpp
gst_element_set_state(pipeline, GST_STATE_PLAYING);
gst_element_get_state(pipeline, &state, &pending, GST_CLOCK_TIME_NONE);
gst_element_query_position(pipeline, GST_FORMAT_TIME, &position);
gst_element_query_duration(pipeline, GST_FORMAT_TIME, &duration);
gst_element_seek_simple(pipeline, GST_FORMAT_TIME, GST_SEEK_FLAG_FLUSH, position);
```

## Demo 代码说明
- `gstplayer.h/cpp` : 封装 GstPlayer 类，提供 Qt 风格的 API
- 支持：播放/暂停/停止/进度条拖动/音量控制
- 使用 QTimer 定时更新进度
