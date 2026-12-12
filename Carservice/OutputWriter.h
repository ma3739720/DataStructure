#pragma once

#include "PriQueue.h"
#include "Car.h"
#include "Statistics.h"

class OutputWriter
{
public:

    bool write(const char* fileName, priQueue<Car*>& cars, const Statistics& stats);

    bool writeError(const char* fileName, const char* message);
};
