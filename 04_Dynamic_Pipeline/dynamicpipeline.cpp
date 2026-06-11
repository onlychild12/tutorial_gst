#include "dynamicpipeline.h"
#include <QDebug>

DynamicPipeline::DynamicPipeline(QObject *parent) : QObject(parent) {}

DynamicPipeline::~DynamicPipeline()
{
    if (m_pipeline) {
        gst_element_set_state(m_pipeline, GST_STATE_NULL);
        gst_object_unref(m_pipeline);
    }
}

bool DynamicPipeline::createPipeline()
{
    m_pipeline = gst_pipeline_new("dynamic-pipeline");
    m_source = gst_element_factory_make("uridecodebin", "source");
    m_convert = gst_element_factory_make("videoconvert", "convert");
    m_sink = gst_element_factory_make("d3dvideosink", "sink");

    if (!m_pipeline || !m_source || !m_convert || !m_sink) {
        emit error("Failed to create elements");
        return false;
    }

    gst_bin_add_many(GST_BIN(m_pipeline), m_source, m_convert, m_sink, nullptr);

    // 连接 uridecodebin 的 pad-added 信号
    g_signal_connect(m_source, "pad-added",
        G_CALLBACK(+[](GstElement *, GstPad *pad, gpointer data) {
            DynamicPipeline *self = static_cast<DynamicPipeline*>(data);
            GstPad *sinkPad = gst_element_get_static_pad(self->m_convert, "sink");
            if (!gst_pad_is_linked(sinkPad)) {
                GstPadLinkReturn ret = gst_pad_link(pad, sinkPad);
                if (ret != GST_PAD_LINK_OK) {
                    qDebug() << "Pad link failed";
                }
            }
            gst_object_unref(sinkPad);
        }), this);

    // uridecodebin -> videoconvert -> sink
    gst_element_link(m_convert, m_sink);

    return true;
}

bool DynamicPipeline::switchSource(const QString &uri)
{
    if (!m_pipeline) return false;

    // 暂停管道
    gst_element_set_state(m_pipeline, GST_STATE_PAUSED);

    // 设置新的 URI
    g_object_set(G_OBJECT(m_source), "uri", uri.toUtf8().constData(), nullptr);

    // 恢复到 PLAYING（如果之前是 PLAYING）
    gst_element_set_state(m_pipeline, GST_STATE_PLAYING);

    emit sourceSwitched(uri);
    return true;
}

bool DynamicPipeline::addFilter(const QString &filterName)
{
    if (!m_pipeline || m_filter) return false;

    gst_element_set_state(m_pipeline, GST_STATE_PAUSED);

    m_filter = gst_element_factory_make(filterName.toUtf8().constData(), "filter");
    if (!m_filter) {
        emit error("Failed to create filter: " + filterName);
        return false;
    }

    // 在 convert 和 sink 之间插入 filter
    gst_element_unlink(m_convert, m_sink);
    gst_bin_add(GST_BIN(m_pipeline), m_filter);
    gst_element_link_many(m_convert, m_filter, m_sink, nullptr);

    gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
    emit filterAdded(filterName);
    return true;
}

bool DynamicPipeline::removeFilter(const QString &filterName)
{
    Q_UNUSED(filterName)
    if (!m_pipeline || !m_filter) return false;

    gst_element_set_state(m_pipeline, GST_STATE_PAUSED);

    // 断开并移除 filter
    gst_element_unlink(m_convert, m_filter);
    gst_element_unlink(m_filter, m_sink);
    gst_bin_remove(GST_BIN(m_pipeline), m_filter);
    m_filter = nullptr;

    // 重新链接
    gst_element_link(m_convert, m_sink);

    gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
    emit filterRemoved(filterName);
    return true;
}

void DynamicPipeline::play()
{
    if (m_pipeline) gst_element_set_state(m_pipeline, GST_STATE_PLAYING);
}

void DynamicPipeline::stop()
{
    if (m_pipeline) gst_element_set_state(m_pipeline, GST_STATE_NULL);
}
