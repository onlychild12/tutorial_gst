# 10 完整的 Qt 弱网播放器

## 课程目标
- 综合运用前面所有知识
- 构建一个功能完整的 Qt + GStreamer 弱网播放器
- 包含：视频播放、RTSP 网络播放、弱网处理、统计监控

## 项目功能

### 核心功能
- [x] 播放本地视频文件 (mp4, avi, mkv, mov)
- [x] 播放 RTSP 网络流
- [x] 播放/暂停/停止/进度控制
- [x] 音量控制
- [x] 全屏切换

### 弱网处理功能
- [x] UDP/TCP 传输协议切换
- [x] 抖动缓冲配置 (latency)
- [x] RTP 重传 (RTX) 启用/禁用
- [x] FEC 前向纠错配置
- [x] 自适应码率（多 profile 切换）
- [x] 自动重连

### 监控功能
- [x] 实时网络统计（带宽、丢包率、抖动）
- [x] 缓冲状态显示
- [x] FEC 恢复统计
- [x] 码率切换历史

## 项目结构
```
10_Complete_Qt_Player/
  CMakeLists.txt
  main.cpp
  mainwindow.h/cpp
  videowidget.h/cpp          # 视频渲染组件
  playercontroller.h/cpp     # 播放控制逻辑
  networkmonitor.h/cpp       # 网络质量监控
  weaknetworkhandler.h/cpp   # 弱网处理核心
  statisticswidget.h/cpp     # 统计面板 UI
  resources/
    icons/
    styles/
```

## 编译运行
```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH="C:/Qt/5.15.2/msvc2019_64"
cmake --build . --config Release
./WeakNetworkPlayer.exe
```

## 截图
- 主界面: 视频窗口 + 控制栏 + 统计面板
- 弱网设置: 协议选择 + 缓冲参数 + FEC 配置
- 统计面板: 实时图表展示网络质量
