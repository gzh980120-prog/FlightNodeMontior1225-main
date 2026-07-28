#include "bandwidthsimulation.h"

#include <QtGlobal>
#include <cstdio>

static bool fuzzyEqual(double first, double second)
{
    return qAbs(first - second) < 0.001;
}

static int fail(const char* message)
{
    std::printf("FAIL: %s\n", message);
    return 1;
}

int main()
{
    if(BandwidthSimulation::accumulatedBytes(1000, 45.0) != 294912000U)
        return fail("45 percent of 1000Mbps should convert to 294912000 bytes");
    if(BandwidthSimulation::accumulatedBytes(1000, 60.0) != 393216000U)
        return fail("60 percent of 1000Mbps should convert to 393216000 bytes");
    if(BandwidthSimulation::accumulatedBytes(1000, 75.0) != 491520000U)
        return fail("75 percent of 1000Mbps should convert to 491520000 bytes");

    if(!fuzzyEqual(BandwidthSimulation::randomUsagePercent(0.0), 45.0))
        return fail("random unit 0 should map to 45 percent");
    if(!fuzzyEqual(BandwidthSimulation::randomUsagePercent(0.5), 60.0))
        return fail("random unit 0.5 should map to 60 percent");
    if(!fuzzyEqual(BandwidthSimulation::randomUsagePercent(1.0), 75.0))
        return fail("random unit 1 should map to 75 percent");
    if(!fuzzyEqual(BandwidthSimulation::randomUsagePercent(-1.0), 45.0))
        return fail("random unit below zero should be clamped");
    if(!fuzzyEqual(BandwidthSimulation::randomUsagePercent(2.0), 75.0))
        return fail("random unit above one should be clamped");

    std::printf("PASS\n");
    return 0;
}
