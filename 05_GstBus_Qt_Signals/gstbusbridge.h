#ifndef GSTBUSBRIDGE_H
#define GSTBUSBRIDGE_H

#include <QObject>
#include <QMap>
#include <gst/gst.h>

struct GstTagInfo {
    QString title;
    QString artist;
    QString album;
    QString codec;
    qint64 bitrate = 0;
};

class GstBusBridge : public QObject
{
    Q_OBJECT
public:
    explicit GstBusBridge(GstElement *pipeline, QObject *parent = nullptr);
    ~GstBusBridge();

    void setPipeline(GstElement *pipeline);

signals:
    void eos();
    void error(const QString &message, const QString &debug);
    void warning(const QString &message);
    void stateChanged(GstState oldState, GstState newState, GstState pending);
    void buffering(int percent);
    void tagFound(const GstTagInfo &tags);
    void clockLost();
    void latencyChanged();
    void qosMessage(qint64 jitter, gdouble proportion, GstClockTimeDiff diff);

private:
    GstElement *m_pipeline = nullptr;
    guint m_watchId = 0;

    static gboolean onBusMessage(GstBus *bus, GstMessage *msg, gpointer data);
    void handleMessage(GstBus *bus, GstMessage *msg);
    void parseTags(GstMessage *msg);
};

#endif // GSTBUSBRIDGE_H
