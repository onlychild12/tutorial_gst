QT += core widgets
CONFIG += c++11

TARGET = HelloGstQt
TEMPLATE = app

SOURCES += main.cpp

# GStreamer paths (adjust to your installation)
GST_ROOT = C:/gstreamer/1.0/x86_64

INCLUDEPATH += $$GST_ROOT/include/gstreamer-1.0
INCLUDEPATH += $$GST_ROOT/include/glib-2.0
INCLUDEPATH += $$GST_ROOT/lib/glib-2.0/include

LIBS += -L$$GST_ROOT/lib
LIBS += -lgstreamer-1.0 -lglib-2.0 -lgobject-2.0
