#include "gstbusbridge.h"
#include <QDebug>

GstBusBridge::GstBusBridge(GstElement *pipeline, QObject *parent)
    : QObject(parent), m_pipeline(pipeline)
{
    if (m_pipeline) {
        setPipeline(m_pipeline);
    }
}

GstBusBridge::~GstBusBridge()
{
    if (m_watchId && m_pipeline) {
        GstBus *bus = gst_element_get_bus(m_pipeline);
        gst_bus_remove_watch(bus);
        gst_object_unref(bus);
    }
}

void GstBusBridge::setPipeline(GstElement *pipeline)
{
    m_pipeline = pipeline;
    GstBus *bus = gst_element_get_bus(m_pipeline);
    m_watchId = gst_bus_add_watch(bus, onBusMessage, this);
    gst_object_unref(bus);
}

gboolean GstBusBridge::onBusMessage(GstBus *bus, GstMessage *msg, gpointer data)
{
    GstBusBridge *self = static_cast<GstBridge*>(data);
    self->handleMessage(bus, msg);
    return TRUE;
}

void GstBusBridge::handleMessage(GstBus *, GstMessage *msg)
{
    switch (GST_MESSAGE_TYPE(msg)) {
    case GST_MESSAGE_EOS:
        emit eos();
        break;

    case GST_MESSAGE_ERROR: {
        GError *err = nullptr;
        gchar *debug = nullptr;
        gst_message_parse_error(msg, &err, &debug);
        emit error(QString::fromUtf8(err->message), QString::fromUtf8(debug ? debug : ""));
        g_error_free(err);
        g_free(debug);
        break;
    }

    case GST_MESSAGE_WARNING: {
        GError *err = nullptr;
        gchar *debug = nullptr;
        gst_message_parse_warning(msg, &err, &debug);
        emit warning(QString::fromUtf8(err->message));
        g_error_free(err);
        g_free(debug);
        break;
    }

    case GST_MESSAGE_STATE_CHANGED: {
        GstState oldState, newState, pendingState;
        gst_message_parse_state_changed(msg, &oldState, &newState, &pendingState);
        // 只处理管道级别的状态变化（避免处理元素级别的）
        if (GST_MESSAGE_SRC(msg) == GST_OBJECT(m_pipeline)) {
            emit stateChanged(oldState, newState, pendingState);
        }
        break;
    }

    case GST_MESSAGE_BUFFERING: {
        gint percent = 0;
        gst_message_parse_buffering(msg, &percent);
        emit buffering(percent);
        break;
    }

    case GST_MESSAGE_TAG:
        parseTags(msg);
        break;

    case GST_MESSAGE_CLOCK_LOST:
        emit clockLost();
        break;

    case GST_MESSAGE_LATENCY:
        emit latencyChanged();
        break;

    case GST_MESSAGE_QOS: {
        GstQOSType type;
        guint64 processed, dropped;
        gst_message_parse_qos(msg, &type, &processed, &dropped);
        // 注意：QoS 消息的详细解析需要使用 gst_message_parse_qos_values
        break;
    }

    default:
        break;
    }
}

void GstBusBridge::parseTags(GstMessage *msg)
{
    GstTagList *tags = nullptr;
    gst_message_parse_tag(msg, &tags);
    if (!tags) return;

    GstTagInfo info;
    gchar *str = nullptr;

    if (gst_tag_list_get_string(tags, GST_TAG_TITLE, &str)) {
        info.title = QString::fromUtf8(str);
        g_free(str);
    }
    if (gst_tag_list_get_string(tags, GST_TAG_ARTIST, &str)) {
        info.artist = QString::fromUtf8(str);
        g_free(str);
    }
    if (gst_tag_list_get_string(tags, GST_TAG_ALBUM, &str)) {
        info.album = QString::fromUtf8(str);
        g_free(str);
    }
    if (gst_tag_list_get_string(tags, GST_TAG_CODEC, &str)) {
        info.codec = QString::fromUtf8(str);
        g_free(str);
    }
    guint bitrate = 0;
    if (gst_tag_list_get_uint(tags, GST_TAG_BITRATE, &bitrate)) {
        info.bitrate = bitrate;
    }

    gst_tag_list_unref(tags);
    emit tagFound(info);
}
