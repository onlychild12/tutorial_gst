# 04 动态管道与实时切换

## 课程目标
- 在运行时动态添加/移除 GStreamer 元素
- 实现视频源实时切换（本地文件 ↔ RTSP流）
- 理解 GstPad 的动态链接与阻塞

## 核心原理

### 动态管道修改步骤
1. **阻塞数据流**: `gst_pad_set_active(pad, FALSE)` 或发送 FLUSH_START/FLUSH_STOP
2. **设置管道为 PAUSED**: `gst_element_set_state(pipeline, GST_STATE_PAUSED)`
3. **修改管道**: 添加/移除/替换元素
4. **重新链接**: `gst_element_link/unlink`
5. **恢复播放**: `gst_element_set_state(pipeline, GST_STATE_PLAYING)`

### 推荐方法
使用 `playbin` 的 `uri` 属性切换是最简单的方式，但有时需要手动构建管道：
```cpp
gst_element_set_state(pipeline, GST_STATE_PAUSED);
// 修改管道...
gst_element_set_state(pipeline, GST_STATE_PLAYING);
```

## Demo 代码说明
- `dynamicpipeline.h/cpp` : 动态管道管理器
- 支持：切换视频源、添加/移除滤镜、改变编码参数
