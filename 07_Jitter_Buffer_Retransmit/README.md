# 07 抖动缓冲与重传机制

## 课程目标
- 理解网络抖动对音视频播放的影响
- 掌握 GStreamer 中 jitterbuffer、rtpjitterbuffer 的使用
- 实现 RTP 重传机制 (RTX) 处理弱网丢包

## 抖动缓冲原理

### 什么是抖动 (Jitter)
网络中数据包到达时间的不确定性。即使发送间隔均匀，接收端也可能看到不规则的包到达时间。

### jitterbuffer 工作原理
```
接收端缓冲区:
  最小延迟(lmin) ---- 目标延迟(ltarget) ---- 最大延迟(lmax)
                      ↑
                  播放点

当包到达时间 < ltarget: 放入缓冲队列等待
当包到达时间 > ltarget + tolerance: 直接丢弃或加速播放
```

### GStreamer 中的关键元素
| 元素 | 用途 | 关键属性 |
|------|------|---------|
| `rtpjitterbuffer` | RTP 包抖动缓冲 | latency, drop-on-latency, mode |
| `jitterbuffer` | 通用抖动缓冲 | latency, tolerance |
| `rtprtxreceive` | RTP 重传接收 | rtx-time, max-size-time |
| `rtprtxsend` | RTP 重传发送 | max-size-time, max-size-packets |

## RTP 重传 (RTX) 配置
```
rtspsrc -> rtpjitterbuffer -> rtph264depay -> ...
            ↓
        rtpbin (内置 jitterbuffer + RTX)
```

关键参数：
- `latency`: 缓冲延迟，越大越能抵抗抖动，但延迟越高
- `drop-on-latency`: 超过延迟时是否丢帧
- `do-retransmission`: 是否启用重传
- `rtx-time`: 重传等待时间

## 弱网优化策略
1. **增大 latency**: 默认 200ms -> 500ms 或更高
2. **启用 RTX 重传**: 在 rtpbin 上设置 `do-retransmission=TRUE`
3. **TCP 兜底**: 当 UDP 丢包严重时切换到 TCP 模式
4. **动态调整**: 根据网络质量实时调整缓冲参数

## Demo 代码说明
- `jitterbufferdemo.h/cpp` : 抖动缓冲和重传配置示例
- 支持: 配置 RTSP 参数、启用 RTX、监控丢包率
