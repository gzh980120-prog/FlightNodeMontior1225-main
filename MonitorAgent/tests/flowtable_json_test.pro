QT += core network
CONFIG += console c++11
CONFIG -= app_bundle
msvc:QMAKE_CXXFLAGS += /utf-8
win32-g++:QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

TEMPLATE = app
TARGET = flowtable_json_test

INCLUDEPATH += ../include

SOURCES += \
    test_flowtable_json.cpp \
    ../src/flowtableclient.cpp

HEADERS += \
    ../include/flowtableclient.h
