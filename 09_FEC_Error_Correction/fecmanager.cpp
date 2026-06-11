#include "fecmanager.h"
#include <QDebug>

FECManager::FECManager(QObject *parent) : QObject(parent) {}

FECManager::~FECManager()
{
    if (m_fecEnc) {
        gst_object_unref(m_fecEnc);
    }
    if (m_fecDec) {
        gst_object_unref(m_fecDec);
    }
}

bool FECManager::setupFECEncoder(GstBin *pipeline, GstElement *before, int redundancyPercent)
{
    m_fecEnc = gst_element_factory_make("rtpulpfecenc", "fec-enc");
    if (!m_fecEnc) {
        qDebug() << "rtpulpfecenc not available, FEC not supported";
        return false;
    }

    // 设置 FEC 冗余比例
    g_object_set(G_OBJECT(m_fecEnc), "percentage", redundancyPercent, nullptr);
    g_object_set(G_OBJECT(m_fecEnc), "pt", 120, nullptr);  // FEC payload type

    // 插入到管道中
    // before -> fecenc
    GstPad *srcPad = gst_element_get_static_pad(before, "src");
    GstPad *sinkPad = gst_element_get_static_pad(m_fecEnc, "sink");
    // 注意：这里需要更复杂的插入逻辑，实际使用时需要根据管道结构调整
    // 简化示例，假设 before 后面直接连接 fecenc

    return true;
}

bool FECManager::setupFECDecoder(GstBin *pipeline, GstElement *after)
{
    m_fecDec = gst_element_factory_make("rtpulpfecdec", "fec-dec");
    if (!m_fecDec) {
        qDebug() << "rtpulpfecdec not available, FEC not supported";
        return false;
    }

    // 插入到管道中
    // fecdec -> after

    return true;
}

void FECManager::setRedundancyPercent(int percent)
{
    percent = qBound(0, percent, 50);
    if (m_fecEnc) {
        g_object_set(G_OBJECT(m_fecEnc), "percentage", percent, nullptr);
    }
    m_stats.redundancyRate = percent;
    emit redundancyChanged(percent);
}

void FECManager::enableAdaptiveFEC(bool enabled)
{
    m_adaptiveEnabled = enabled;
    if (enabled) {
        // 启动自适应调整逻辑
        // 根据丢包率动态调整 FEC 比例
        // 丢包率高 -> 增加冗余
        // 丢包率低 -> 减少冗余
    }
}

void FECManager::updateStats()
{
    if (!m_fecDec) return;

    // 获取 FEC 统计
    GstStructure *stats = nullptr;
    g_object_get(G_OBJECT(m_fecDec), "stats", &stats, nullptr);
    if (stats) {
        const GValue *val = gst_structure_get_value(stats, "recovered-packets");
        if (val) {
            m_stats.recoveredPackets = g_value_get_uint64(val);
        }
        // 解析更多统计信息...
        gst_structure_free(stats);
    }

    // 计算恢复率
    if (m_stats.totalPackets > 0) {
        m_stats.recoveryRate = (double)m_stats.recoveredPackets / m_stats.totalPackets * 100.0;
    }

    emit statsUpdated(m_stats);
}

void FECManager::onStats(GstElement *element, gpointer data)
{
    FECManager *self = static_cast<FECManager*>(data);
    self->updateStats();
}
