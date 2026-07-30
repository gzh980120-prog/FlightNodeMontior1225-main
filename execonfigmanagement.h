#ifndef EXECONFIGMANAGEMENT_H
#define EXECONFIGMANAGEMENT_H

#include <QObject>
#include <QString>
#include <QByteArray>

#include "noderegistry.h"

class ExeConfigManagement : public QObject
{
    Q_OBJECT
public:
    enum class BackgroundMode {
        Image = 0,
        Map = 1
    };

    struct ImageBackgroundConfig {
        QString imagePath = ":/borde/image/di.png";
    };

    struct MapBackgroundConfig {
        double centerLongitude = 118.939123;
        double centerLatitude = 32.085956;
        int pixelX = 1118;
        int pixelY = 729;
        double scaleX = 220545.0;
        double scaleY = 255747.0;
        QString htmlPath;
    };

    struct LossMatrixConfig {
        QString ip = "192.200.33.1";
        quint16 port = 8080;
        QString path = "/loss-matrix";
        int pollIntervalMs = 1000;
    };

    struct CoreLocationConfig {
        bool enabled = false;
        QString grpcAddress = "10.174.62.101:50051";
        QString dllPath = "CoreLocationClient.dll";
        int pollIntervalMs = 100;
        int rpcTimeoutMs = 300;
        int offlineTimeoutMs = 8000;
    };

    static ExeConfigManagement* instance();
    ~ExeConfigManagement();

    int getTopoShowMode() const;
    int getLayoutShowMode() const;
    int getRouteChooseIndex() const;

    QString getLogoType() const;
    int getServerType() const;
    quint16 getListenPort() const;

    BackgroundMode getBackgroundMode() const;
    bool isMapMode() const;
    ImageBackgroundConfig getImageBackgroundConfig() const;
    MapBackgroundConfig getMapBackgroundConfig() const;
    LossMatrixConfig getLossMatrixConfig() const;
    CoreLocationConfig getCoreLocationConfig() const;
    const NodeRegistry& getNodeRegistry() const;

    void setTopoShowMode(int mode);
    void setLayoutShowMode(int mode);
    void setRouteChooseIndex(int index);
    void setLogoType(const QString& type);

    bool loadConfig();

private:
    explicit ExeConfigManagement(QObject *parent = nullptr);
    void setDefaults();
    void parseConfig(const QJsonDocument& doc);

private:
    int m_topoShowMode;
    int m_layoutShowMode;
    int m_routeChooseIndex;

    QString m_logoType;
    int m_serverType;
    quint16 m_listenPort;

    BackgroundMode m_backgroundMode;
    ImageBackgroundConfig m_imageBackgroundConfig;
    MapBackgroundConfig m_mapBackgroundConfig;
    LossMatrixConfig m_lossMatrixConfig;
    CoreLocationConfig m_coreLocationConfig;
    NodeRegistry m_nodeRegistry;
    int m_invalidNodeRegistrationCount;
};

#endif // EXECONFIGMANAGEMENT_H
