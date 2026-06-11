#include "gstplayer.h"
#include <QDebug>

GstPlayer::GstPlayer(QObject *parent) : QObject(parent)
{
    m_positionTimer = new QTimer(this);
    connect(m_positionTimer, &QTimer::timeout, this, &GstPlayer::onUpdatePosition);
}

GstPlayer::~GstPlayer()
{
    stop();
    if (m_pipeline) {
        gst_object_unref(m_pipeline);
    }
}

bool GstPlayer::createPipeline(const QString &uri)
{
    // playbin 是最常用的播放器元素
    m_pipeline = gst_element_factory_make("playbin", "player");
    if (!m_pipeline) {
        emit error("Failed to create playbin");
        return false;
    }

    g_object_set(G_OBJECT(m_pipeline), "uri", uri.toUtf8().constData(), nullptr);

    // 获取 GstBus 并添加 watch
    GstBus *bus = gst_element_get_bus(m_pipeline);
    gst_bus_add_watch(bus, onBusMessage, this);
    gst_object_unref(bus);

    return true;
}

bool GstPlayer::load(const QString &uri)
{
    stop();
    if (m_pipeline) {
        gst_object_unref(m_pipeline);
        m_pipeline = nullptr;
    }

    if (!createPipeline(uri)) {
        return false;
    }

    // 获取时长需要等待状态转换到 PAUSED
    gst_element_set_state(m_pipeline, GST_STATE_PAUSED);
    return true;
}

void GstPlayer::play()
{
    if (!m_pipeline) return;
    gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
    m_positionTimer->start(200);  // 200ms 更新一次进度
    setState(PlayingState);
}

void GstPlayer::pause()
{
    if (!m_pipeline) return;
    gst_element_set_state(m_pipeline, GST_STATE_PAUSED);
    m_positionTimer->stop();
    setState(PausedState);
}

void GstPlayer::stop()
{
    if (!m_pipeline) return;
    gst_element_set_state(m_pipeline, GST_STATE_READY);
    m_positionTimer->stop();
    setState(StoppedState);
    m_position = 0;
    emit positionChanged(0);
}

void GstPlayer::seek(qint64 positionMs)
{
    if (!m_pipeline || m_seeking) return;
    m_seeking = true;

    gint64 pos = positionMs * GST_MSECOND;
    gboolean ret = gst_element_seek_simple(
        m_pipeline, GST_FORMAT_TIME,
        (GstSeekFlags)(GST_SEEK_FLAG_FLUSH | GST_SEEK_FLAG_KEY_UNIT),
        pos
    );

    if (!ret) {
        qDebug() << "Seek failed";
    }
    m_seeking = false;
}

void GstPlayer::setVolume(int percent)
{
    if (!m_pipeline) return;
    gdouble volume = qBound(0, percent, 100) / 100.0;
    g_object_set(G_OBJECT(m_pipeline), "volume", volume, nullptr);
}

void GstPlayer::setState(State state)
{
    if (m_state != state) {
        m_state = state;
        emit stateChanged(m_state);
    }
}

void GstPlayer::onUpdatePosition()
{
    if (!m_pipeline) return;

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

gboolean GstPlayer::onBusMessage(GstBus *bus, GstMessage *msg, gpointer data)
{
    GstPlayer *self = static_cast<GstPlayer*>(data);
    self->handleMessage(bus, msg);
    return TRUE;
}

void GstPlayer::handleMessage(GstBus *, GstMessage *msg)
{
    switch (GST_MESSAGE_TYPE(msg)) {
    case GST_MESSAGE_EOS:
        qDebug() << "End of stream";
        stop();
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
    case GST_MESSAGE_STATE_CHANGED: {
        GstState oldState, newState, pendingState;
        gst_message_parse_state_changed(msg, &oldState, &newState, &pendingState);
        // 处理状态变化
        break;
    }
    default:
        break;
    }
}
