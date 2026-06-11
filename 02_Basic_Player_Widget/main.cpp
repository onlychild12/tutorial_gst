#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFileDialog>
#include "videowidget.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    gst_init(&argc, &argv);

    QWidget window;
    QVBoxLayout *layout = new QVBoxLayout(&window);

    VideoWidget *videoWidget = new VideoWidget(&window);
    videoWidget->setMinimumSize(640, 480);
    layout->addWidget(videoWidget);

    QPushButton *btnOpen = new QPushButton("Open File");
    layout->addWidget(btnOpen);

    QObject::connect(btnOpen, &QPushButton::clicked, [&]() {
        QString file = QFileDialog::getOpenFileFile(nullptr,
            "Open Video", QString(), "Video Files (*.mp4 *.avi *.mkv *.mov)");
        if (!file.isEmpty()) {
            videoWidget->openFile(file);
            videoWidget->play();
        }
    });

    window.resize(800, 600);
    window.show();

    return a.exec();
}
