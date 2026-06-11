QT += core gui widgets
CONFIG += c++11

TARGET = VideoWidgetDemo
TEMPLATE = app

SOURCES += main.cpp videowidget.cpp
HEADERS += videowidget.h

# GStreamer
GST_ROOT = C:/gstreamer/1.0/x86_64
INCLUDEPATH += $$GST_ROOT/include/gstreamer-1.0
INCLUDEPATH += $$GST_ROOT/include/glib-2.0
INCLUDEPATH += $$GST_ROOT/lib/glib-2.0/include
INCLUDEPATH += $$GST_ROOT/include/gstreamer-1.0/gst/video

LIBS += -L$$GST_ROOT/lib
LIBS += -lgstreamer-1.0 -lglib-2.0 -lgobject-2.0 -lgstvideo-1.0
