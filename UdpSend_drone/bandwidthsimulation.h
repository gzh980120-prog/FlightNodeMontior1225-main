#ifndef BANDWIDTHSIMULATION_H
#define BANDWIDTHSIMULATION_H

#include <QtGlobal>

class BandwidthSimulation
{
public:
    static double randomUsagePercent(double randomUnit);
    static quint32 accumulatedBytes(quint32 bandwidthMbps, double usagePercent);
};

#endif // BANDWIDTHSIMULATION_H
