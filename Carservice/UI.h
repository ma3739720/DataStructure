#pragma once


#include <iostream>
#include <conio.h>
#include "QueueLinked.h"
#include "PriQueue.h"
#include "ArrayStack.h"
#include "Car.h"
#include "Bay.h"
#include "IDLE_List.h"
#include "ERLY_List.h"
#include "Late_List.h"
#include "REDY_List.h"
#include "WAIT_MU.h"
#include "WAIT_EU.h"
#include "WAIT_WU.h"

enum InterfaceMode { INTERACTIVE_MODE = 1, SILENT_MODE = 2 };

class UI
{
    static void header(ostream& out, const char* title, char fill);

public:
    InterfaceMode readMode();
    bool readInputFileName(char* name, int size);
    bool readOutputFileName(char* name, int size);

    void printSilentStart();
    void printSilentEnd();
    void printMessage(const char* text);


    void printAll(int timestep,
        IDLE_List& idle, ERLY_List& erly, LATE_List& late, REDY_List& redy,
        LinkedQueue<DiagBay*>& freeDiag, priQueue<Car*>& diagCars,
        WAIT_MU& waitMU, WAIT_EU& waitEU, WAIT_WU& waitWU,
        LinkedQueue<MechBay*>& freeMU, LinkedQueue<ElecBay*>& freeEU, LinkedQueue<WashBay*>& freeWU,
        priQueue<Car*>& inServ,
        ArrayStack<Car*>& cancelled, ArrayStack<Car*>& finished);

    void printBonus(
        priQueue<Car*>& vipRedy, priQueue<Car*>& vipMU, priQueue<Car*>& vipEU, priQueue<Car*>& vipWU,
        LinkedQueue<Car*>& waitCombo, LinkedQueue<Car*>& rmot,
        priQueue<Car*>& rescuing, LinkedQueue<RescueBay*>& freeRB);

    void waitForKey();
};
