# 05 GstBus 与 Qt 信号槽集成

## 课程目标
- 将 GStreamer 的 GstBus 消息机制与 Qt 的信号槽无缝集成
- 在 Qt 主线程中处理 GStreamer 异步消息
- 实现错误处理、EOS 通知、标签信息解析

## GstBus 消息类型
| 消息类型 | 说明 | 使用场景 |
|---------|------|---------|
| GST_MESSAGE_EOS | 流结束 | 播放列表下一首 |
| GST_MESSAGE_ERROR | 发生错误 | 显示错误信息、恢复 |
| GST_MESSAGE_WARNING | 警告 | 日志记录 |
| GST_MESSAGE_TAG | 元数据标签 | 显示歌曲信息 |
| GST_MESSAGE_STATE_CHANGED | 状态变化 | 更新 UI 按钮状态 |
| GST_MESSAGE_BUFFERING | 缓冲中 | 显示缓冲进度 |
| GST_MESSAGE_CLOCK_LOST | 丢失时钟 | 重新获取时钟 |
| GST_MESSAGE_LATENCY | 延迟变化 | 重新配置管道 |

## 集成方案

### 方案一：gst_bus_add_watch (推荐)
```cpp
GstBus *bus = gst_element_get_bus(pipeline);
gst_bus_add_watch(bus, onBusMessage, this);
```
在回调中通过 `QMetaObject::invokeMethod` 将消息转发到 Qt 主线程。

### 方案二：自定义事件过滤器
```cpp
// 在 Qt 事件循环中轮询 GstBus
eventFilter() {
    while (gst_bus_have_pending(bus)) {
        GstMessage *msg = gst_bus_pop(bus);
        // 处理消息...
        gst_message_unref(msg);
    }
}
```

## Demo 代码说明
- `gstbusbridge.h/cpp` : GstBus 与 Qt 信号槽的桥接类
- 封装了所有常见 GstBus 消息到 Qt 信号的转发
