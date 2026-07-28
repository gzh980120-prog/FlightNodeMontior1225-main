QT += core
CONFIG += console c++11
CONFIG -= app_bundle
msvc:QMAKE_CXXFLAGS += /utf-8
win32-g++:QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

TEMPLATE = app
TARGET = appconfig_test

INCLUDEPATH += ../include

SOURCES += \
    test_appconfig.cpp \
    ../src/appconfig.cpp

HEADERS += \
    ../include/appconfig.h
