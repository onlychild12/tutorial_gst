#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QProgressBar>
#include <QTimer>
#include <QTabWidget>
#include "videowidget.h"
#include "playercontroller.h"
#include "networkmonitor.h"
#include "statisticswidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 播放控制
    void onOpenFile();
    void onOpenRTSP();
    void onPlay();
    void onPause();
    void onStop();
    void onSeek(int value);
    void onVolumeChanged(int value);
    void onFullscreen();

    // 弱网设置
    void onTransportChanged(int index);
    void onLatencyChanged(int value);
    void onRTXToggled(bool enabled);
    void onFECToggled(bool enabled);
    void onAdaptiveBitrateToggled(bool enabled);

    // 统计更新
    void onPositionChanged(qint64 pos);
    void onDurationChanged(qint64 dur);
    void onNetworkStatsUpdated(const NetworkStats &stats);
    void onBuffering(int percent);
    void onError(const QString &message);

private:
    void setupUI();
    void setupConnections();
    QString formatTime(qint64 ms) const;

    // UI Components
    VideoWidget *m_videoWidget = nullptr;
    QSlider *m_positionSlider = nullptr;
    QLabel *m_timeLabel = nullptr;
    QPushButton *m_btnPlay = nullptr;
    QPushButton *m_btnPause = nullptr;
    QPushButton *m_btnStop = nullptr;
    QSlider *m_volumeSlider = nullptr;

    // 弱网设置面板
    QComboBox *m_transportCombo = nullptr;
    QSlider *m_latencySlider = nullptr;
    QLabel *m_latencyLabel = nullptr;
    QPushButton *m_btnRTX = nullptr;
    QPushButton *m_btnFEC = nullptr;
    QPushButton *m_btnAdaptive = nullptr;

    // 统计面板
    StatisticsWidget *m_statsWidget = nullptr;

    // 控制器
    PlayerController *m_player = nullptr;
    NetworkMonitor *m_monitor = nullptr;

    bool m_seeking = false;
    bool m_isFullscreen = false;
};

#endif // MAINWINDOW_H
