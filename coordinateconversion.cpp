#include "coordinateconversion.h"

QPointF wgs84togcj02(double lng, double lat)
{
    double dlat = transformLat(lng - 105.0, lat - 35.0);
    double dlng = transformLng(lng - 105.0, lat - 35.0);
    double radlat = lat / 180.0 * MYPI;
    double magic = qSin(radlat);
    magic = 1 - OFFSET * magic * magic;
    double sqrtmagic = qSqrt(magic);
    dlat = (dlat * 180.0) / ((AXIS * (1 - OFFSET)) / (magic * sqrtmagic) * MYPI);
    dlng = (dlng * 180.0) / (AXIS / sqrtmagic * qCos(radlat) * MYPI);
    return QPointF(lng + dlng, lat + dlat);
}

QPointF gcj02tobd09(double lng, double lat)
{
    double z = qSqrt(lng * lng + lat * lat) + 0.00002 * qSin(lat * MYPI);
    double theta = qAtan2(lat, lng) + 0.000003 * qCos(lng * MYPI);
    return QPointF(z * qCos(theta) + 0.0065, z * qSin(theta) + 0.006);
}

QPointF wgs84tobd09(double lng, double lat)
{
    QPointF gcj = wgs84togcj02(lng, lat);
    return gcj02tobd09(gcj.x(), gcj.y());
}

double transformLat(double lng, double lat)
{
    double ret = -100.0 + 2.0 * lng + 3.0 * lat + 0.2 * lat * lat + 0.1 * lng * lat + 0.2 * qSqrt(qAbs(lng));
    ret += (20.0 * qSin(6.0 * lng * MYPI) + 20.0 * qSin(2.0 * lng * MYPI)) * 2.0 / 3.0;
    ret += (20.0 * qSin(lat * MYPI) + 40.0 * qSin(lat / 3.0 * MYPI)) * 2.0 / 3.0;
    ret += (160.0 * qSin(lat / 12.0 * MYPI) + 320 * qSin(lat * MYPI / 30.0)) * 2.0 / 3.0;
    return ret;
}

double transformLng(double lng, double lat)
{
    double ret = 300.0 + lng + 2.0 * lat + 0.1 * lng * lng + 0.1 * lng * lat + 0.1 * qSqrt(qAbs(lng));
    ret += (20.0 * qSin(6.0 * lng * MYPI) + 20.0 * qSin(2.0 * lng * MYPI)) * 2.0 / 3.0;
    ret += (20.0 * qSin(lng * MYPI) + 40.0 * qSin(lng / 3.0 * MYPI)) * 2.0 / 3.0;
    ret += (150.0 * qSin(lng / 12.0 * MYPI) + 300.0 * qSin(lng / 30.0 * MYPI)) * 2.0 / 3.0;
    return ret;
}

QPoint BD09ToPix(double lng, double lat, const ExeConfigManagement::MapBackgroundConfig& cfg)
{
    int px = cfg.pixelX + (int)((lng - cfg.centerLongitude) * cfg.scaleX);
    int py = cfg.pixelY - (int)((lat - cfg.centerLatitude) * cfg.scaleY);
    return QPoint(px, py);
}