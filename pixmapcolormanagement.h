#ifndef PIXMAPMANAGEMENT_H
#define PIXMAPMANAGEMENT_H

#include <QObject>
#include <QPixmap>
#include <QColor>

//为了方便图标Image以及颜色的管理复用添加一个单件类
class PixmapColorManagement : public QObject
{
    Q_OBJECT
public:
    static PixmapColorManagement *ins();
    ~PixmapColorManagement() {;}

private:
    explicit PixmapColorManagement(QObject *parent = nullptr);

public:
    const QPixmap& getNodeIcon(int nIcon, bool bSelect);//获取节点图标
    const QPixmap& getDevIcon(int nDev, int nStatu);//获取设备图标
    const QPixmap& getJIDSIcon(QString type);//获取JIDS图标
    const QColor& getLinkColor(int nType, bool height = false);//获取链路颜色1激光，2微波，3双联路。其余都返回无效
    QString getLogoQssStr();//获取Logo图片的QssStr
    bool setLogoQssStr(QString logo);//获取Logo图片的QssStr

    const QColor& getRouteColor(int nType);

private:
    //节点
    QPixmap m_pixMainNoSel;//吊舱未选中
    QPixmap m_pixMainSeled;//吊舱选中
    QPixmap m_pixFlightNoSel;//飞机未选中
    QPixmap m_pixFlightSeled;//飞机选中
    QPixmap m_pixShipNoSel;//舰船未选中
    QPixmap m_pixShipSeled;//舰船选中
    QPixmap m_pixCarNoSel;//地面车未选中
    QPixmap m_pixCarSeled;//地面车选中
    QPixmap m_pixUavNoSel;//UAV未选中（百度地图模式）
    QPixmap m_pixUavSeled;//UAV选中（百度地图模式）

    //设备状态
    QPixmap m_pixDevRed_Cir;//红灯-圆
    QPixmap m_pixDevYellow_Cir;//黄灯-圆
    QPixmap m_pixDevGreen_Cir;//绿灯-圆
    QPixmap m_pixDevRed_Tri;//红灯-三角
    QPixmap m_pixDevYellow_Tri;//黄灯-三角
    QPixmap m_pixDevGreen_Tri;//绿灯-三角
    QPixmap m_pixDevRed_Qua;//红灯-方形
    QPixmap m_pixDevYellow_Qua;//黄灯-方形
    QPixmap m_pixDevGreen_Qua;//绿灯-方形
    QPixmap m_pixDevRed_Star;//红灯-星
    QPixmap m_pixDevYellow_Star;//黄灯-星
    QPixmap m_pixDevGreen_Star;//绿灯-星

    //JDIS小图标
    QPixmap m_pixJIDS_jjj;//歼击机
    QPixmap m_pixJIDS_hzj;//轰炸机
    QPixmap m_pixJIDS_yjj;//预警机
    QPixmap m_pixJIDS_wrj;//无人机
    QPixmap m_pixJIDS_qzj;//驱逐舰
    QPixmap m_pixJIDS_hm;//航母
    QPixmap m_pixJIDS_def;//默认图标

    //链接颜色
    QColor m_clrLL;//激光颜色
    QColor m_clrLL_h;//激光高亮颜色
    QColor m_clrMW;//微波颜色
    QColor m_clrMW_h;//微波高亮颜色
    QColor m_clrDT;//双联路颜色
    QColor m_clrDT_h;//双联路高亮颜色
    QColor m_clrDef;//无效默认颜色

    QColor m_clrRoute1;//路由推荐优先级2颜色
    QColor m_clrRoute2;//路由推荐优先级2颜色
    QColor m_clrRoute3;//路由推荐优先级3颜色

    QString m_strLogoQss;//Logo样式Qss
};

#endif // PIXMAPMANAGEMENT_H
