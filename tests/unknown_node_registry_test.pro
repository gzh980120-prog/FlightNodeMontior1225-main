QT += core

CONFIG += c++11 console
CONFIG -= app_bundle
CONFIG -= embed_manifest_exe
msvc:QMAKE_CXXFLAGS += /utf-8

TEMPLATE = app
TARGET = unknown_node_registry_test

INCLUDEPATH += $$PWD/..

SOURCES += \
    $$PWD/unknown_node_registry_test.cpp \
    $$PWD/../unknownnoderegistry.cpp \
    $$PWD/../noderegistry.cpp

HEADERS += \
    $$PWD/../unknownnoderegistry.h \
    $$PWD/../noderegistry.h
