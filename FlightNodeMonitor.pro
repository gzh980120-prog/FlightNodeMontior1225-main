#-------------------------------------------------
#
# Project created by QtCreator 2023-04-13T13:48:24
#
#-------------------------------------------------

QT       += core gui network concurrent

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets printsupport

win32-msvc* {
    QT += webenginewidgets
    DEFINES += USE_WEBENGINE
}

TARGET = FlightNodeMonitor
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
    accessnodelocation.cpp \
    noderegistry.cpp \
    unknownnoderegistry.cpp \
    cnetserver.cpp \
    graphicsviewtool/cgraphicsitem.cpp \
    graphicsviewtool/cgraphicsviewforallnode.cpp \
    graphicsviewtool/viewforallnode/viewlinkkey.cpp \
    pixmapcolormanagement.cpp \
    qcustomplot/delayshowcustomplot.cpp \
    qcustomplot/qcustomplot.cpp \
    cflightnodeupdatethread.cpp \
    FlightNodeMonitorManagement.cpp \
    lossmatrixclient.cpp \
    main.cpp \
    secondarydialog/monitornodeview/monitornodeview_delay_node.cpp \
    secondarydialog/monitornodeview/monitornodeview_iperf_node.cpp \
    secondarydialog/monitornodeview/monitornodeview_jids.cpp \
    secondarydialog/monitornodeview/monitornodeview_jids_hud.cpp \
    secondarydialog/monitornodeview/monitornodeview_nettest_init.cpp \
    secondarydialog/mousehoverdialog.cpp \
    secondarydialog/routecheckdlg.cpp \
    secondarydialog/networkbandwidthusagedialog.cpp \
    secondarydialog/nodeflowtabledialog.cpp \
    secondarydialog/flightnodeinitdialog.cpp \
    MonitorNodeInfo.cpp \
    execonfigmanagement.cpp \
    monitornodeviewdialog.cpp \
    graphicsviewtool/viewforallnode/viewtopmenu.cpp \
    graphicsviewtool/viewforallnode/viewhover.cpp \
    graphicsviewtool/viewforallnode/viewmainmenu.cpp \
    graphicsviewtool/viewforallnode/viewwarninglogshow.cpp \
    secondarydialog/monitornodeview/monitornodeview_detailed.cpp \
    secondarydialog/monitornodeview/monitornodeview_detailed_node.cpp \
    secondarydialog/monitornodeview/monitornodeview_detailedfornode.cpp \
    secondarydialog/monitornodeview/monitornodeview_llplan.cpp \
    secondarydialog/monitornodeview/monitornodeview_llplan_link.cpp \
    secondarydialog/monitornodeview/monitornodeview_interfere_main.cpp \
    secondarydialog/monitornodeview/monitornodeview_interfere_link.cpp \
    secondarydialog/monitornodeview/monitornodeview_interfere_devrice.cpp \
    secondarydialog/monitornodeview/monitornodeview_interfere_route.cpp \
    coordinateconversion.cpp


HEADERS += \
    accessnodelocation.h \
    noderegistry.h \
    unknownnoderegistry.h \
    cnetserver.h \
    graphicsviewtool/cgraphicsitem.h \
    graphicsviewtool/linkchannelgeometry.h \
    graphicsviewtool/cgraphicsviewforallnode.h \
    graphicsviewtool/mapoverlaystyle.h \
    graphicsviewtool/viewforallnode/viewlinkkey.h \
    pixmapcolormanagement.h \
    qcustomplot/delayshowcustomplot.h \
    qcustomplot/qcustomplot.h \
    cflightnodeupdatethread.h \
    FlightNodeMonitorManagement.h \
    lossmatrixclient.h \
    secondarydialog/monitornodeview/monitornodeview_delay_node.h \
    secondarydialog/monitornodeview/monitornodeview_iperf_node.h \
    secondarydialog/monitornodeview/monitornodeview_jids.h \
    secondarydialog/monitornodeview/monitornodeview_jids_hud.h \
    secondarydialog/monitornodeview/monitornodeview_nettest_init.h \
    secondarydialog/mousehoverdialog.h \
    secondarydialog/routecheckdlg.h \
    secondarydialog/networkbandwidthusagedialog.h \
    secondarydialog/nodeflowtabledialog.h \
    secondarydialog/flightnodeinitdialog.h \
    MonitorNodeInfo.h \
    execonfigmanagement.h \
    monitornodeviewdialog.h \
    graphicsviewtool/viewforallnode/viewtopmenu.h \
    graphicsviewtool/viewforallnode/viewhover.h \
    graphicsviewtool/viewforallnode/viewmainmenu.h \
    graphicsviewtool/viewforallnode/viewwarninglogshow.h \
    secondarydialog/monitornodeview/monitornodeview_detailed.h \
    secondarydialog/monitornodeview/monitornodeview_detailed_node.h \
    secondarydialog/monitornodeview/monitornodeview_detailedfornode.h \
    secondarydialog/monitornodeview/monitornodeview_llplan.h \
    secondarydialog/monitornodeview/monitornodeview_llplan_link.h \
    secondarydialog/monitornodeview/monitornodeview_interfere_main.h \
    secondarydialog/monitornodeview/monitornodeview_interfere_link.h \
    secondarydialog/monitornodeview/monitornodeview_interfere_devrice.h \
    secondarydialog/monitornodeview/monitornodeview_interfere_route.h \
    coordinateconversion.h


FORMS += \
    graphicsviewtool/viewforallnode/viewlinkkey.ui \
    secondarydialog/monitornodeview/monitornodeview_delay_node.ui \
    secondarydialog/monitornodeview/monitornodeview_iperf_node.ui \
    secondarydialog/monitornodeview/monitornodeview_jids.ui \
    secondarydialog/monitornodeview/monitornodeview_jids_hud.ui \
    secondarydialog/monitornodeview/monitornodeview_nettest_init.ui \
    secondarydialog/mousehoverdialog.ui \
    secondarydialog/routecheckdlg.ui \
    secondarydialog/flightnodeinitdialog.ui \
    monitornodeviewdialog.ui \
    graphicsviewtool/viewforallnode/viewtopmenu.ui \
    graphicsviewtool/viewforallnode/viewhover.ui \
    graphicsviewtool/viewforallnode/viewmainmenu.ui \
    graphicsviewtool/viewforallnode/viewwarninglogshow.ui \
    secondarydialog/monitornodeview/monitornodeview_detailed.ui \
    secondarydialog/monitornodeview/monitornodeview_detailed_node.ui \
    secondarydialog/monitornodeview/monitornodeview_detailedfornode.ui \
    secondarydialog/monitornodeview/monitornodeview_llplan.ui \
    secondarydialog/monitornodeview/monitornodeview_llplan_link.ui \
    secondarydialog/monitornodeview/monitornodeview_interfere_main.ui \
    secondarydialog/monitornodeview/monitornodeview_interfere_link.ui \
    secondarydialog/monitornodeview/monitornodeview_interfere_devrice.ui \
    secondarydialog/monitornodeview/monitornodeview_interfere_route.ui


RESOURCES += \
    flightnodemonitor.qrc

INCLUDEPATH += \
        ../SJFWDL/SJFWDL_0.7.24.0_phytium_YHKylinV10GFB/SJFWDL/SJFWKH/include

# MSVC UTF-8 encoding support
msvc {
    QMAKE_CXXFLAGS += /utf-8
    QMAKE_CFLAGS += /utf-8
}

# WebEngine (MapView) - Windows MSVC only
win32-msvc* {
    SOURCES += graphicsviewtool/mapview.cpp
    HEADERS += graphicsviewtool/mapview.h
}
