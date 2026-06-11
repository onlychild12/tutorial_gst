#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    auto *central = new QWidget(this);
    setCentralWidget(central);
    auto *layout = new QVBoxLayout(central);

    m_videoWidget = new VideoWidget(this);
    m_videoWidget->setMinimumSize(640, 480);
    layout->addWidget(m_videoWidget);

    // 进度条
    m_positionSlider = new QSlider(Qt::Horizontal, this);
    layout->addWidget(m_positionSlider);

    // 时间显示
    m_timeLabel = new QLabel("00:00 / 00:00", this);
    layout->addWidget(m_timeLabel);

    // 按钮
    auto *btnLayout = new QHBoxLayout();
    QPushButton *btnOpen = new QPushButton("Open");
    QPushButton *btnPlay = new QPushButton("Play");
    QPushButton *btnPause = new QPushButton("Pause");
    QPushButton *btnStop = new QPushButton("Stop");
    btnLayout->addWidget(btnOpen);
    btnLayout->addWidget(btnPlay);
    btnLayout->addWidget(btnPause);
    btnLayout->addWidget(btnStop);
    layout->addLayout(btnLayout);

    // 音量
    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setMaximum(100);
    m_volumeSlider->setValue(50);
    layout->addWidget(m_volumeSlider);

    // 连接信号槽
    connect(btnOpen, &QPushButton::clicked, this, &MainWindow::onOpen);
    connect(btnPlay, &QPushButton::clicked, this, &MainWindow::onPlay);
    connect(btnPause, &QPushButton::clicked, this, &MainWindow::onPause);
    connect(btnStop, &QPushButton::clicked, this, &MainWindow::onStop);
    connect(m_positionSlider, &QSlider::sliderMoved, this, &MainWindow::onSliderMoved);
    connect(m_volumeSlider, &QSlider::valueChanged, this, &MainWindow::onVolumeChanged);

    // 播放器
    m_player = new GstPlayer(this);
    connect(m_player, &GstPlayer::positionChanged, this, &MainWindow::onPositionChanged);
    connect(m_player, &GstPlayer::durationChanged, this, &MainWindow::onDurationChanged);
    connect(m_player, &GstPlayer::error, [](const QString &msg) { qDebug() << "Error:" << msg; });
}

MainWindow::~MainWindow() = default;

void MainWindow::onOpen()
{
    QString file = QFileDialog::getOpenFileName(this, "Open Video", QString(),
        "Video Files (*.mp4 *.avi *.mkv *.mov);;All Files (*)");
    if (!file.isEmpty()) {
        m_player->load(QUrl::fromLocalFile(file).toString().toUtf8());
    }
}

void MainWindow::onPlay() { m_player->play(); }
void MainWindow::onPause() { m_player->pause(); }
void MainWindow::onStop() { m_player->stop(); }

void MainWindow::onSliderMoved(int value)
{
    m_player->seek(value);
}

void MainWindow::onVolumeChanged(int value)
{
    m_player->setVolume(value);
}

void MainWindow::onPositionChanged(qint64 position)
{
    if (!m_sliderPressed) {
        m_positionSlider->setValue(static_cast<int>(position));
    }
    qint64 dur = m_player->duration();
    m_timeLabel->setText(QString("%1 / %2").arg(position/1000).arg(dur/1000));
}

void MainWindow::onDurationChanged(qint64 duration)
{
    m_positionSlider->setMaximum(static_cast<int>(duration));
}
