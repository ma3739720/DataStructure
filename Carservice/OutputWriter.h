#pragma once

//  FILE FORMAT 
//      FT  CID  PT  VT  TW  TS  State        one line per car, sorted DESCENDING by finish timestep
//      ...                                   State: F = finished, C = cancelled
//      (then the statistics block)
//
//   if the input file has VIP / COMBO / remote cars, every line gets one more column "Type"
//  (N, V1..V3, C, R) and a "Bonus Statistics" block is added at the end.
//
//  The output file must ALWAYS be created, in both modes, so there is also writeError() for
//  the case where the input file could not be read.
#include "PriQueue.h"
#include "Car.h"
#include "Statistics.h"

class OutputWriter
{
public:

    // Returns false if the file could not be created.
    bool write(const char* fileName, priQueue<Car*>& cars, const Statistics& stats);

    // Creates the file with a single line explaining why the simulation did not run.
    bool writeError(const char* fileName, const char* message);
};
