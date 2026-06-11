cmake_minimum_required(VERSION 3.16)
project(WeakNetworkPlayer)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Qt
set(CMAKE_PREFIX_PATH "C:/Qt/5.15.2/msvc2019_64" CACHE PATH "Qt install path")
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

# GStreamer
set(GSTREAMER_ROOT "C:/gstreamer/1.0/x86_64" CACHE PATH "GStreamer root")
find_library(GSTREAMER_LIB gstreamer-1.0 PATHS ${GSTREAMER_ROOT}/lib)
find_library(GLIB_LIB glib-2.0 PATHS ${GSTREAMER_ROOT}/lib)
find_library(GOBJECT_LIB gobject-2.0 PATHS ${GSTREAMER_ROOT}/lib)
find_library(GSTVIDEO_LIB gstvideo-1.0 PATHS ${GSTREAMER_ROOT}/lib)
find_library(GSTRTP_LIB gstrtp-1.0 PATHS ${GSTREAMER_ROOT}/lib)
find_library(GSTNET_LIB gstnet-1.0 PATHS ${GSTREAMER_ROOT}/lib)

set(SOURCES
    main.cpp
    mainwindow.cpp
    playercontroller.cpp
    networkmonitor.cpp
    statisticswidget.cpp
    ../02_Basic_Player_Widget/videowidget.cpp
)

set(HEADERS
    mainwindow.h
    playercontroller.h
    networkmonitor.h
    statisticswidget.h
    ../02_Basic_Player_Widget/videowidget.h
)

add_executable(WeakNetworkPlayer ${SOURCES} ${HEADERS})

target_include_directories(WeakNetworkPlayer PRIVATE
    ${GSTREAMER_ROOT}/include/gstreamer-1.0
    ${GSTREAMER_ROOT}/include/glib-2.0
    ${GSTREAMER_ROOT}/lib/glib-2.0/include
    ../02_Basic_Player_Widget
)

target_link_libraries(WeakNetworkPlayer PRIVATE
    Qt5::Core Qt5::Gui Qt5::Widgets
    ${GSTREAMER_LIB} ${GLIB_LIB} ${GOBJECT_LIB} ${GSTVIDEO_LIB}
    ${GSTRTP_LIB} ${GSTNET_LIB}
)
