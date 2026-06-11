#ifndef VIDEOWIDGET_H
#define VIDEOWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <gst/gst.h>
#include <gst/video/videooverlay.h>

class VideoWidget : public QWidget
{
    Q_OBJECT
public:
    explicit VideoWidget(QWidget *parent = nullptr);
    ~VideoWidget();

    bool openFile(const QString &filePath);
    void play();
    void pause();
    void stop();

signals:
    void error(const QString &message);
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);

protected:
    void showEvent(QShowEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    GstElement *m_pipeline = nullptr;
    GstElement *m_videoSink = nullptr;
    bool m_initialized = false;
    WId m_winId = 0;

    void setupPipeline(const QString &filePath);
    void setVideoOverlay();
};

#endif // VIDEOWIDGET_H
