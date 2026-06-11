#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QShortcut>
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setupUI();
    setupConnections();

    m_player = new PlayerController(this);
    m_monitor = new NetworkMonitor(this);

    // 信号连接
    connect(m_player, &PlayerController::positionChanged, this, &MainWindow::onPositionChanged);
    connect(m_player, &PlayerController::durationChanged, this, &MainWindow::onDurationChanged);
    connect(m_player, &PlayerController::buffering, this, &MainWindow::onBuffering);
    connect(m_player, &PlayerController::error, this, &MainWindow::onError);
    connect(m_monitor, &NetworkMonitor::statsUpdated, this, &MainWindow::onNetworkStatsUpdated);

    m_monitor->startMonitoring();
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUI()
{
    auto *central = new QWidget(this);
    setCentralWidget(central);
    auto *mainLayout = new QVBoxLayout(central);

    // 视频窗口
    m_videoWidget = new VideoWidget(this);
    m_videoWidget->setMinimumSize(640, 480);
    mainLayout->addWidget(m_videoWidget, 1);

    // 进度条
    m_positionSlider = new QSlider(Qt::Horizontal, this);
    m_positionSlider->setEnabled(false);
    mainLayout->addWidget(m_positionSlider);

    // 时间显示
    m_timeLabel = new QLabel("00:00 / 00:00", this);
    mainLayout->addWidget(m_timeLabel);

    // 控制栏
    auto *controlLayout = new QHBoxLayout();
    m_btnPlay = new QPushButton("Play", this);
    m_btnPause = new QPushButton("Pause", this);
    m_btnStop = new QPushButton("Stop", this);
    QPushButton *btnOpen = new QPushButton("Open File", this);
    QPushButton *btnRTSP = new QPushButton("Open RTSP", this);
    QPushButton *btnFullscreen = new QPushButton("Fullscreen", this);

    controlLayout->addWidget(btnOpen);
    controlLayout->addWidget(btnRTSP);
    controlLayout->addWidget(m_btnPlay);
    controlLayout->addWidget(m_btnPause);
    controlLayout->addWidget(m_btnStop);
    controlLayout->addWidget(btnFullscreen);

    // 音量
    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setMaximum(100);
    m_volumeSlider->setValue(50);
    m_volumeSlider->setMaximumWidth(100);
    controlLayout->addWidget(new QLabel("Vol:"));
    controlLayout->addWidget(m_volumeSlider);
    controlLayout->addStretch();

    mainLayout->addLayout(controlLayout);

    // 弱网设置面板
    auto *weakNetGroup = new QHBoxLayout();
    weakNetGroup->addWidget(new QLabel("Transport:"));
    m_transportCombo = new QComboBox(this);
    m_transportCombo->addItems({"UDP", "TCP"});
    weakNetGroup->addWidget(m_transportCombo);

    weakNetGroup->addWidget(new QLabel("Latency:"));
    m_latencySlider = new QSlider(Qt::Horizontal, this);
    m_latencySlider->setRange(100, 3000);
    m_latencySlider->setValue(500);
    m_latencySlider->setMaximumWidth(150);
    weakNetGroup->addWidget(m_latencySlider);
    m_latencyLabel = new QLabel("500ms", this);
    weakNetGroup->addWidget(m_latencyLabel);

    m_btnRTX = new QPushButton("RTX: OFF", this);
    m_btnRTX->setCheckable(true);
    weakNetGroup->addWidget(m_btnRTX);

    m_btnFEC = new QPushButton("FEC: OFF", this);
    m_btnFEC->setCheckable(true);
    weakNetGroup->addWidget(m_btnFEC);

    m_btnAdaptive = new QPushButton("Adaptive: OFF", this);
    m_btnAdaptive->setCheckable(true);
    weakNetGroup->addWidget(m_btnAdaptive);
    weakNetGroup->addStretch();

    mainLayout->addLayout(weakNetGroup);

    // 统计面板
    m_statsWidget = new StatisticsWidget(this);
    mainLayout->addWidget(m_statsWidget);

    // 全屏快捷键
    new QShortcut(QKeySequence("F"), this, this, &MainWindow::onFullscreen);
    new QShortcut(QKeySequence("Esc"), this, [this]() {
        if (m_isFullscreen) onFullscreen();
    });
}

void MainWindow::setupConnections()
{
    // 已在 setupUI 中通过变量获取了部分按钮
    // 这里补充其他连接
}

void MainWindow::onOpenFile()
{
    QString file = QFileDialog::getOpenFileName(this, "Open Video", QString(),
        "Video Files (*.mp4 *.avi *.mkv *.mov);;All Files (*)");
    if (!file.isEmpty()) {
        m_player->openFile(file);
        m_positionSlider->setEnabled(true);
    }
}

void MainWindow::onOpenRTSP()
{
    bool ok;
    QString url = QInputDialog::getText(this, "Open RTSP Stream", "RTSP URL:",
        QLineEdit::Normal, "rtsp://", &ok);
    if (ok && !url.isEmpty()) {
        m_player->openRTSP(url, m_transportCombo->currentText() == "TCP");
        m_positionSlider->setEnabled(true);
    }
}

void MainWindow::onPlay() { m_player->play(); }
void MainWindow::onPause() { m_player->pause(); }
void MainWindow::onStop()
{
    m_player->stop();
    m_positionSlider->setValue(0);
    m_positionSlider->setEnabled(false);
}

void MainWindow::onSeek(int value)
{
    if (!m_seeking) {
        m_player->seek(value);
    }
}

void MainWindow::onVolumeChanged(int value)
{
    m_player->setVolume(value);
}

void MainWindow::onFullscreen()
{
    if (m_isFullscreen) {
        showNormal();
        m_isFullscreen = false;
    } else {
        showFullScreen();
        m_isFullscreen = true;
    }
}

void MainWindow::onTransportChanged(int index)
{
    bool useTCP = (index == 1);
    m_player->setTransport(useTCP);
}

void MainWindow::onLatencyChanged(int value)
{
    m_latencyLabel->setText(QString("%1ms").arg(value));
    m_player->setLatency(value);
}

void MainWindow::onRTXToggled(bool enabled)
{
    m_btnRTX->setText(enabled ? "RTX: ON" : "RTX: OFF");
    m_player->enableRetransmission(enabled);
}

void MainWindow::onFECToggled(bool enabled)
{
    m_btnFEC->setText(enabled ? "FEC: ON" : "FEC: OFF");
    m_player->enableFEC(enabled);
}

void MainWindow::onAdaptiveBitrateToggled(bool enabled)
{
    m_btnAdaptive->setText(enabled ? "Adaptive: ON" : "Adaptive: OFF");
    m_player->enableAdaptiveBitrate(enabled);
}

void MainWindow::onPositionChanged(qint64 pos)
{
    m_positionSlider->blockSignals(true);
    m_positionSlider->setValue(static_cast<int>(pos));
    m_positionSlider->blockSignals(false);
    onDurationChanged(m_player->duration());
}

void MainWindow::onDurationChanged(qint64 dur)
{
    if (dur > 0) {
        m_positionSlider->setMaximum(static_cast<int>(dur));
        m_timeLabel->setText(QString("%1 / %2")
            .arg(formatTime(m_player->position()))
            .arg(formatTime(dur)));
    }
}

void MainWindow::onNetworkStatsUpdated(const NetworkStats &stats)
{
    m_statsWidget->updateStats(stats);
}

void MainWindow::onBuffering(int percent)
{
    m_statsWidget->setBuffering(percent);
}

void MainWindow::onError(const QString &message)
{
    QMessageBox::critical(this, "Error", message);
}

QString MainWindow::formatTime(qint64 ms) const
{
    int seconds = static_cast<int>(ms / 1000);
    int minutes = seconds / 60;
    seconds = seconds % 60;
    return QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0'));
}
