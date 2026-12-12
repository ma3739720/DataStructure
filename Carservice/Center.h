#pragma once



#include <iostream>
#include <cstdlib>
#include <ctime>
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
#include "UI.h"
#include "Statistics.h"

class Center
{

    static const int N_DU = 3;
    static const int N_MU = 3;
    static const int N_EU = 3;
    static const int N_WU = 2;
    static const int WB_CAP = 3;
    static const int DIAG_TIME = 3;
    static const int SERV_TIME = 4;

    static const int N_RB = 2;
    static const int PCT_REMOTE = 10;
    static const int PCT_COMBO = 10;
    static const int PCT_VIP = 10;
    static const int MAX_DISTANCE = 60;


    IDLE_List                IDLE_cars;
    ERLY_List                ERLY_cars;
    LATE_List                LATE_cars;
    REDY_List                REDY_cars;
    LinkedQueue<DiagBay*>    Free_D_List;
    priQueue<Car*>           DIAG_Cars;
    WAIT_MU                  WaitMU;
    WAIT_EU                  WaitEU;
    WAIT_WU                  WaitWU;
    LinkedQueue<MechBay*>    Free_MU_List;
    LinkedQueue<ElecBay*>    Free_EU_List;
    LinkedQueue<WashBay*>    Free_WU_List;
    priQueue<Car*>           InServ_cars;
    ArrayStack<Car*>         Cancelled_cars;
    ArrayStack<Car*>         Finished_cars;

    priQueue<Car*>           VIP_REDY;
    priQueue<Car*>           VIP_WaitMU;
    priQueue<Car*>           VIP_WaitEU;
    priQueue<Car*>           VIP_WaitWU;
    LinkedQueue<Car*>        WaitCombo;
    LinkedQueue<Car*>        RMOT_cars;
    LinkedQueue<RescueBay*>  Free_RB_List;
    priQueue<Car*>           RESC_Cars;

    int timestep;
    int totalCars;

    int  numVIP, numCombo, numRemote;
    int Pcancel, Presc;
    int onTimeArrived, onTimeSinceLate;

    long busyDB, busyMB, busyEB, busyWB;
    int  numDB, numMB, numEB, numWB, washCapacity;

    void createBays();
    void generateCars(int n);

    void cancelCar(Car* c);
    void finishCar(Car* c);
    void releaseBay(Car* c);
    void sendToRandomWait(Car* c);

    void sendToWaitList(Car* c);
    void startService(Car* c, Bay* b, int dur);

    void cancelRandomLateNotTop();
    void releaseOne(Bay* b);
    void createRescueUnits();

    void step_IdleToLists();
    void step_ErlyToRedy();
    void step_CancelLate();
    void step_LateToRedy();
    void step_RedyToDiag();
    void step_DiagToWait();
    void step_WaitToServ();
    void step_ServToFinish();
    void step_Combo();
    void step_RescueReturn();
    void step_RescueDispatch();

    int carsInSystem();
    void checkNoCarLost();

public:
    Center();
    ~Center();

    void simulate(int numCars, bool interactive);

    static int vipPriority(int level, int timeEntered) { return level * 100000 - timeEntered; }
    static int travelTime(int km, int speed) { return (km + speed - 1) / speed; }

    int getNumVIP() const { return numVIP; }
    int getNumCombo() const { return numCombo; }
    int getNumRemote() const { return numRemote; }

    int getTimestep() const { return timestep; }
    int getTotalCars() const { return totalCars; }
    int getFinishedCount() { return Finished_cars.GetCount(); }
    int getCancelledCount() { return Cancelled_cars.GetCount(); }
    void configure(int nDU, int nMU, int nEU, int nWU, int washCap, int pcancel, int presc);
    void loadCar(int cid, int pt, int vt, int dd);
    void loadCar(int cid, int pt, int vt, int dd, int vipLevel, bool combo, int distanceKM);
    void run(bool interactive);
    bool allDone();
    void generateServices(Car* c);
    void step_RescheduleEarly();

    void collectResults(priQueue<Car*>& out);
    void computeStatistics(Statistics& s);
};