#include "OutputWriter.h"
#include <cstdio>

bool OutputWriter::write(const char* fileName, priQueue<Car*>& cars, const Statistics& s)
{
    FILE* f = nullptr;
    if (fopen_s(&f, fileName, "w") != 0 || f == nullptr)
        return false;

    // BONUS: when the file has VIP, COMBO or remote cars, every line gets one more column, "Type"
    // (N normal, V1..V3 VIP level, C combo, R remote), and a bonus block is added at the end.
    // Without bonus cars the file is exactly the format of the document.
    bool bonus = s.hasBonusCars();

    // ---- one line per car, highest finish timestep first ----
    fprintf(f, bonus ? "FT\tCID\tPT\tVT\tTW\tTS\tState\tType\n" : "FT\tCID\tPT\tVT\tTW\tTS\tState\n");
    Car* c;
    int pri;
    while (cars.dequeue(c, pri))               // the queue serves the highest priority (= FT) first
    {
        fprintf(f, "%d\tC%d\t%d\t%d\t%d\t%d\t%c",
            c->getFT(), c->getID(), c->getPT(), c->getVT(),
            c->getTW(), c->getTS(),
            c->getStatus() == FNSH ? 'F' : 'C');
        if (bonus)
        {
            if (c->getDistance() > 0)      fprintf(f, "\tR");
            else if (c->isCombo())         fprintf(f, "\tC");
            else if (c->getVIPLevel() > 0) fprintf(f, "\tV%d", c->getVIPLevel());
            else                           fprintf(f, "\tN");
        }
        fprintf(f, "\n");
    }

    // ---- the statistics block ----
    fprintf(f, "\nStatistics\n");
    fprintf(f, "Total Simulation Time = %d | Total Cars = %d\n", s.totalTime, s.totalCars);
    fprintf(f, "Avg Waiting Time (TW) = %.1f timesteps | Avg Service Time (TS) = %.1f timesteps\n", s.avgTW, s.avgTS);
    fprintf(f, "Average Wait-to-Service Ratio: %.1f%% (Avg wait/Avg Service)\n", s.waitServiceRatio);
    fprintf(f, "Bay Utilization: MB = %.1f%%, WB = %.1f%%, EB = %.1f%%, DB = %.1f%%\n",
        s.utilMB, s.utilWB, s.utilEB, s.utilDB);
    fprintf(f, "Cancellation Rate = %.1f%% | Rescheduling Rate = %.1f%%\n", s.cancelRate, s.rescheduleRate);
    fprintf(f, "Flexible Sequence (FS) Average WT: %.1f timesteps\n", s.fsAvgWT);
    fprintf(f, "Strict Sequence (SS) Average WT: %.1f timesteps\n", s.ssAvgWT);
    fprintf(f, "-> %.1f%% latency reduction via FS\n", s.latencyReduction);

    // ---- BONUS statistics ----
    if (bonus)
    {
        fprintf(f, "\nBonus Statistics\n");
        fprintf(f, "VIP cars = %d | Avg Waiting Time (TW) = %.1f timesteps\n", s.numVIP, s.avgTWVIP);
        fprintf(f, "COMBO cars = %d | Avg Waiting Time (TW) = %.1f timesteps\n", s.numCombo, s.avgTWCombo);
        fprintf(f, "Remote cars (rescued by a van) = %d | Avg Waiting Time (TW) = %.1f timesteps\n", s.numRemote, s.avgTWRemote);
        fprintf(f, "Normal cars = %d | Avg Waiting Time (TW) = %.1f timesteps\n", s.numNormal, s.avgTWNormal);
    }

    fclose(f);
    return true;
}

bool OutputWriter::writeError(const char* fileName, const char* message)
{
    FILE* f = nullptr;
    if (fopen_s(&f, fileName, "w") != 0 || f == nullptr)
        return false;
    fprintf(f, "The simulation did not run: %s\n", message);
    fclose(f);
    return true;
}
