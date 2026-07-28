#ifndef COORDINATECONVERSION_H
#define COORDINATECONVERSION_H

#include <QPointF>
#include <QPoint>
#include <QtMath>
#include "execonfigmanagement.h"

const double MYPI = 3.1415926535897932384626;
const double AXIS = 6378245.0;
const double OFFSET = 0.00669342162296594323;

QPointF wgs84togcj02(double lng, double lat);
QPointF gcj02tobd09(double lng, double lat);
QPointF wgs84tobd09(double lng, double lat);
double transformLat(double lng, double lat);
double transformLng(double lng, double lat);
QPoint BD09ToPix(double lng, double lat, const ExeConfigManagement::MapBackgroundConfig& cfg);

#endif // COORDINATECONVERSION_H