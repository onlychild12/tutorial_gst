#ifndef NETWORKMONITOR_H
#define NETWORKMONITOR_H

#include <QObject>
#include <QTimer>
#include <gst/gst.h>

struct NetworkStats {
    double bandwidthMbps = 0.0;
    double lossRatePercent = 0.0;
    double jitterMs = 0.0;
    double latencyMs = 0.0;
    int bufferLevel = 0;
    quint64 bytesReceived = 0;
    quint64 packetsLost = 0;
};

class NetworkMonitor : public QObject
{
    Q_OBJECT
public:
    explicit NetworkMonitor(QObject *parent = nullptr);
    ~NetworkMonitor();

    void startMonitoring(int intervalMs = 1000);
    void stopMonitoring();

    void setPipeline(GstElement *pipeline);

    NetworkStats currentStats() const { return m_stats; }

signals:
    void statsUpdated(const NetworkStats &stats);
    void qualityChanged(const QString &quality);  // "excellent", "good", "fair", "poor"

private:
    void updateStats();
    QString evaluateQuality() const;

    QTimer *m_timer = nullptr;
    GstElement *m_pipeline = nullptr;
    NetworkStats m_stats;
    QDateTime m_lastUpdate;
    quint64 m_lastBytesReceived = 0;
};

#endif // NETWORKMONITOR_H
