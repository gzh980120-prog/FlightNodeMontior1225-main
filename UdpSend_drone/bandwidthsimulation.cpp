#include "bandwidthsimulation.h"

#include <QtMath>

double BandwidthSimulation::randomUsagePercent(double randomUnit)
{
    return 45.0 + qBound(0.0, randomUnit, 1.0) * 30.0;
}

quint32 BandwidthSimulation::accumulatedBytes(quint32 bandwidthMbps, double usagePercent)
{
    const double boundedUsage = qBound(0.0, usagePercent, 100.0);
    const double bytes = bandwidthMbps * (boundedUsage / 100.0)
            * 1024.0 * 1024.0 * 5.0 / 8.0;
    return static_cast<quint32>(qRound64(bytes));
}
