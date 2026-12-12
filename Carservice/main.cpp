#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Center.h"
#include "UI.h"
#include "InputReader.h"
#include "OutputWriter.h"
#include "Statistics.h"

int main()
{
    UI ui;
    InterfaceMode mode = ui.readMode();

    char inName[256], outName[256];
    if (!ui.readInputFileName(inName, 256) || !ui.readOutputFileName(outName, 256))
    {
        ui.printMessage("No file name was given.");
        return 1;
    }

    Center center;
    InputReader reader;
    OutputWriter writer;

    char error[256];
    if (!reader.read(inName, center, error, 256))
    {
        ui.printMessage(error);
        writer.writeError(outName, error);
        return 1;
    }

    srand((unsigned)time(0));

    if (mode == SILENT_MODE) ui.printSilentStart();
    center.run(mode == INTERACTIVE_MODE);

    Statistics stats;
    center.computeStatistics(stats);
    priQueue<Car*> results;
    center.collectResults(results);

    if (!writer.write(outName, results, stats))
    {
        ui.printMessage("Cannot create the output file.");
        return 1;
    }

    if (mode == SILENT_MODE) ui.printSilentEnd();
    else                     ui.printMessage("Output file created.");
    return 0;
}