#include "statisticswidget.h"

StatisticsWidget::StatisticsWidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void StatisticsWidget::setupUI()
{
    auto *layout = new QGridLayout(this);

    layout->addWidget(new QLabel("Bandwidth:"), 0, 0);
    m_bandwidthLabel = new QLabel("0.0 Mbps");
    layout->addWidget(m_bandwidthLabel, 0, 1);

    layout->addWidget(new QLabel("Loss Rate:"), 1, 0);
    m_lossRateLabel = new QLabel("0.0%");
    layout->addWidget(m_lossRateLabel, 1, 1);

    layout->addWidget(new QLabel("Jitter:"), 2, 0);
    m_jitterLabel = new QLabel("0.0 ms");
    layout->addWidget(m_jitterLabel, 2, 1);

    layout->addWidget(new QLabel("Latency:"), 3, 0);
    m_latencyLabel = new QLabel("0.0 ms");
    layout->addWidget(m_latencyLabel, 3, 1);

    layout->addWidget(new QLabel("Quality:"), 4, 0);
    m_qualityLabel = new QLabel("Unknown");
    layout->addWidget(m_qualityLabel, 4, 1);

    layout->addWidget(new QLabel("Buffer:"), 5, 0);
    m_bufferBar = new QProgressBar(this);
    m_bufferBar->setMaximum(100);
    m_bufferBar->setValue(0);
    layout->addWidget(m_bufferBar, 5, 1);

    layout->setColumnStretch(1, 1);
}

void StatisticsWidget::updateStats(const NetworkStats &stats)
{
    m_bandwidthLabel->setText(QString("%1 Mbps").arg(stats.bandwidthMbps, 0, 'f', 2));
    m_lossRateLabel->setText(QString("%1%").arg(stats.lossRatePercent, 0, 'f', 2));
    m_jitterLabel->setText(QString("%1 ms").arg(stats.jitterMs, 0, 'f', 2));
    m_latencyLabel->setText(QString("%1 ms").arg(stats.latencyMs, 0, 'f', 2));
    m_bufferBar->setValue(stats.bufferLevel);
}

void StatisticsWidget::setBuffering(int percent)
{
    m_bufferBar->setValue(percent);
}
