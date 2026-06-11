# 08 弱网自适应码率 (Adaptive Bitrate)

## 课程目标
- 理解自适应码率 (ABR) 原理
- 在 GStreamer 中实现基于网络条件的码率切换
- 结合 Qt 实现网络质量监控 UI

## 自适应码率原理

### 核心思想
根据网络带宽动态选择不同码率的视频源：
```
网络好 -> 高码率 -> 清晰
网络差 -> 低码率 -> 流畅
```

### 实现方式
1. **DASH/HLS 流**: GStreamer 的 `dashdemux` / `hlsdemux` 内置 ABR
2. **手动切换**: 监控网络质量，手动切换不同码率的 RTSP/RTMP 源
3. **编码端动态调整**: 调整编码参数（如 `x264enc` 的 `bitrate`）

### 网络质量评估指标
| 指标 | 说明 | 阈值参考 |
|------|------|---------|
| 带宽 (Bandwidth) | 可用网络带宽 | < 1Mbps 视为弱网 |
| 丢包率 (Loss Rate) | 丢包百分比 | > 5% 需要降级 |
| 抖动 (Jitter) | 包到达时间方差 | > 50ms 视为不稳定 |
| 延迟 (Latency) | RTT 往返时间 | > 200ms 视为高延迟 |
| 缓冲状态 (Buffer) | 缓冲区占用率 | < 50% 需要暂停 |

## GStreamer ABR 实现

### 方案一：DASH 自适应（推荐）
```
uridecodebin uri="http://.../manifest.mpd" -> ...
```
`dashdemux` 会根据 `bandwidth` 自动选择 Representation。

### 方案二：手动 RTSP 源切换
```cpp
// 监控网络质量
void NetworkMonitor::checkQuality() {
    if (bandwidth < 1.0 && currentBitrate > 500000) {
        switchToLowerBitrate();
    } else if (bandwidth > 5.0 && currentBitrate < 2000000) {
        switchToHigherBitrate();
    }
}
```

## Demo 代码说明
- `adaptiveratemanager.h/cpp` : 自适应码率管理器
- 监控网络统计，动态切换视频源
- 支持：平滑过渡、防止频繁切换（hysteresis）
