#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include "../02_Basic_Player_Widget/videowidget.h"
#include "gstplayer.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onOpen();
    void onPlay();
    void onPause();
    void onStop();
    void onSliderMoved(int value);
    void onVolumeChanged(int value);
    void onPositionChanged(qint64 position);
    void onDurationChanged(qint64 duration);

private:
    VideoWidget *m_videoWidget = nullptr;
    GstPlayer *m_player = nullptr;
    QSlider *m_positionSlider = nullptr;
    QSlider *m_volumeSlider = nullptr;
    QLabel *m_timeLabel = nullptr;
    bool m_sliderPressed = false;
};

#endif // MAINWINDOW_H
