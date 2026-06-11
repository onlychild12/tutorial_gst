#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("WeakNetworkPlayer");
    a.setApplicationVersion("1.0.0");

    // 初始化 GStreamer
    gst_init(&argc, &argv);

    MainWindow w;
    w.show();

    int ret = a.exec();
    gst_deinit();
    return ret;
}
