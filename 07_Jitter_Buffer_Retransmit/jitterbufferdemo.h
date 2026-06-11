#ifndef JITTERBUFFERDEMO_H
#define JITTERBUFFERDEMO_H

#include <QObject>
#include <gst/gst.h>

struct NetworkStats {
    guint64 packetsReceived = 0;
    guint64 packetsLost = 0;
    guint64 packetsReordered = 0;
    double jitter = 0.0;
    double packetLossRate = 0.0;
};

class JitterBufferDemo : public QObject
{
    Q_OBJECT
public:
    explicit JitterBufferDemo(QObject *parent = nullptr);
    ~JitterBufferDemo();

    bool setupWithRTX(const QString &rtspUrl, int latencyMs = 500);
    bool setupWithTCP(const QString &rtspUrl);
    void play();
    void stop();

    void setLatency(int ms);
    void enableRetransmission(bool enabled);
    NetworkStats getStats() const { return m_stats; }

signals:
    void statsUpdated(const NetworkStats &stats);
    void bufferLevelChanged(int percent);
    void error(const QString &message);

private:
    GstElement *m_pipeline = nullptr;
    GstElement *m_rtspsrc = nullptr;
    GstElement *m_rtpbin = nullptr;
    NetworkStats m_stats;
    int m_latency = 500;
    bool m_retransmissionEnabled = true;

    bool buildPipeline(const QString &rtspUrl, bool useTCP, int latencyMs);
    void updateStats();
    static gboolean onBusMessage(GstBus *bus, GstMessage *msg, gpointer data);
    void handleMessage(GstBus *bus, GstMessage *msg);
};

#endif // JITTERBUFFERDEMO_H
