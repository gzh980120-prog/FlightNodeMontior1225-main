#ifndef MAPOVERLAYSTYLE_H
#define MAPOVERLAYSTYLE_H

#include <QColor>
#include <Qt>

struct MapOverlayTextStyle
{
    MapOverlayTextStyle(const QColor& text = QColor(),
                        const QColor& outline = QColor(),
                        int size = 12,
                        bool isBold = false,
                        int outlinePixels = 0)
        : textColor(text),
          outlineColor(outline),
          pixelSize(size),
          bold(isBold),
          outlineWidth(outlinePixels)
    {
    }

    QColor textColor;
    QColor outlineColor;
    int pixelSize;
    bool bold;
    int outlineWidth;
};

inline MapOverlayTextStyle mapNodeIdTextStyle(bool mapMode)
{
    if(mapMode)
        return MapOverlayTextStyle(Qt::black, Qt::white, 16, true, 1);
    return MapOverlayTextStyle(QColor(200, 200, 200), QColor(), 12, false, 0);
}

inline MapOverlayTextStyle mapFlowTextStyle(bool mapMode)
{
    if(mapMode)
        return MapOverlayTextStyle(Qt::black, Qt::white, 15, true, 1);
    return MapOverlayTextStyle(QColor(200, 200, 200), QColor(), 12, false, 0);
}

struct RouteHighlightStyle
{
    RouteHighlightStyle()
        : color(0, 220, 255),
          penStyle(Qt::SolidLine),
          widthIncrement(4),
          zValue(0.0)
    {
    }

    QColor color;
    Qt::PenStyle penStyle;
    int widthIncrement;
    qreal zValue;
};

inline RouteHighlightStyle routeHighlightStyle()
{
    return RouteHighlightStyle();
}

#endif // MAPOVERLAYSTYLE_H
