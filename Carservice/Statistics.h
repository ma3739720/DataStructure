#pragma once
struct Statistics
{
    int    totalTime;
    int    totalCars;

    double avgTW;
    double avgTS;
    double waitServiceRatio;

    double utilMB;
    double utilWB;
    double utilEB;
    double utilDB;

    double cancelRate;
    double rescheduleRate;

    double fsAvgWT;
    double ssAvgWT;
    double latencyReduction;

    int    numVIP, numCombo, numRemote, numNormal;
    double avgTWVIP, avgTWCombo, avgTWRemote, avgTWNormal;

    Statistics()
        : totalTime(0), totalCars(0),
          avgTW(0), avgTS(0), waitServiceRatio(0),
          utilMB(0), utilWB(0), utilEB(0), utilDB(0),
          cancelRate(0), rescheduleRate(0),
          fsAvgWT(0), ssAvgWT(0), latencyReduction(0),
          numVIP(0), numCombo(0), numRemote(0), numNormal(0),
          avgTWVIP(0), avgTWCombo(0), avgTWRemote(0), avgTWNormal(0)
    {
    }

    bool hasBonusCars() const { return numVIP + numCombo + numRemote > 0; }
};
