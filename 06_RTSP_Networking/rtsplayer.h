#ifndef RTSPPLAYER_H
#define RTSPPLAYER_H

#include <QObject>
#include <QTimer>
#include <gst/gst.h>
#include <gst/rtsp/gstrtspextensions.h>

class RTSPPlayer : public QObject
{
    Q_OBJECT
public:
    explicit RTSPPlayer(QObject *parent = nullptr);
    ~RTSPPlayer();

    enum Transport { UDP, TCP };
    Q_ENUM(Transport)

    bool open(const QString &url, Transport transport = UDP);
    void play();
    void stop();
    bool isPlaying() const { return m_playing; }

    void setLatency(int ms);
    void setAutoReconnect(bool enabled);
    void setReconnectInterval(int seconds);

signals:
    void connected();
    void disconnected();
    void reconnecting(int attempt);
    void error(const QString &message);

private:
    GstElement *m_pipeline = nullptr;
    GstElement *m_rtspsrc = nullptr;
    QString m_url;
    Transport m_transport = UDP;
    bool m_playing = false;
    bool m_autoReconnect = false;
    int m_reconnectInterval = 5;
    int m_reconnectAttempt = 0;
    QTimer *m_reconnectTimer = nullptr;

    bool buildPipeline();
    void destroyPipeline();
    static gboolean onBusMessage(GstBus *bus, GstMessage *msg, gpointer data);
    void handleMessage(GstBus *bus, GstMessage *msg);
};

#endif // RTSPPLAYER_H
