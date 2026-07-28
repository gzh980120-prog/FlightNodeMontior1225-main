#ifndef LINKCHANNELGEOMETRY_H
#define LINKCHANNELGEOMETRY_H

#include <QLineF>
#include <QPointF>

struct LinkChannelGeometry
{
    QLineF channel1;
    QLineF channel2;
    QLineF channel3;
    QPointF center;
    QPointF normal;
};

struct LinkChannelLabelPositions
{
    QPointF channel1;
    QPointF channel2;
    QPointF channel3;
};

inline LinkChannelGeometry linkChannelGeometry(const QPointF& start,
                                               const QPointF& end,
                                               qreal channelOffset)
{
    LinkChannelGeometry result;
    result.channel1 = QLineF(start, end);
    result.channel2 = result.channel1;
    result.channel3 = result.channel1;
    result.center = (start + end) * 0.5;
    result.normal = QPointF(0, 0);

    const qreal length = result.channel2.length();
    if(length <= 0.000001)
        return result;

    result.normal = QPointF(-(end.y() - start.y()) / length,
                            (end.x() - start.x()) / length);
    const QPointF offset = result.normal * channelOffset;
    result.channel1.translate(-offset);
    result.channel3.translate(offset);
    return result;
}

inline LinkChannelLabelPositions linkChannelLabelPositions(
        const LinkChannelGeometry& geometry,
        bool channel1Visible,
        bool channel2Visible,
        bool channel3Visible,
        qreal labelDistance)
{
    LinkChannelLabelPositions result;
    result.channel1 = geometry.channel1.center();
    result.channel2 = geometry.channel2.center();
    result.channel3 = geometry.channel3.center();

    QPointF* positions[] = {
        &result.channel1,
        &result.channel2,
        &result.channel3
    };
    const bool visible[] = {
        channel1Visible,
        channel2Visible,
        channel3Visible
    };
    int activeChannels[3] = {0, 0, 0};
    int activeCount = 0;
    for(int channel = 0; channel < 3; ++channel)
    {
        if(visible[channel])
            activeChannels[activeCount++] = channel;
    }

    if(activeCount == 2)
    {
        *positions[activeChannels[0]] =
                geometry.center - geometry.normal * labelDistance;
        *positions[activeChannels[1]] =
                geometry.center + geometry.normal * labelDistance;
    }
    else if(activeCount == 3)
    {
        result.channel1 = geometry.center - geometry.normal * labelDistance;
        result.channel2 = geometry.center;
        result.channel3 = geometry.center + geometry.normal * labelDistance;
    }

    return result;
}

#endif // LINKCHANNELGEOMETRY_H
