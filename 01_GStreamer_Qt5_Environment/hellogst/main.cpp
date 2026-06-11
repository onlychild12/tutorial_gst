#include <QApplication>
#include <QDebug>
#include <gst/gst.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 初始化 GStreamer
    gst_init(&argc, &argv);

    // 检查版本
    guint major, minor, micro, nano;
    gst_version(&major, &minor, &micro, &nano);
    qDebug() << "GStreamer version:" << major << minor << micro << nano;

    // 检查插件工厂
    GstRegistry *registry = gst_registry_get();
    GList *plugins = gst_registry_get_plugin_list(registry);
    qDebug() << "Available plugins count:" << g_list_length(plugins);
    gst_plugin_list_free(plugins);

    // 创建简单的测试管道: videotestsrc -> autovideosink
    GstElement *pipeline = gst_pipeline_new("test-pipeline");
    GstElement *src = gst_element_factory_make("videotestsrc", "src");
    GstElement *sink = gst_element_factory_make("autovideosink", "sink");

    if (!pipeline || !src || !sink) {
        qDebug() << "Failed to create elements";
        return -1;
    }

    gst_bin_add_many(GST_BIN(pipeline), src, sink, nullptr);
    gst_element_link(src, sink);

    gst_element_set_state(pipeline, GST_STATE_PLAYING);

    // 运行 3 秒后退出
    QThread::sleep(3);

    gst_element_set_state(pipeline, GST_STATE_NULL);
    gst_object_unref(pipeline);

    return 0;
}
