#ifndef MAPVIEW_H
#define MAPVIEW_H

#include <QObject>
#include <QPoint>
#include <QVariantList>
#include <QWebEngineView>

class MapView : public QWebEngineView
{
    Q_OBJECT
public:
    explicit MapView(QWidget* parent = Q_NULLPTR);

public slots:
    void handleWheelZoom(int delta, QPoint pos);
    void handleMapPan(int dx, int dy);
    void projectGeoPoints(QVariantList points);

signals:
    void mapPointsProjected(QVariantList points);
};

#endif // MAPVIEW_H
