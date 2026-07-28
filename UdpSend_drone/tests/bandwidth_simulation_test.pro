QT += core
CONFIG += console c++11
CONFIG -= app_bundle

TEMPLATE = app
TARGET = bandwidth_simulation_test

INCLUDEPATH += ..

SOURCES += \
    test_bandwidth_simulation.cpp \
    ../bandwidthsimulation.cpp

HEADERS += \
    ../bandwidthsimulation.h
