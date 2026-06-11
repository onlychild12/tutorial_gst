#ifndef STATISTICSWIDGET_H
#define STATISTICSWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include <QGridLayout>
#include "networkmonitor.h"

class StatisticsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit StatisticsWidget(QWidget *parent = nullptr);

    void updateStats(const NetworkStats &stats);
    void setBuffering(int percent);

private:
    QLabel *m_bandwidthLabel = nullptr;
    QLabel *m_lossRateLabel = nullptr;
    QLabel *m_jitterLabel = nullptr;
    QLabel *m_latencyLabel = nullptr;
    QLabel *m_qualityLabel = nullptr;
    QProgressBar *m_bufferBar = nullptr;

    void setupUI();
};

#endif // STATISTICSWIDGET_H
