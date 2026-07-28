#include "monitornodeviewdialog.h"
#include <QApplication>
#include <QCommandLineOption>
#include <QCommandLineParser>


#include "FlightNodeMonitorManagement.h"
#include "pixmapcolormanagement.h"
#include "execonfigmanagement.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setStyleSheet(
        /* 下拉框本身（当前选中项显示区域） */
        "QComboBox {"
        "   background-color: rgb(25, 43, 68);"  /* 背景色 */
        "   color: white;"                       /* 字体颜色 */
        "   border: 1px solid #3a6ea5;"          /* 边框样式 */
        "   padding: 1px 0px 1px 3px;"           /* 内边距 */
        "}"

        /* 下拉列表样式 */
        "QComboBox QAbstractItemView {"
        "   background-color: rgb(25, 43, 68);"  /* 下拉框背景色 */
        "   color: white;"                       /* 文字颜色 */
        "   border: 1px solid #3a6ea5;"          /* 边框样式 */
        "   selection-background-color: #3a6ea5;"/* 选中项背景色 */
        "   selection-color: white;"             /* 选中项文字颜色 */
        "}"

        /* 下拉箭头按钮样式 */
        "QComboBox::drop-down {"
        "   border: none;"
        "   background: transparent;"
        "}"

        /* 下拉箭头图标样式 */
        "QComboBox::down-arrow {"
        "   image: url(:/icons/down_arrow_white.png);" /* 白色箭头图标 */
        "   width: 12px;"
        "   height: 12px;"
        "}"
    );
    //初始化一些程序设置
    ExeConfigManagement* cfgMng = ExeConfigManagement::instance();

    //Logo样式
    QCommandLineOption logoType("LogoType", "Base", "LogoType");
    QCommandLineParser par;
    par.addOption(logoType);
    par.process(a);
    QString strLogo = par.value("LogoType");
    if(!strLogo.isEmpty())
    cfgMng->setLogoType(strLogo);

    //程序启动时先调用一次空基节点信息管理类的ins创建单件类
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    mng->init10StepDelayInfo();

    //设置标题Logo图标
    PixmapColorManagement::ins()->setLogoQssStr(cfgMng->getLogoType());

    monitorNodeViewDialog w;
    w.show();

    int nRet = a.exec();
    mng->Save10StepDelayInfo();
    return nRet;
}
