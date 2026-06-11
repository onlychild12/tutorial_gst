#ifndef FECMANAGER_H
#define FECMANAGER_H

#include <QObject>
#include <gst/gst.h>

struct FECStats {
    guint64 totalPackets = 0;
    guint64 lostPackets = 0;
    guint64 recoveredPackets = 0;
    guint64 fecPackets = 0;
    double recoveryRate = 0.0;  // 恢复率 %
    double redundancyRate = 5.0; // 当前冗余比例 %
};

class FECManager : public QObject
{
    Q_OBJECT
public:
    explicit FECManager(QObject *parent = nullptr);
    ~FECManager();

    // 在管道中插入 FEC 元素
    bool setupFECEncoder(GstBin *pipeline, GstElement *before, int redundancyPercent = 10);
    bool setupFECDecoder(GstBin *pipeline, GstElement *after);

    // 动态调整
    void setRedundancyPercent(int percent);  // 0-50
    void enableAdaptiveFEC(bool enabled);

    FECStats getStats() const { return m_stats; }

signals:
    void statsUpdated(const FECStats &stats);
    void redundancyChanged(int percent);

private:
    GstElement *m_fecEnc = nullptr;
    GstElement *m_fecDec = nullptr;
    FECStats m_stats;
    bool m_adaptiveEnabled = false;

    void updateStats();
    static void onStats(GstElement *element, gpointer data);
};

#endif // FECMANAGER_H
