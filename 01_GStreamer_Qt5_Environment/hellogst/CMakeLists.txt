cmake_minimum_required(VERSION 3.16)
project(HelloGstQt)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH "C:/Qt/5.15.2/msvc2019_64" CACHE PATH "Qt install path")

find_package(Qt5 REQUIRED COMPONENTS Core Widgets)

# GStreamer
set(GSTREAMER_ROOT "C:/gstreamer/1.0/x86_64" CACHE PATH "GStreamer root")
find_library(GSTREAMER_LIB gstreamer-1.0 PATHS ${GSTREAMER_ROOT}/lib)
find_library(GLIB_LIB glib-2.0 PATHS ${GSTREAMER_ROOT}/lib)
find_library(GOBJECT_LIB gobject-2.0 PATHS ${GSTREAMER_ROOT}/lib)

add_executable(HelloGstQt main.cpp)

target_include_directories(HelloGstQt PRIVATE
    ${GSTREAMER_ROOT}/include/gstreamer-1.0
    ${GSTREAMER_ROOT}/include/glib-2.0
    ${GSTREAMER_ROOT}/lib/glib-2.0/include
)

target_link_libraries(HelloGstQt PRIVATE
    Qt5::Core Qt5::Widgets
    ${GSTREAMER_LIB} ${GLIB_LIB} ${GOBJECT_LIB}
)
