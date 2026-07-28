QT += core network
QT -= gui

CONFIG += c++11 console
CONFIG -= app_bundle
CONFIG -= embed_manifest_exe
msvc:QMAKE_CXXFLAGS += /utf-8

TEMPLATE = app
TARGET = ground_20mac_protocol_test

INCLUDEPATH += ..

SOURCES += \
    ground_20mac_protocol_test.cpp \
    ../monitornodeinfo.cpp

HEADERS += ../monitornodeinfo.h
