#include "jitterbufferdemo.h"
#include <QDebug>
#include <QTimer>

JitterBufferDemo::JitterBufferDemo(QObject *parent) : QObject(parent) {}

JitterBufferDemo::~JitterBufferDemo()
{
    stop();
    if (m_pipeline) {
        gst_object_unref(m_pipeline);
    }
}

bool JitterBufferDemo::buildPipeline(const QString &rtspUrl, bool useTCP, int latencyMs)
{
    m_pipeline = gst_pipeline_new("jitter-buffer-demo");
    m_rtspsrc = gst_element_factory_make("rtspsrc", "rtspsrc");
    GstElement *depay = gst_element_factory_make("rtph264depay", "depay");
    GstElement *decoder = gst_element_factory_make("avdec_h264", "decoder");
    GstElement *convert = gst_element_factory_make("videoconvert", "convert");
    GstElement *sink = gst_element_factory_make("d3dvideosink", "sink");

    if (!m_pipeline || !m_rtspsrc || !depay || !decoder || !convert || !sink) {
        emit error("Failed to create elements");
        return false;
    }

    // 设置 RTSP 源
    g_object_set(G_OBJECT(m_rtspsrc), "location", rtspUrl.toUtf8().constData(), nullptr);

    // 传输协议
    if (useTCP) {
        g_object_set(G_OBJECT(m_rtspsrc), "protocols", GST_RTSP_LOWER_TRANS_TCP, nullptr);
    }

    // 关键：设置延迟（抖动缓冲大小）
    g_object_set(G_OBJECT(m_rtspsrc), "latency", latencyMs, nullptr);

    // 启用重传
    if (m_retransmissionEnabled) {
        g_object_set(G_OBJECT(m_rtspsrc), "do-retransmission", TRUE, nullptr);
        g_object_set(G_OBJECT(m_rtspsrc), "rtx-time", 200, nullptr);  // 重传等待 200ms
    }

    // 组装管道
    gst_bin_add_many(GST_BIN(m_pipeline), m_rtspsrc, depay, decoder, convert, sink, nullptr);

    // rtspsrc pad-added 信号
    g_signal_connect(m_rtspsrc, "pad-added", G_CALLBACK(+[](GstElement *, GstPad *pad, gpointer data) {
        JitterBufferDemo *self = static_cast<JitterBufferDemo*>(data);
        GstElement *depay = gst_bin_get_by_name(GST_BIN(self->m_pipeline), "depay");
        if (depay) {
            GstPad *sinkPad = gst_element_get_static_pad(depay, "sink");
            if (!gst_pad_is_linked(sinkPad)) {
                GstPadLinkReturn ret = gst_pad_link(pad, sinkPad);
                if (ret != GST_PAD_LINK_OK) {
                    qDebug() << "Pad link failed:" << ret;
                }
            }
            gst_object_unref(sinkPad);
            gst_object_unref(depay);
        }
    }), this);

    gst_element_link_many(depay, decoder, convert, sink, nullptr);

    // Bus watch
    GstBus *bus = gst_element_get_bus(m_pipeline);
    gst_bus_add_watch(bus, onBusMessage, this);
    gst_object_unref(bus);

    return true;
}

bool JitterBufferDemo::setupWithRTX(const QString &rtspUrl, int latencyMs)
{
    stop();
    m_retransmissionEnabled = true;
    m_latency = latencyMs;
    return buildPipeline(rtspUrl, false, latencyMs);
}

bool JitterBufferDemo::setupWithTCP(const QString &rtspUrl)
{
    stop();
    return buildPipeline(rtspUrl, true, 500);
}

void JitterBufferDemo::setLatency(int ms)
{
    m_latency = ms;
    if (m_rtspsrc) {
        g_object_set(G_OBJECT(m_rtspsrc), "latency", ms, nullptr);
    }
}

void JitterBufferDemo::enableRetransmission(bool enabled)
{
    m_retransmissionEnabled = enabled;
    if (m_rtspsrc) {
        g_object_set(G_OBJECT(m_rtspsrc), "do-retransmission", enabled ? TRUE : FALSE, nullptr);
    }
}

void JitterBufferDemo::play()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
    }
}

void JitterBufferDemo::stop()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_NULL);
    }
}

void JitterBufferDemo::updateStats()
{
    if (!m_rtspsrc) return;

    // 获取 RTSP 统计信息
    GstStructure *stats = nullptr;
    g_object_get(G_OBJECT(m_rtspsrc), "stats", &stats, nullptr);
    if (stats) {
        const GValue *val = gst_structure_get_value(stats, "recv-rtp-stats");
        if (val) {
            // 解析 RTP 统计
        }
        gst_structure_free(stats);
    }

    emit statsUpdated(m_stats);
}

gboolean JitterBufferDemo::onBusMessage(GstBus *bus, GstMessage *msg, gpointer data)
{
    JitterBufferDemo *self = static_cast<JitterBufferDemo*>(data);
    self->handleMessage(bus, msg);
    return TRUE;
}

void JitterBufferDemo::handleMessage(GstBus *, GstMessage *msg)
{
    switch (GST_MESSAGE_TYPE(msg)) {
    case GST_MESSAGE_BUFFERING: {
        gint percent = 0;
        gst_message_parse_buffering(msg, &percent);
        emit bufferLevelChanged(percent);

        // 如果缓冲不足，暂停播放
        if (m_pipeline) {
            if (percent < 100) {
                gst_element_set_state(m_pipeline, GST_STATE_PAUSED);
            } else {
                gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
            }
        }
        break;
    }
    case GST_MESSAGE_ERROR: {
        GError *err = nullptr;
        gchar *debug = nullptr;
        gst_message_parse_error(msg, &err, &debug);
        emit error(QString::fromUtf8(err->message));
        g_error_free(err);
        g_free(debug);
        break;
    }
    default:
        break;
    }
}
