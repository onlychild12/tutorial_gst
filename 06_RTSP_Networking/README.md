# 06 RTSP 网络播放基础

## 课程目标
- 使用 GStreamer 播放 RTSP 网络视频流
- 理解 RTSP 协议的 GStreamer 实现 (rtspsrc)
- 掌握 UDP 和 TCP 传输模式的切换

## rtspsrc 核心属性
| 属性 | 默认值 | 说明 |
|------|--------|------|
| location | "" | RTSP URL (rtsp://...) |
| protocols | GST_RTSP_LOWER_TRANS_UDP | 传输协议：UDP/TCP/UDP-MCAST/HTTP |
| latency | 200 | 抖动缓冲延迟 (ms) |
| ntp-time-source | ntp | NTP 时间源 |
| drop-on-latency | FALSE | 延迟时是否丢弃帧 |

## UDP vs TCP 传输
```
UDP (默认):
  - 优点: 低延迟，无连接开销
  - 缺点: 可能丢包，无拥塞控制

TCP:
  - 优点: 可靠传输，适合防火墙环境
  - 缺点: 稍高延迟

设置 TCP: g_object_set(rtspsrc, "protocols", GST_RTSP_LOWER_TRANS_TCP, NULL);
```

## 管道示例
```
rtspsrc location=rtsp://... ! rtph264depay ! avdec_h264 ! videoconvert ! d3dvideosink
```

## Demo 代码说明
- `rtsplayer.h/cpp` : RTSP 播放器封装
- 支持: UDP/TCP 切换、自动重连、URL 记忆
