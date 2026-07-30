QT += core gui widgets

CONFIG += c++11 console
CONFIG -= app_bundle
CONFIG -= embed_manifest_exe
msvc:QMAKE_CXXFLAGS += /utf-8

TEMPLATE = app
TARGET = core_location_config_test

INCLUDEPATH += $$PWD/..

SOURCES += \
    $$PWD/core_location_config_test.cpp \
    $$PWD/../execonfigmanagement.cpp \
    $$PWD/../noderegistry.cpp

HEADERS += \
    $$PWD/../execonfigmanagement.h \
    $$PWD/../noderegistry.h
