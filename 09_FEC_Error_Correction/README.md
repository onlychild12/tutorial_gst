# 09 FEC 前向纠错 (Forward Error Correction)

## 课程目标
- 理解 FEC 前向纠错原理
- 在 GStreamer 中配置 RTP FEC
- 结合 Qt 实现 FEC 统计监控 UI

## FEC 原理

### 基本概念
FEC 在发送端添加冗余数据，接收端利用冗余数据恢复丢失的包，无需重传。

### FEC 方案
| 方案 | 说明 | GStreamer 支持 |
|------|------|---------------|
| RTP FEC (RFC 5109) | RTP 包冗余 | `rtpulpfecenc` / `rtpulpfecdec` |
| Reed-Solomon | 通用 FEC | `rsenc` / `rsdec` |
| XOR FEC | 简单异或冗余 | 自定义实现 |

### GStreamer RTP FEC 配置
```
发送端:
  voaacenc -> rtpmp4gpay -> rtpulpfecenc -> udpsink

接收端:
  udpsrc -> rtpulpfecdec -> rtpmp4gdepay -> aacdec
```

### 关键参数
| 参数 | 说明 | 推荐值 |
|------|------|--------|
| percentage | FEC 冗余百分比 | 5-15% |
| pt | FEC payload type | 动态分配 |
| protected-pt | 保护的 payload type | 对应视频/音频 |

## FEC vs RTX 对比
| 特性 | FEC | RTX |
|------|-----|-----|
| 延迟 | 低（无需等待） | 高（等待重传） |
| 带宽 | 增加（冗余数据） | 不增加（按需重传） |
| 恢复能力 | 适合随机丢包 | 适合突发丢包 |
| CPU 开销 | 编码/解码开销 | 较小 |
| 适用场景 | 实时性要求高 | 带宽敏感 |

## 最佳实践
1. **FEC + RTX 结合**: FEC 处理随机丢包，RTX 处理突发丢包
2. **动态调整 FEC 比例**: 网络差时增加冗余，网络好时减少冗余
3. **分层 FEC**: 对关键帧使用更高冗余比例

## Demo 代码说明
- `fecmanager.h/cpp` : FEC 配置管理器
- 支持：配置 FEC 参数、监控恢复统计、动态调整冗余比例
