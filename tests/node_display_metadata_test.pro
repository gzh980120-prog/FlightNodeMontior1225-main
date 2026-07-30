QT += core network

CONFIG += c++11 console
CONFIG -= app_bundle
CONFIG -= embed_manifest_exe
msvc:QMAKE_CXXFLAGS += /utf-8

TEMPLATE = app
TARGET = node_display_metadata_test

INCLUDEPATH += $$PWD/..

SOURCES += \
    $$PWD/node_display_metadata_test.cpp \
    $$PWD/../MonitorNodeInfo.cpp

HEADERS += $$PWD/../monitornodeinfo.h
