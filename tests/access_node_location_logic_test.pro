QT += core gui network

CONFIG += c++11 console
CONFIG -= app_bundle
CONFIG -= embed_manifest_exe
msvc:QMAKE_CXXFLAGS += /utf-8

TEMPLATE = app
TARGET = access_node_location_logic_test

INCLUDEPATH += $$PWD/..

SOURCES += \
    $$PWD/access_node_location_logic_test.cpp \
    $$PWD/../accessnodelocation.cpp \
    $$PWD/../MonitorNodeInfo.cpp \
    $$PWD/../noderegistry.cpp \
    $$PWD/../unknownnoderegistry.cpp

HEADERS += \
    $$PWD/../accessnodelocation.h \
    $$PWD/../noderegistry.h \
    $$PWD/../unknownnoderegistry.h
