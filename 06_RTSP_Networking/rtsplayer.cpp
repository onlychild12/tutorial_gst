#include "rtsplayer.h"
#include <QDebug>

RTSPPlayer::RTSPPlayer(QObject *parent) : QObject(parent)
{
    m_reconnectTimer = new QTimer(this);
    m_reconnectTimer->setInterval(m_reconnectInterval * 1000);
    connect(m_reconnectTimer, &QTimer::timeout, [this]() {
        if (!m_playing && !m_url.isEmpty()) {
            m_reconnectAttempt++;
            emit reconnecting(m_reconnectAttempt);
            open(m_url, m_transport);
        }
    });
}

RTSPPlayer::~RTSPPlayer()
{
    destroyPipeline();
}

bool RTSPPlayer::buildPipeline()
{
    destroyPipeline();

    m_pipeline = gst_pipeline_new("rtsp-player");
    m_rtspsrc = gst_element_factory_make("rtspsrc", "rtspsrc");
    GstElement *depay = gst_element_factory_make("rtph264depay", "depay");
    GstElement *decoder = gst_element_factory_make("avdec_h264", "decoder");
    GstElement *convert = gst_element_factory_make("videoconvert", "convert");
    GstElement *sink = gst_element_factory_make("d3dvideosink", "sink");

    if (!m_pipeline || !m_rtspsrc || !depay || !decoder || !convert || !sink) {
        emit error("Failed to create RTSP elements");
        return false;
    }

    // 设置 RTSP URL
    g_object_set(G_OBJECT(m_rtspsrc), "location", m_url.toUtf8().constData(), nullptr);

    // 设置传输协议
    GstRTSPTransport transport;
    transport.lowert = (m_transport == TCP) ? GST_RTSP_LOWER_TRANS_TCP : GST_RTSP_LOWER_TRANS_UDP;
    g_object_set(G_OBJECT(m_rtspsrc), "protocols", transport.lowert, nullptr);

    // 设置延迟
    g_object_set(G_OBJECT(m_rtspsrc), "latency", 200, nullptr);

    // 组装管道
    gst_bin_add_many(GST_BIN(m_pipeline), m_rtspsrc, depay, decoder, convert, sink, nullptr);

    // rtspsrc -> depay
    g_signal_connect(m_rtspsrc, "pad-added", G_CALLBACK(+[](GstElement *, GstPad *pad, gpointer data) {
        RTSPPlayer *self = static_cast<RTSPPlayer*>(data);
        GstElement *depay = gst_bin_get_by_name(GST_BIN(self->m_pipeline), "depay");
        if (depay) {
            GstPad *sinkPad = gst_element_get_static_pad(depay, "sink");
            if (!gst_pad_is_linked(sinkPad)) {
                GstPadLinkReturn ret = gst_pad_link(pad, sinkPad);
                if (ret == GST_PAD_LINK_OK) {
                    emit self->connected();
                }
            }
            gst_object_unref(sinkPad);
            gst_object_unref(depay);
        }
    }), this);

    // depay -> decoder -> convert -> sink
    gst_element_link_many(depay, decoder, convert, sink, nullptr);

    // 添加 bus watch
    GstBus *bus = gst_element_get_bus(m_pipeline);
    gst_bus_add_watch(bus, onBusMessage, this);
    gst_object_unref(bus);

    return true;
}

bool RTSPPlayer::open(const QString &url, Transport transport)
{
    m_url = url;
    m_transport = transport;
    m_reconnectAttempt = 0;

    if (!buildPipeline()) {
        return false;
    }

    return true;
}

void RTSPPlayer::play()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
        m_playing = true;
        m_reconnectTimer->stop();
    }
}

void RTSPPlayer::stop()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_NULL);
        m_playing = false;
        emit disconnected();
    }
    m_reconnectTimer->stop();
}

void RTSPPlayer::setLatency(int ms)
{
    if (m_rtspsrc) {
        g_object_set(G_OBJECT(m_rtspsrc), "latency", ms, nullptr);
    }
}

void RTSPPlayer::setAutoReconnect(bool enabled)
{
    m_autoReconnect = enabled;
}

void RTSPPlayer::setReconnectInterval(int seconds)
{
    m_reconnectInterval = seconds;
    m_reconnectTimer->setInterval(seconds * 1000);
}

void RTSPPlayer::destroyPipeline()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_NULL);
        gst_object_unref(m_pipeline);
        m_pipeline = nullptr;
        m_rtspsrc = nullptr;
    }
}

gboolean RTSPPlayer::onBusMessage(GstBus *bus, GstMessage *msg, gpointer data)
{
    RTSPPlayer *self = static_cast<RTSPPlayer*>(data);
    self->handleMessage(bus, msg);
    return TRUE;
}

void RTSPPlayer::handleMessage(GstBus *, GstMessage *msg)
{
    switch (GST_MESSAGE_TYPE(msg)) {
    case GST_MESSAGE_EOS:
        qDebug() << "RTSP stream ended";
        m_playing = false;
        emit disconnected();
        if (m_autoReconnect) {
            m_reconnectTimer->start();
        }
        break;
    case GST_MESSAGE_ERROR: {
        GError *err = nullptr;
        gchar *debug = nullptr;
        gst_message_parse_error(msg, &err, &debug);
        qDebug() << "RTSP Error:" << err->message;
        emit error(QString::fromUtf8(err->message));
        g_error_free(err);
        g_free(debug);

        m_playing = false;
        if (m_autoReconnect) {
            m_reconnectTimer->start();
        }
        break;
    }
    default:
        break;
    }
}
