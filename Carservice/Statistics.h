#pragma once
// ============================================================
//  Statistics: the numbers of the "Statistics" block at the end of the output file.
//
//  Center::computeStatistics() fills it, OutputWriter prints it (Member 4).
//  It is only a bag of numbers: no lists and no logic.
//
//  Filled today by computeStatistics():
//      totalTime, totalCars, avgTW, avgTS, waitServiceRatio, cancelRate, fsAvgWT, ssAvgWT, latencyReduction
//  Still to be filled by the member who writes the statistics (they stay 0 until then):
//      utilMB, utilWB, utilEB, utilDB   (bay utilization, in %)
//      rescheduleRate                   (in %)
// ============================================================
struct Statistics
{
    int    totalTime;          // total simulation time (timesteps)
    int    totalCars;          // number of cars in the input file

    double avgTW;              // average waiting time of a car (timesteps)
    double avgTS;              // average service time of a car (timesteps)
    double waitServiceRatio;   // avgTW / avgTS, in %

    double utilMB;             // bay utilization per type, in %
    double utilWB;
    double utilEB;
    double utilDB;

    double cancelRate;         // cancelled cars / all cars, in %
    double rescheduleRate;     // rescheduled cars / all cars, in %

    double fsAvgWT;            // average waiting time of the finished cars with a flexible sequence
    double ssAvgWT;            // average waiting time of the finished cars with a strict sequence
    double latencyReduction;   // how much shorter FS waits than SS, in %

    // ---- BONUS statistics (VIP cars, COMBO cars, remote cars rescued by a van) ----
    // The bonus block of the output file is written only when the input file has bonus cars.
    int    numVIP, numCombo, numRemote, numNormal;          // how many cars of each kind
    double avgTWVIP, avgTWCombo, avgTWRemote, avgTWNormal;  // their average waiting time (TW)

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
