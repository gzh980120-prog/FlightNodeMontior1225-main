QT += core

CONFIG += c++11 console
CONFIG -= app_bundle
CONFIG -= embed_manifest_exe
msvc:QMAKE_CXXFLAGS += /utf-8

TEMPLATE = app
TARGET = node_registry_config_test

INCLUDEPATH += $$PWD/..

SOURCES += \
    $$PWD/node_registry_config_test.cpp \
    $$PWD/../noderegistry.cpp

HEADERS += $$PWD/../noderegistry.h
