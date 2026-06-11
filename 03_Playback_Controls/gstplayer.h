#ifndef GSTPLAYER_H
#define GSTPLAYER_H

#include <QObject>
#include <QTimer>
#include <gst/gst.h>

class GstPlayer : public QObject
{
    Q_OBJECT
public:
    explicit GstPlayer(QObject *parent = nullptr);
    ~GstPlayer();

    enum State { StoppedState, PlayingState, PausedState };
    Q_ENUM(State)

    bool load(const QString &uri);
    void play();
    void pause();
    void stop();
    void seek(qint64 positionMs);
    void setVolume(int percent);  // 0-100

    State state() const { return m_state; }
    qint64 position() const { return m_position; }
    qint64 duration() const { return m_duration; }

signals:
    void stateChanged(State state);
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);
    void error(const QString &message);

private slots:
    void onUpdatePosition();

private:
    GstElement *m_pipeline = nullptr;
    QTimer *m_positionTimer = nullptr;
    State m_state = StoppedState;
    qint64 m_position = 0;
    qint64 m_duration = 0;
    bool m_seeking = false;

    void setState(State state);
    bool createPipeline(const QString &uri);
    static gboolean onBusMessage(GstBus *bus, GstMessage *msg, gpointer data);
    void handleMessage(GstBus *bus, GstMessage *msg);
};

#endif // GSTPLAYER_H
