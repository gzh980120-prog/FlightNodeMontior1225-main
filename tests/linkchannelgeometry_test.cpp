#include "graphicsviewtool/linkchannelgeometry.h"

#include <cmath>
#include <iostream>

namespace
{
bool nearlyEqual(qreal actual, qreal expected)
{
    return std::abs(actual - expected) < 0.0001;
}

bool expect(bool condition, const char* message)
{
    if(!condition)
        std::cerr << "FAIL: " << message << std::endl;
    return condition;
}
}

int main()
{
    bool ok = true;

    const LinkChannelGeometry horizontal =
        linkChannelGeometry(QPointF(0, 0), QPointF(100, 0), 10);
    ok &= expect(nearlyEqual(horizontal.channel1.p1().y(), -10)
                     && nearlyEqual(horizontal.channel1.p2().y(), -10)
                     && nearlyEqual(horizontal.channel2.p1().y(), 0)
                     && nearlyEqual(horizontal.channel3.p1().y(), 10),
                 "horizontal link channels must keep the existing vertical separation");

    const LinkChannelGeometry vertical =
        linkChannelGeometry(QPointF(0, 0), QPointF(0, 100), 10);
    ok &= expect(nearlyEqual(vertical.channel1.p1().x(), 10)
                     && nearlyEqual(vertical.channel1.p2().x(), 10)
                     && nearlyEqual(vertical.channel2.p1().x(), 0)
                     && nearlyEqual(vertical.channel3.p1().x(), -10),
                 "vertical link channels must be separated along the link normal");

    const LinkChannelLabelPositions twoLabels =
        linkChannelLabelPositions(vertical, true, true, false, 24);
    ok &= expect(nearlyEqual(twoLabels.channel1.x(), 24)
                     && nearlyEqual(twoLabels.channel2.x(), -24)
                     && nearlyEqual(twoLabels.channel1.y(), 50)
                     && nearlyEqual(twoLabels.channel2.y(), 50),
                 "two active channel labels must be placed on opposite sides");

    const LinkChannelLabelPositions threeLabels =
        linkChannelLabelPositions(horizontal, true, true, true, 24);
    ok &= expect(nearlyEqual(threeLabels.channel1.y(), -24)
                     && nearlyEqual(threeLabels.channel2.y(), 0)
                     && nearlyEqual(threeLabels.channel3.y(), 24),
                 "three active channel labels must use outer-center-outer positions");

    const LinkChannelGeometry point =
        linkChannelGeometry(QPointF(5, 7), QPointF(5, 7), 10);
    ok &= expect(point.channel1 == point.channel2 && point.channel2 == point.channel3,
                 "zero-length link must not produce an invalid normal");

    if(ok)
        std::cout << "PASS: link channel geometry" << std::endl;
    return ok ? 0 : 1;
}
