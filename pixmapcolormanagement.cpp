#include "pixmapcolormanagement.h"

static PixmapColorManagement* g_clsIconImage = nullptr;
PixmapColorManagement *PixmapColorManagement::ins()
{
    if(g_clsIconImage == nullptr)
    {
        g_clsIconImage = new PixmapColorManagement;
    }
    return g_clsIconImage;
}

PixmapColorManagement::PixmapColorManagement(QObject *parent)
    :QObject(parent)
{
    m_pixMainNoSel = QPixmap(":/borde/image/cang_weiXuanZhong.png");//吊舱未选中
    m_pixMainSeled = QPixmap(":/borde/image/cang_xuanZhong.png");//吊舱选中
    m_pixFlightNoSel = QPixmap(":/borde/image/feiJI.png");//飞机未选中
    m_pixFlightSeled = QPixmap(":/borde/image/feiJi_hong.png");//飞机选中
    m_pixShipNoSel = QPixmap(":/borde/image/chuan.png");//舰船未选中
    m_pixShipSeled = QPixmap(":/borde/image/chuan_hong.png");//舰船选中
    m_pixCarNoSel = QPixmap(":/borde/image/diMianChe_weiXuanZhong.png");//舰船未选中
    m_pixCarSeled = QPixmap(":/borde/image/diMianChe_xuanZhong.png");//舰船选中
    m_pixUavNoSel = QPixmap(":/borde/image/uav_weiXuanZhong.png");//UAV未选中（百度地图模式）
    m_pixUavSeled = QPixmap(":/borde/image/uav_xuanZhong.png");//UAV选中（百度地图模式）

    m_pixDevRed_Cir = QPixmap(":/borde/image/hongSe.png");//红灯
    m_pixDevYellow_Cir = QPixmap(":/borde/image/chengSe.png");//黄灯
    m_pixDevGreen_Cir = QPixmap(":/borde/image/lvSe.png");//绿灯
    m_pixDevRed_Tri = QPixmap(":/borde/image/PLAY.png");//红三角
    m_pixDevYellow_Tri = QPixmap(":/borde/image/PLAY kaobei 2.png");//黄三角
    m_pixDevGreen_Tri = QPixmap(":/borde/image/PLAY kaobei.png");//绿三角
    m_pixDevRed_Qua = QPixmap(":/borde/image/yuanJiaoJuXing1.png");//红方形
    m_pixDevYellow_Qua = QPixmap(":/borde/image/yuanJiaoJuXing1kaoBei2.png");//黄方形
    m_pixDevGreen_Qua = QPixmap(":/borde/image/yuanJiaoJuXing1kaoBei.png");//绿方形
    m_pixDevRed_Star = QPixmap(":/borde/image/xingZhuang517.png");//红星
    m_pixDevYellow_Star = QPixmap(":/borde/image//xingZhuang517kaoBei2.png");//黄星
    m_pixDevGreen_Star = QPixmap(":/borde/image//xingZhuang517kaoBei.png");//绿星

    m_pixJIDS_jjj = QPixmap(":/borde/image/jjj.png");
    m_pixJIDS_yjj = QPixmap(":/borde/image/yjj.png");
    m_pixJIDS_wrj = QPixmap(":/borde/image/wrj.png");
    m_pixJIDS_hzj = QPixmap(":/borde/image/hzj.png");
    m_pixJIDS_qzj = QPixmap(":/borde/image/qzj.png");
    m_pixJIDS_hm = QPixmap(":/borde/image/hm.png");
    m_pixJIDS_def = QPixmap(":/borde/image/def.png");

    m_clrLL = QColor(50, 215, 85, 200);
    m_clrLL_h = QColor(113, 243, 85, 255);
    m_clrMW = QColor(215, 12, 48, 200);
    m_clrMW_h = QColor(255, 80, 48, 255);
    m_clrDT = QColor(244, 186, 70, 200);
    m_clrDT_h = QColor(255, 220, 70, 255);
    m_clrDef = QColor(100, 100, 100, 255);

    m_clrRoute1 = QColor(113, 243, 85, 255);
    m_clrRoute2 = QColor(76, 175, 80, 255);
    m_clrRoute3 = QColor(27, 94, 32, 255);

    m_strLogoQss = "QWidget{border-image: url(:/borde/image/zu1696.png);}";
}

const QPixmap &PixmapColorManagement::getNodeIcon(int nIcon, bool bSelect)
{
    if(bSelect)
    {
        switch (nIcon) {
        case 1:
            return m_pixFlightSeled;
        case 2:
            return m_pixShipSeled;
        case 3:
            return m_pixCarSeled;
        case 4:
            return m_pixJIDS_hm;
        case 5:
            return m_pixJIDS_jjj;
        case 6:
            return m_pixJIDS_qzj;
        case 7:
            return m_pixJIDS_wrj;
        case 8:
            return m_pixJIDS_hzj;
        case 9:
            return m_pixUavSeled;
        case 10:
            return m_pixJIDS_yjj;
        case 0:
        default:
            return m_pixMainSeled;
        }
    }
    else
    {
        switch (nIcon) {
        case 1:
            return m_pixFlightNoSel;
        case 2:
            return m_pixShipNoSel;
        case 3:
            return m_pixCarNoSel;
        case 4:
            return m_pixJIDS_hm;
        case 5:
            return m_pixJIDS_jjj;
        case 6:
            return m_pixJIDS_qzj;
        case 7:
            return m_pixJIDS_wrj;
        case 8:
            return m_pixJIDS_hzj;
        case 9:
            return m_pixUavNoSel;
        case 10:
            return m_pixJIDS_yjj;
        case 0:
        default:
            return m_pixMainNoSel;
        }
    }
}

const QPixmap &PixmapColorManagement::getDevIcon(int nDev, int nStatu)
{
    switch (nDev)
    {
    case 1:
    {
        switch (nStatu)
        {
        case 1:
            return m_pixDevGreen_Tri;
        case 2:
            return m_pixDevYellow_Tri;
        case 0:
        default:
            return m_pixDevRed_Tri;
        }
    }
    case 2:
    {
        switch (nStatu)
        {
        case 1:
            return m_pixDevGreen_Qua;
        case 2:
            return m_pixDevYellow_Qua;
        case 0:
        default:
            return m_pixDevRed_Qua;
        }
    }
    case 3:
    {
        switch (nStatu)
        {
        case 1:
            return m_pixDevGreen_Star;
        case 2:
            return m_pixDevYellow_Star;
        case 0:
        default:
            return m_pixDevRed_Star;
        }
    }
    case 0:
    default:
    {
        switch (nStatu)
        {
        case 1:
            return m_pixDevGreen_Cir;
        case 2:
            return m_pixDevYellow_Cir;
        case 0:
        default:
            return m_pixDevRed_Cir;
        }
    }
    }
}

const QPixmap &PixmapColorManagement::getJIDSIcon(QString type)
{
    if(type.compare("驱逐舰") == 0)
        return m_pixJIDS_qzj;
    else if(type.compare("航母") == 0)
        return m_pixJIDS_hm;
    else if(type.compare("无人机") == 0)
        return m_pixJIDS_wrj;
    else if(type.compare("歼击机") == 0)
        return m_pixJIDS_jjj;
    else if(type.compare("预警机") == 0)
        return m_pixJIDS_yjj;
    else if(type.compare("轰炸机") == 0)
        return m_pixJIDS_hzj;
    else
        return m_pixJIDS_def;
}

const QColor &PixmapColorManagement::getLinkColor(int nType, bool height)
{
    if(height)
    {
        switch (nType)
        {
        case 1:
            return m_clrLL_h;
        case 2:
            return m_clrMW_h;
        case 3:
            return m_clrDT_h;
        default:
            break;
        }
    }
    else
    {
        switch (nType)
        {
        case 1:
            return m_clrLL;
        case 2:
            return m_clrMW;
        case 3:
            return m_clrDT;
        default:
            break;
        }
    }
    return m_clrDef;
}

QString PixmapColorManagement::getLogoQssStr()
{
    return m_strLogoQss;
}

bool PixmapColorManagement::setLogoQssStr(QString logo)
{
    if(logo.compare("Base") == 0)
    {
        m_strLogoQss = "QWidget{border-image: url(:/borde/image/zu1696.png);}";
        return true;
    }
    else if(logo.compare("052D") == 0)
    {
        m_strLogoQss = "QWidget{border-image: url(:/borde/image/Logo_052D.png);}";
        return true;
    }
    else if(logo.compare("Car") == 0)
    {
        m_strLogoQss = "QWidget{border-image: url(:/borde/image/Logo_Car.png);}";
        return true;
    }
    return false;
}

const QColor &PixmapColorManagement::getRouteColor(int nType)
{
    // 未识别的路由优先级统一返回默认色，避免引用返回路径不完整。
    switch (nType)
    {
    case 1:
        return m_clrRoute1;
    case 2:
        return m_clrRoute2;
    case 3:
        return m_clrRoute3;
    default:
        break;
    }
    return m_clrDef;
}
