#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H

#include <QObject>
#include <QTimer>
#include <gst/gst.h>
#include "../06_RTSP_Networking/rtsplayer.h"
#include "../07_Jitter_Buffer_Retransmit/jitterbufferdemo.h"
#include "../08_Weak_Network_Adaptive/adaptiveratemanager.h"
#include "../09_FEC_Error_Correction/fecmanager.h"

class PlayerController : public QObject
{
    Q_OBJECT
public:
    explicit PlayerController(QObject *parent = nullptr);
    ~PlayerController();

    bool openFile(const QString &filePath);
    bool openRTSP(const QString &url, bool useTCP = false);
    void play();
    void pause();
    void stop();
    void seek(qint64 positionMs);
    void setVolume(int percent);

    // 弱网处理
    void setTransport(bool useTCP);
    void setLatency(int ms);
    void enableRetransmission(bool enabled);
    void enableFEC(bool enabled);
    void enableAdaptiveBitrate(bool enabled);

    qint64 position() const;
    qint64 duration() const;

signals:
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);
    void buffering(int percent);
    void error(const QString &message);

private:
    GstElement *m_pipeline = nullptr;
    GstElement *m_rtspsrc = nullptr;
    QTimer *m_positionTimer = nullptr;
    qint64 m_position = 0;
    qint64 m_duration = 0;

    void setupPipeline();
    void destroyPipeline();
    void onBusMessage(GstMessage *msg);
    static gboolean busCallback(GstBus *bus, GstMessage *msg, gpointer data);
};

#endif // PLAYERCONTROLLER_H
