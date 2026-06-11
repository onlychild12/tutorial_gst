#include "playercontroller.h"
#include <QDebug>

PlayerController::PlayerController(QObject *parent) : QObject(parent)
{
    m_positionTimer = new QTimer(this);
    m_positionTimer->setInterval(200);
    connect(m_positionTimer, &QTimer::timeout, [this]() {
        if (m_pipeline) {
            gint64 pos = 0, dur = 0;
            if (gst_element_query_position(m_pipeline, GST_FORMAT_TIME, &pos)) {
                m_position = pos / GST_MSECOND;
                emit positionChanged(m_position);
            }
            if (gst_element_query_duration(m_pipeline, GST_FORMAT_TIME, &dur)) {
                if (m_duration != dur / GST_MSECOND) {
                    m_duration = dur / GST_MSECOND;
                    emit durationChanged(m_duration);
                }
            }
        }
    });
}

PlayerController::~PlayerController()
{
    destroyPipeline();
}

bool PlayerController::openFile(const QString &filePath)
{
    destroyPipeline();

    m_pipeline = gst_element_factory_make("playbin", "player");
    if (!m_pipeline) {
        emit error("Failed to create playbin");
        return false;
    }

    g_object_set(G_OBJECT(m_pipeline), "uri",
        QUrl::fromLocalFile(filePath).toString().toUtf8().constData(), nullptr);

    GstBus *bus = gst_element_get_bus(m_pipeline);
    gst_bus_add_watch(bus, busCallback, this);
    gst_object_unref(bus);

    return true;
}

bool PlayerController::openRTSP(const QString &url, bool useTCP)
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

    g_object_set(G_OBJECT(m_rtspsrc), "location", url.toUtf8().constData(), nullptr);
    if (useTCP) {
        g_object_set(G_OBJECT(m_rtspsrc), "protocols", GST_RTSP_LOWER_TRANS_TCP, nullptr);
    }
    g_object_set(G_OBJECT(m_rtspsrc), "latency", 500, nullptr);
    g_object_set(G_OBJECT(m_rtspsrc), "do-retransmission", TRUE, nullptr);

    gst_bin_add_many(GST_BIN(m_pipeline), m_rtspsrc, depay, decoder, convert, sink, nullptr);

    g_signal_connect(m_rtspsrc, "pad-added", G_CALLBACK(+[](GstElement *, GstPad *pad, gpointer data) {
        auto *self = static_cast<PlayerController*>(data);
        GstElement *depay = gst_bin_get_by_name(GST_BIN(self->m_pipeline), "depay");
        if (depay) {
            GstPad *sinkPad = gst_element_get_static_pad(depay, "sink");
            if (!gst_pad_is_linked(sinkPad)) {
                gst_pad_link(pad, sinkPad);
            }
            gst_object_unref(sinkPad);
            gst_object_unref(depay);
        }
    }), this);

    gst_element_link_many(depay, decoder, convert, sink, nullptr);

    GstBus *bus = gst_element_get_bus(m_pipeline);
    gst_bus_add_watch(bus, busCallback, this);
    gst_object_unref(bus);

    return true;
}

void PlayerController::play()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
        m_positionTimer->start();
    }
}

void PlayerController::pause()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_PAUSED);
        m_positionTimer->stop();
    }
}

void PlayerController::stop()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_NULL);
        m_positionTimer->stop();
        m_position = 0;
        m_duration = 0;
    }
}

void PlayerController::seek(qint64 positionMs)
{
    if (!m_pipeline) return;
    gint64 pos = positionMs * GST_MSECOND;
    gst_element_seek_simple(m_pipeline, GST_FORMAT_TIME,
        (GstSeekFlags)(GST_SEEK_FLAG_FLUSH | GST_SEEK_FLAG_KEY_UNIT), pos);
}

void PlayerController::setVolume(int percent)
{
    if (m_pipeline) {
        gdouble vol = qBound(0, percent, 100) / 100.0;
        g_object_set(G_OBJECT(m_pipeline), "volume", vol, nullptr);
    }
}

void PlayerController::setTransport(bool useTCP)
{
    if (m_rtspsrc) {
        GstRTSPTransport transport;
        transport.lowert = useTCP ? GST_RTSP_LOWER_TRANS_TCP : GST_RTSP_LOWER_TRANS_UDP;
        g_object_set(G_OBJECT(m_rtspsrc), "protocols", transport.lowert, nullptr);
    }
}

void PlayerController::setLatency(int ms)
{
    if (m_rtspsrc) {
        g_object_set(G_OBJECT(m_rtspsrc), "latency", ms, nullptr);
    }
}

void PlayerController::enableRetransmission(bool enabled)
{
    if (m_rtspsrc) {
        g_object_set(G_OBJECT(m_rtspsrc), "do-retransmission", enabled ? TRUE : FALSE, nullptr);
    }
}

void PlayerController::enableFEC(bool enabled)
{
    // FEC 需要在管道构建时配置
    Q_UNUSED(enabled)
    qDebug() << "FEC support requires pipeline rebuild with rtpulpfecenc/dec";
}

void PlayerController::enableAdaptiveBitrate(bool enabled)
{
    Q_UNUSED(enabled)
    // 自适应码率需要多 profile 支持，这里仅作为接口保留
    qDebug() << "Adaptive bitrate requires multiple stream profiles";
}

qint64 PlayerController::position() const { return m_position; }
qint64 PlayerController::duration() const { return m_duration; }

void PlayerController::destroyPipeline()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_NULL);
        gst_object_unref(m_pipeline);
        m_pipeline = nullptr;
        m_rtspsrc = nullptr;
    }
}

gboolean PlayerController::busCallback(GstBus *, GstMessage *msg, gpointer data)
{
    PlayerController *self = static_cast<PlayerController*>(data);
    self->onBusMessage(msg);
    return TRUE;
}

void PlayerController::onBusMessage(GstMessage *msg)
{
    switch (GST_MESSAGE_TYPE(msg)) {
    case GST_MESSAGE_EOS:
        m_positionTimer->stop();
        break;
    case GST_MESSAGE_ERROR: {
        GError *err = nullptr;
        gchar *debug = nullptr;
        gst_message_parse_error(msg, &err, &debug);
        emit error(QString::fromUtf8(err->message));
        g_error_free(err);
        g_free(debug);
        break;
    }
    case GST_MESSAGE_BUFFERING: {
        gint percent = 0;
        gst_message_parse_buffering(msg, &percent);
        emit buffering(percent);
        if (m_pipeline) {
            if (percent < 100) {
                gst_element_set_state(m_pipeline, GST_STATE_PAUSED);
            } else {
                gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
            }
        }
        break;
    }
    default:
        break;
    }
}
