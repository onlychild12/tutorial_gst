QT += core gui widgets
CONFIG += c++14

TARGET = WeakNetworkPlayer
TEMPLATE = app

SOURCES += main.cpp \
    mainwindow.cpp \
    playercontroller.cpp \
    networkmonitor.cpp \
    statisticswidget.cpp \
    ../02_Basic_Player_Widget/videowidget.cpp

HEADERS += \
    mainwindow.h \
    playercontroller.h \
    networkmonitor.h \
    statisticswidget.h \
    ../02_Basic_Player_Widget/videowidget.h

# GStreamer
GST_ROOT = C:/gstreamer/1.0/x86_64
INCLUDEPATH += $$GST_ROOT/include/gstreamer-1.0
INCLUDEPATH += $$GST_ROOT/include/glib-2.0
INCLUDEPATH += $$GST_ROOT/lib/glib-2.0/include
INCLUDEPATH += ../02_Basic_Player_Widget

LIBS += -L$$GST_ROOT/lib
LIBS += -lgstreamer-1.0 -lglib-2.0 -lgobject-2.0 -lgstvideo-1.0 -lgstrtp-1.0 -lgstnet-1.0
