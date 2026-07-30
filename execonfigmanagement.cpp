#include "execonfigmanagement.h"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QMessageBox>

static ExeConfigManagement* g_instance = nullptr;

ExeConfigManagement* ExeConfigManagement::instance()
{
    if (!g_instance) {
        g_instance = new ExeConfigManagement;
    }
    return g_instance;
}

ExeConfigManagement::ExeConfigManagement(QObject *parent)
    : QObject(parent)
{
    loadConfig();
}

ExeConfigManagement::~ExeConfigManagement()
{
}

void ExeConfigManagement::setDefaults()
{
    m_logoType = "Base";
    m_serverType = 1;
    m_listenPort = 8082;
    m_topoShowMode = 0;
    m_layoutShowMode = 0;
    m_routeChooseIndex = 1;

#ifdef USE_WEBENGINE
    m_backgroundMode = BackgroundMode::Map;
#else
    m_backgroundMode = BackgroundMode::Image;
#endif
    m_imageBackgroundConfig.imagePath = ":/borde/image/di.png";

    m_mapBackgroundConfig.centerLongitude = 118.939123;
    m_mapBackgroundConfig.centerLatitude = 32.085956;
    m_mapBackgroundConfig.pixelX = 1118;
    m_mapBackgroundConfig.pixelY = 729;
    m_mapBackgroundConfig.scaleX = 220545.0;
    m_mapBackgroundConfig.scaleY = 255747.0;
    m_mapBackgroundConfig.htmlPath = "";

    m_lossMatrixConfig.ip = "192.200.33.1";
    m_lossMatrixConfig.port = 8080;
    m_lossMatrixConfig.path = "/loss-matrix";
    m_lossMatrixConfig.pollIntervalMs = 1000;

    m_coreLocationConfig = CoreLocationConfig();
    m_nodeRegistry = NodeRegistry();
    m_invalidNodeRegistrationCount = 0;
}

bool ExeConfigManagement::loadConfig()
{
    setDefaults();

    QString strPath =
            "D:/vsProject/code1024/FlightNodeMonitor/FlightNodeMontior1225-main/FlightNodeMontior1225-main/cfg/FlightNodemonitorCfg.cfg";
    QFile cfg(strPath);

    if (!cfg.exists()) {
        qWarning() << "Config file not found:" << strPath;
        QMessageBox::warning(nullptr, QString::fromLocal8Bit("配置警告"),
            QString::fromLocal8Bit("配置文件不存在: %1\n使用默认配置运行").arg(strPath));
        return true;
    }

    if (!cfg.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open config file:" << strPath;
        QMessageBox::warning(nullptr, QString::fromLocal8Bit("配置警告"),
            QString::fromLocal8Bit("无法打开配置文件: %1\n使用默认配置运行").arg(strPath));
        return true;
    }

    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(cfg.readAll(), &err);

    if (err.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error:" << err.errorString();
        QMessageBox::warning(nullptr, QString::fromLocal8Bit("配置警告"),
            QString::fromLocal8Bit("配置文件格式错误: %1\n使用默认配置运行").arg(err.errorString()));
        return true;
    }

    parseConfig(doc);

    qDebug() << "===== Configuration Loaded =====";
    qDebug() << "Config file:" << strPath;
    qDebug() << "LogoType:" << m_logoType;
    qDebug() << "ServerType:" << m_serverType;
    qDebug() << "ListenPort:" << m_listenPort;
    qDebug() << "TopoShowMode:" << m_topoShowMode;
    qDebug() << "LayoutShowMode:" << m_layoutShowMode;
    qDebug() << "RouteChooseIndex:" << m_routeChooseIndex;
    qDebug() << "BackgroundMode:" << (m_backgroundMode == BackgroundMode::Map ? "Map" : "Image");
    qDebug() << "MapBackground.HtmlPath:" << m_mapBackgroundConfig.htmlPath;
    qDebug() << "MapBackground.CenterLongitude:" << m_mapBackgroundConfig.centerLongitude;
    qDebug() << "MapBackground.CenterLatitude:" << m_mapBackgroundConfig.centerLatitude;
    qDebug() << "MapBackground.PixelX:" << m_mapBackgroundConfig.pixelX;
    qDebug() << "MapBackground.PixelY:" << m_mapBackgroundConfig.pixelY;
    qDebug() << "MapBackground.ScaleX:" << m_mapBackgroundConfig.scaleX;
    qDebug() << "MapBackground.ScaleY:" << m_mapBackgroundConfig.scaleY;
    qDebug() << "LossMatrix.Ip:" << m_lossMatrixConfig.ip;
    qDebug() << "LossMatrix.Port:" << m_lossMatrixConfig.port;
    qDebug() << "LossMatrix.Path:" << m_lossMatrixConfig.path;
    qDebug() << "LossMatrix.PollIntervalMs:" << m_lossMatrixConfig.pollIntervalMs;
    qDebug() << "CoreLocation.Enabled:" << m_coreLocationConfig.enabled;
    qDebug() << "CoreLocation.GrpcAddress:" << m_coreLocationConfig.grpcAddress;
    qDebug() << "CoreLocation.DllPath:" << m_coreLocationConfig.dllPath;
    qDebug() << "CoreLocation.PollIntervalMs:" << m_coreLocationConfig.pollIntervalMs;
    qDebug() << "CoreLocation.RpcTimeoutMs:" << m_coreLocationConfig.rpcTimeoutMs;
    qDebug() << "CoreLocation.OfflineTimeoutMs:" << m_coreLocationConfig.offlineTimeoutMs;
    qDebug() << "NodeRegistry.BackboneCount:" << m_nodeRegistry.backboneCount();
    qDebug() << "NodeRegistry.AccessCount:" << m_nodeRegistry.accessCount();
    qDebug() << "NodeRegistry.InvalidCount:" << m_invalidNodeRegistrationCount;
    qDebug() << "================================";

    return true;
}

void ExeConfigManagement::parseConfig(const QJsonDocument& doc)
{
    if (!doc.isObject()) return;

    QJsonObject obj = doc.object();

    const NodeRegistryParseResult registryResult =
        parseNodeRegistryConfig(obj.value(QStringLiteral("NodeRegistry")));
    m_nodeRegistry = registryResult.registry;
    m_invalidNodeRegistrationCount = registryResult.invalidCount;
    for(QStringList::const_iterator it = registryResult.errors.constBegin();
        it != registryResult.errors.constEnd(); ++it)
    {
        qWarning().noquote() << *it;
    }

    if (obj.contains("LogoType"))
        m_logoType = obj["LogoType"].toString();

    if (obj.contains("ServerType"))
        m_serverType = obj["ServerType"].toInt();

    if (obj.contains("ListenPort"))
        m_listenPort = obj["ListenPort"].toInt();

    if (obj.contains("TopoShowMode"))
        m_topoShowMode = obj["TopoShowMode"].toInt();

    if (obj.contains("LayoutShowMode"))
        m_layoutShowMode = obj["LayoutShowMode"].toInt();

    if (obj.contains("RouteChooseIndex"))
        m_routeChooseIndex = obj["RouteChooseIndex"].toInt();

    if (obj.contains("BackgroundMode")) {
        QString modeStr = obj["BackgroundMode"].toString().trimmed();
#ifdef USE_WEBENGINE
        // BackgroundMode 来自手写配置文件，大小写和首尾空格不应影响模式识别。
        if(modeStr.compare("map", Qt::CaseInsensitive) == 0)
            m_backgroundMode = BackgroundMode::Map;
        else if(modeStr.compare("image", Qt::CaseInsensitive) == 0)
            m_backgroundMode = BackgroundMode::Image;
        else
            qWarning() << "Unknown BackgroundMode:" << modeStr << "use default:"
                       << (m_backgroundMode == BackgroundMode::Map ? "Map" : "Image");
#else
        m_backgroundMode = BackgroundMode::Image;
#endif
    }

    if (obj.contains("ImageBackground")) {
        QJsonObject imageBg = obj["ImageBackground"].toObject();
        if (imageBg.contains("ImagePath"))
            m_imageBackgroundConfig.imagePath = imageBg["ImagePath"].toString();
    }

    if (obj.contains("MapBackground")) {
        QJsonObject mapBg = obj["MapBackground"].toObject();
        if (mapBg.contains("CenterLongitude"))
            m_mapBackgroundConfig.centerLongitude = mapBg["CenterLongitude"].toDouble();
        if (mapBg.contains("CenterLatitude"))
            m_mapBackgroundConfig.centerLatitude = mapBg["CenterLatitude"].toDouble();
        if (mapBg.contains("PixelX"))
            m_mapBackgroundConfig.pixelX = mapBg["PixelX"].toInt();
        if (mapBg.contains("PixelY"))
            m_mapBackgroundConfig.pixelY = mapBg["PixelY"].toInt();
        if (mapBg.contains("ScaleX"))
            m_mapBackgroundConfig.scaleX = mapBg["ScaleX"].toDouble();
        if (mapBg.contains("ScaleY"))
            m_mapBackgroundConfig.scaleY = mapBg["ScaleY"].toDouble();
        if (mapBg.contains("HtmlPath"))
            m_mapBackgroundConfig.htmlPath = mapBg["HtmlPath"].toString();
    }

    if (obj.contains("LossMatrix")) {
        QJsonObject lossMatrix = obj["LossMatrix"].toObject();
        if (lossMatrix.contains("Ip"))
            m_lossMatrixConfig.ip = lossMatrix["Ip"].toString();
        if (lossMatrix.contains("Port"))
            m_lossMatrixConfig.port = static_cast<quint16>(lossMatrix["Port"].toInt());
        if (lossMatrix.contains("Path")) {
            QString path = lossMatrix["Path"].toString().trimmed();
            if(!path.isEmpty())
                m_lossMatrixConfig.path = path.startsWith("/") ? path : "/" + path;
        }
        if (lossMatrix.contains("PollIntervalMs"))
            m_lossMatrixConfig.pollIntervalMs = lossMatrix["PollIntervalMs"].toInt();
    }

    if(obj.contains("CoreLocation") && obj["CoreLocation"].isObject())
    {
        const QJsonObject coreLocation = obj["CoreLocation"].toObject();
        if(coreLocation.contains("Enabled"))
            m_coreLocationConfig.enabled = coreLocation["Enabled"].toBool();
        if(coreLocation.contains("GrpcAddress"))
            m_coreLocationConfig.grpcAddress = coreLocation["GrpcAddress"].toString().trimmed();
        if(coreLocation.contains("DllPath"))
            m_coreLocationConfig.dllPath = coreLocation["DllPath"].toString().trimmed();
        if(coreLocation.contains("PollIntervalMs"))
            m_coreLocationConfig.pollIntervalMs = coreLocation["PollIntervalMs"].toInt();
        if(coreLocation.contains("RpcTimeoutMs"))
            m_coreLocationConfig.rpcTimeoutMs = coreLocation["RpcTimeoutMs"].toInt();
        if(coreLocation.contains("OfflineTimeoutMs"))
            m_coreLocationConfig.offlineTimeoutMs = coreLocation["OfflineTimeoutMs"].toInt();
        if(m_coreLocationConfig.enabled &&
           (m_coreLocationConfig.grpcAddress.isEmpty() ||
            m_coreLocationConfig.dllPath.isEmpty() ||
            m_coreLocationConfig.pollIntervalMs <= 0 ||
            m_coreLocationConfig.rpcTimeoutMs <= 0 ||
            m_coreLocationConfig.offlineTimeoutMs <= 0))
        {
            qWarning() << "CORE location configuration is invalid; feature disabled";
            m_coreLocationConfig.enabled = false;
        }
    }
}

int ExeConfigManagement::getTopoShowMode() const
{
    return m_topoShowMode;
}

int ExeConfigManagement::getLayoutShowMode() const
{
    return m_layoutShowMode;
}

int ExeConfigManagement::getRouteChooseIndex() const
{
    return m_routeChooseIndex;
}

QString ExeConfigManagement::getLogoType() const
{
    return m_logoType;
}

int ExeConfigManagement::getServerType() const
{
    return m_serverType;
}

quint16 ExeConfigManagement::getListenPort() const
{
    return m_listenPort;
}

ExeConfigManagement::BackgroundMode ExeConfigManagement::getBackgroundMode() const
{
    return m_backgroundMode;
}

bool ExeConfigManagement::isMapMode() const
{
    return m_backgroundMode == BackgroundMode::Map;
}

ExeConfigManagement::ImageBackgroundConfig ExeConfigManagement::getImageBackgroundConfig() const
{
    return m_imageBackgroundConfig;
}

ExeConfigManagement::MapBackgroundConfig ExeConfigManagement::getMapBackgroundConfig() const
{
    return m_mapBackgroundConfig;
}

ExeConfigManagement::LossMatrixConfig ExeConfigManagement::getLossMatrixConfig() const
{
    return m_lossMatrixConfig;
}

ExeConfigManagement::CoreLocationConfig ExeConfigManagement::getCoreLocationConfig() const
{
    return m_coreLocationConfig;
}

const NodeRegistry& ExeConfigManagement::getNodeRegistry() const
{
    return m_nodeRegistry;
}

void ExeConfigManagement::setTopoShowMode(int mode)
{
    m_topoShowMode = mode;
}

void ExeConfigManagement::setLayoutShowMode(int mode)
{
    m_layoutShowMode = mode;
}

void ExeConfigManagement::setRouteChooseIndex(int index)
{
    m_routeChooseIndex = index;
}

void ExeConfigManagement::setLogoType(const QString& type)
{
    m_logoType = type;
}
