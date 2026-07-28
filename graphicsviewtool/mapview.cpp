#include "mapview.h"
#include <QJsonDocument>
#include <QPointer>
#include <QWebEngineSettings>

MapView::MapView(QWidget *parent) : QWebEngineView(parent)
{

}

void MapView::handleWheelZoom(int delta, QPoint pos)
{
    bool zoomIn = (delta > 0);
    QString js = QString(
        "(function(){"
        "var m=(typeof map!=='undefined')?map:window.map;"
        "if(!m){return;}"
        "var px=%1,py=%2;"
        "var Pixel=(typeof BMap!=='undefined'&&BMap.Pixel)?BMap.Pixel:"
        "((typeof BMapGL!=='undefined'&&BMapGL.Pixel)?BMapGL.Pixel:null);"
        "var anchor=null;"
        "try{if(Pixel&&m.pixelToPoint){anchor=m.pixelToPoint(new Pixel(px,py));}}catch(e){}"
        "m.setZoom(m.getZoom()%3 1);"
        "if(anchor&&m.pointToPixel&&m.panBy){"
        "setTimeout(function(){try{var p=m.pointToPixel(anchor);m.panBy(px-p.x,py-p.y,{noAnimation:true});}catch(e){}},0);"
        "}"
        "})();")
                    .arg(pos.x())
                    .arg(pos.y())
                    .arg(zoomIn ? "+" : "-");
    page()->runJavaScript(js);
}

void MapView::handleMapPan(int dx, int dy)
{
    QString js = QString(
        "(function(){"
        "var m=(typeof map!=='undefined')?map:window.map;"
        "if(m&&m.panBy){m.panBy(%1,%2,{noAnimation:true});}"
        "})();")
                    .arg(dx)
                    .arg(dy);
    page()->runJavaScript(js);
}

void MapView::projectGeoPoints(QVariantList points)
{
    QString json = QString::fromUtf8(QJsonDocument::fromVariant(points).toJson(QJsonDocument::Compact));
    QString js = QString(
        "(function(){"
        "var input=%1;"
        "var result=[];"
        "var m=(typeof map!=='undefined')?map:window.map;"
        "if(!m){return result;}"
        "var Point=(typeof BMap!=='undefined'&&BMap.Point)?BMap.Point:"
        "((typeof BMapGL!=='undefined'&&BMapGL.Point)?BMapGL.Point:null);"
        "if(!Point){return result;}"
        "for(var i=0;i<input.length;i++){"
        "try{"
        "var geo=new Point(input[i].lng,input[i].lat);"
        "var pixel=null;"
        "if(m.pointToPixel){pixel=m.pointToPixel(geo);}"
        "else if(m.pointToOverlayPixel){pixel=m.pointToOverlayPixel(geo);}"
        "if(pixel){result.push({id:input[i].id,x:pixel.x,y:pixel.y});}"
        "}catch(e){}"
        "}"
        "return result;"
        "})();")
                    .arg(json);

    QPointer<MapView> that(this);
    page()->runJavaScript(js, [that](const QVariant& value) {
        if(that)
            emit that->mapPointsProjected(value.toList());
    });
}
