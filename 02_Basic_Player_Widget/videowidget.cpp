#include "videowidget.h"
#include <QDebug>
#include <QResizeEvent>

VideoWidget::VideoWidget(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_NativeWindow);
    setAttribute(Qt::WA_PaintOnScreen);
    setAttribute(Qt::WA_NoSystemBackground);
    setAutoFillBackground(false);
    setMinimumSize(320, 240);
}

VideoWidget::~VideoWidget()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_NULL);
        gst_object_unref(m_pipeline);
    }
}

void VideoWidget::setupPipeline(const QString &filePath)
{
    // 创建管道: filesrc -> decodebin -> videoconvert -> d3dvideosink
    m_pipeline = gst_pipeline_new("video-player");
    GstElement *source = gst_element_factory_make("filesrc", "source");
    GstElement *decoder = gst_element_factory_make("decodebin", "decoder");
    GstElement *convert = gst_element_factory_make("videoconvert", "convert");
    m_videoSink = gst_element_factory_make("d3dvideosink", "sink");

    if (!m_pipeline || !source || !decoder || !convert || !m_videoSink) {
        emit error("Failed to create GStreamer elements");
        return;
    }

    g_object_set(G_OBJECT(source), "location", filePath.toUtf8().constData(), nullptr);

    gst_bin_add_many(GST_BIN(m_pipeline), source, decoder, convert, m_videoSink, nullptr);
    gst_element_link(source, decoder);
    gst_element_link(convert, m_videoSink);

    // decodebin 的 pad-added 信号处理
    g_signal_connect(decoder, "pad-added", G_CALLBACK(+[](GstElement *, GstPad *pad, gpointer data) {
        GstElement *conv = static_cast<GstElement*>(data);
        GstPad *sinkPad = gst_element_get_static_pad(conv, "sink");
        if (!gst_pad_is_linked(sinkPad)) {
            gst_pad_link(pad, sinkPad);
        }
        gst_object_unref(sinkPad);
    }), convert);
}

bool VideoWidget::openFile(const QString &filePath)
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_NULL);
        gst_object_unref(m_pipeline);
        m_pipeline = nullptr;
    }
    setupPipeline(filePath);
    return true;
}

void VideoWidget::play()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
    }
}

void VideoWidget::pause()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_PAUSED);
    }
}

void VideoWidget::stop()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_READY);
    }
}

void VideoWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    setVideoOverlay();
}

void VideoWidget::setVideoOverlay()
{
    if (m_initialized || !m_videoSink) return;

    WId id = winId();
    if (id == m_winId) return;
    m_winId = id;

    // 设置视频覆盖窗口
    gst_video_overlay_set_window_handle(
        GST_VIDEO_OVERLAY(m_videoSink),
        reinterpret_cast<guintptr>(m_winId)
    );

    m_initialized = true;
}

void VideoWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (m_videoSink && GST_IS_VIDEO_OVERLAY(m_videoSink)) {
        gst_video_overlay_expose(GST_VIDEO_OVERLAY(m_videoSink));
    }
}

void VideoWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    // 视频由 GStreamer 直接渲染，不需要 Qt 绘制
}
