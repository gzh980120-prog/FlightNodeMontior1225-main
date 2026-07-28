QT += core network sql
QT -= gui

CONFIG += c++11
CONFIG += console
CONFIG -= app_bundle
msvc:QMAKE_CXXFLAGS += /utf-8
win32-g++:QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

TEMPLATE = app
TARGET = monitorAgent

INCLUDEPATH += include
INCLUDEPATH += include/include_json

SOURCES += \
    main.cpp \
    src/appconfig.cpp \
    src/flowtableclient.cpp \
    src/manageclass.cpp \
    src/implement.cpp \
    src/monitoragent.cpp

HEADERS += \
    include/appconfig.h \
    include/flowtableclient.h \
    include/implement.h \
    include/infomanage.h \
    include/manageclass.h \
    include/monitoragent.h
