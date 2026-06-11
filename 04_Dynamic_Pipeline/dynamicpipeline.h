#ifndef DYNAMICPIPELINE_H
#define DYNAMICPIPELINE_H

#include <QObject>
#include <gst/gst.h>

class DynamicPipeline : public QObject
{
    Q_OBJECT
public:
    explicit DynamicPipeline(QObject *parent = nullptr);
    ~DynamicPipeline();

    bool createPipeline();
    bool switchSource(const QString &uri);  // 支持 file:// 和 rtsp://
    bool addFilter(const QString &filterName);  // 如 videoflip, videobox
    bool removeFilter(const QString &filterName);
    void play();
    void stop();

    GstElement* pipeline() const { return m_pipeline; }

signals:
    void sourceSwitched(const QString &newUri);
    void filterAdded(const QString &name);
    void filterRemoved(const QString &name);
    void error(const QString &message);

private:
    GstElement *m_pipeline = nullptr;
    GstElement *m_source = nullptr;
    GstElement *m_tee = nullptr;
    GstElement *m_convert = nullptr;
    GstElement *m_sink = nullptr;
    GstElement *m_filter = nullptr;

    bool linkElements();
    void unlinkAndRemove(GstElement *element);
};

#endif // DYNAMICPIPELINE_H
