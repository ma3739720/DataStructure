#pragma once
// ============================================================
//  OutputWriter (Member 4)
//
//  Writes the output file (a separate class: the UI class does not write files).
//
//  FILE FORMAT (as in the "Output File Specification & Statistics" page):
//      FT  CID  PT  VT  TW  TS  State        one line per car, sorted DESCENDING by finish timestep
//      ...                                   State: F = finished, C = cancelled
//      (then the statistics block)
//
//  BONUS: if the input file has VIP / COMBO / remote cars, every line gets one more column "Type"
//  (N, V1..V3, C, R) and a "Bonus Statistics" block is added at the end. A file without bonus
//  cars has exactly the format above.
//
//  The output file must ALWAYS be created, in both modes, so there is also writeError() for
//  the case where the input file could not be read.
//
//  Only the C file functions (fopen_s / fprintf) are used: no STL and no std::string.
// ============================================================
#include "PriQueue.h"
#include "Car.h"
#include "Statistics.h"

class OutputWriter
{
public:
    // cars: every finished and cancelled car, as a priority queue whose priority is the finish
    //       timestep (Center::collectResults builds it), so dequeuing gives the DESCENDING order.
    // The cars are taken out of the queue (the queue is empty afterwards); the cars themselves
    // are not deleted: the Center owns them.
    // Returns false if the file could not be created.
    bool write(const char* fileName, priQueue<Car*>& cars, const Statistics& stats);

    // Creates the file with a single line explaining why the simulation did not run.
    bool writeError(const char* fileName, const char* message);
};
