#include "networkmonitor.h"
#include <QDateTime>

NetworkMonitor::NetworkMonitor(QObject *parent) : QObject(parent)
{
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &NetworkMonitor::updateStats);
}

NetworkMonitor::~NetworkMonitor() = default;

void NetworkMonitor::startMonitoring(int intervalMs)
{
    m_timer->setInterval(intervalMs);
    m_timer->start();
}

void NetworkMonitor::stopMonitoring()
{
    m_timer->stop();
}

void NetworkMonitor::setPipeline(GstElement *pipeline)
{
    m_pipeline = pipeline;
}

void NetworkMonitor::updateStats()
{
    if (!m_pipeline) return;

    // 获取管道统计信息
    GstStructure *stats = nullptr;
    // 注意：实际统计信息需要通过特定元素获取，这里简化处理
    // 实际项目中可以通过 rtspsrc 或 rtpbin 的 stats 属性获取

    // 计算带宽
    QDateTime now = QDateTime::currentDateTime();
    if (m_lastUpdate.isValid()) {
        qint64 elapsed = m_lastUpdate.msecsTo(now);
        if (elapsed > 0 && m_stats.bytesReceived > m_lastBytesReceived) {
            double bytesDiff = m_stats.bytesReceived - m_lastBytesReceived;
            m_stats.bandwidthMbps = (bytesDiff * 8.0 / 1000000.0) / (elapsed / 1000.0);
        }
    }
    m_lastUpdate = now;
    m_lastBytesReceived = m_stats.bytesReceived;

    // 评估网络质量
    QString quality = evaluateQuality();
    if (m_quality != quality) {
        m_quality = quality;
        emit qualityChanged(quality);
    }

    emit statsUpdated(m_stats);
}

QString NetworkMonitor::evaluateQuality() const
{
    if (m_stats.lossRatePercent > 10.0 || m_stats.bandwidthMbps < 0.5) {
        return "poor";
    } else if (m_stats.lossRatePercent > 5.0 || m_stats.bandwidthMbps < 2.0) {
        return "fair";
    } else if (m_stats.lossRatePercent > 1.0 || m_stats.bandwidthMbps < 5.0) {
        return "good";
    }
    return "excellent";
}
