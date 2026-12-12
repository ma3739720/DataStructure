#include "Center.h"
#include <cstdlib>
#include <ctime>
#include "UI.h"

static bool chance(int pct) { return rand() % 100 < pct; }


Center::Center() : timestep(1), totalCars(0), numVIP(0), numCombo(0), numRemote(0)
{
    Pcancel = 20;
    Presc = 10;
    onTimeArrived = 0;
    onTimeSinceLate = 0;
    busyDB = busyMB = busyEB = busyWB = 0;
    numDB = N_DU; numMB = N_MU; numEB = N_EU; numWB = N_WU;
    washCapacity = WB_CAP;
    createBays();
    createRescueUnits();
}

Center::~Center()
{
    Car* c;
    int pri;

    while (DIAG_Cars.dequeue(c, pri)) { delete c->getAssignedBay(); delete c->getAssignedBay2(); delete c; }
    while (InServ_cars.dequeue(c, pri)) { delete c->getAssignedBay(); delete c->getAssignedBay2(); delete c; }
    while (RESC_Cars.dequeue(c, pri)) { delete c->getAssignedBay(); delete c; }

    while (VIP_REDY.dequeue(c, pri))    delete c;
    while (VIP_WaitMU.dequeue(c, pri))  delete c;
    while (VIP_WaitEU.dequeue(c, pri))  delete c;
    while (VIP_WaitWU.dequeue(c, pri))  delete c;
    while (WaitCombo.dequeue(c))        delete c;
    while (RMOT_cars.dequeue(c))        delete c;
    RescueBay* rb;
    while (Free_RB_List.dequeue(rb))    delete rb;

    while (IDLE_cars.dequeue(c))        delete c;
    while (ERLY_cars.dequeue(c, pri))   delete c;
    while (LATE_cars.dequeue(c))        delete c;
    while (REDY_cars.dequeue(c))        delete c;
    while (WaitMU.dequeue(c))           delete c;
    while (WaitEU.dequeue(c))           delete c;
    while (WaitWU.dequeue(c))           delete c;
    while (Cancelled_cars.pop(c))       delete c;
    while (Finished_cars.pop(c))        delete c;

    DiagBay* d; MechBay* m; ElecBay* e; WashBay* w;
    while (Free_D_List.dequeue(d))  delete d;
    while (Free_MU_List.dequeue(m)) delete m;
    while (Free_EU_List.dequeue(e)) delete e;
    while (Free_WU_List.dequeue(w)) delete w;
}

void Center::createBays()
{
    for (int i = 1; i <= N_DU; i++) Free_D_List.enqueue(new DiagBay(i));
    for (int i = 1; i <= N_MU; i++) Free_MU_List.enqueue(new MechBay(i));
    for (int i = 1; i <= N_EU; i++) Free_EU_List.enqueue(new ElecBay(i));
    for (int i = 1; i <= N_WU; i++) Free_WU_List.enqueue(new WashBay(i, WB_CAP));
}

void Center::createRescueUnits()
{
    for (int i = 1; i <= N_RB; i++) Free_RB_List.enqueue(new RescueBay(i, 10 * i));
}


void Center::configure(int nDU, int nMU, int nEU, int nWU, int washCap, int pcancel, int presc)
{
    DiagBay* d; MechBay* m; ElecBay* e; WashBay* w;
    while (Free_D_List.dequeue(d))  delete d;
    while (Free_MU_List.dequeue(m)) delete m;
    while (Free_EU_List.dequeue(e)) delete e;
    while (Free_WU_List.dequeue(w)) delete w;

    for (int i = 1; i <= nDU; i++) Free_D_List.enqueue(new DiagBay(i));
    for (int i = 1; i <= nMU; i++) Free_MU_List.enqueue(new MechBay(i));
    for (int i = 1; i <= nEU; i++) Free_EU_List.enqueue(new ElecBay(i));
    for (int i = 1; i <= nWU; i++) Free_WU_List.enqueue(new WashBay(i, washCap));

    Pcancel = pcancel;
    Presc = presc;
    numDB = nDU; numMB = nMU; numEB = nEU; numWB = nWU;
    washCapacity = washCap;
}

void Center::loadCar(int cid, int pt, int vt, int dd)
{
    Car* c = new Car(cid, pt, vt, dd);
    IDLE_cars.InsertCar(c);
    totalCars++;
}

void Center::loadCar(int cid, int pt, int vt, int dd, int vipLevel, bool combo, int distanceKM)
{
    Car* c = new Car(cid, pt, vt, dd);
    if (distanceKM > 0)       { c->setDistance(distanceKM);  numRemote++; }
    else if (combo)           { c->setCombo(true);           numCombo++; }
    else if (vipLevel > 0)    { c->setVIPLevel(vipLevel);    numVIP++; }
    IDLE_cars.InsertCar(c);
    totalCars++;
}

void Center::generateServices(Car* c)
{
    c->setSeqType(rand() % 2 ? FS : SS);
    int nServices = 1 + rand() % 3;
    for (int s = 0; s < nServices; s++)
        c->addService((ServiceType)(rand() % 3), 1 + rand() % 5);
}


void Center::generateCars(int n)
{
    numVIP = numCombo = numRemote = 0;
    for (int i = 1; i <= n; i++)
    {
        int vt = 1 + rand() % 2000;


        int kind = rand() % 100;
        bool remote = kind < PCT_REMOTE;
        bool combo = !remote && kind < PCT_REMOTE + PCT_COMBO;
        bool vip = !remote && !combo && kind < PCT_REMOTE + PCT_COMBO + PCT_VIP;

        int pt = vt + rand() % 41 - 20;
        if (pt < 1) pt = 1;
        if (remote) pt = vt;
        Car* c = new Car(i, pt, vt, DIAG_TIME);
        c->setSeqType(rand() % 2 ? FS : SS);

        if (remote) { c->setDistance(5 + rand() % (MAX_DISTANCE - 4)); numRemote++; }
        if (combo) { c->setCombo(true);                               numCombo++; }
        if (vip) { c->setVIPLevel(1 + rand() % 3);                  numVIP++; }

        if (!combo)
        {
            int nServices = 1 + rand() % 3;
            for (int s = 0; s < nServices; s++)
                c->addService((ServiceType)(rand() % 3), 1 + rand() % 5);
        }

        IDLE_cars.InsertCar(c);
    }
    totalCars = n;
}


void Center::cancelCar(Car* c)
{
    c->setStatus(CNCL);
    c->setCancelTime(timestep);
    c->addWaitTime(timestep - c->getVT() - c->getTS() - c->getTW());
    if (!Cancelled_cars.push(c))
        std::cout << "ERROR: Cancelled_cars stack is full!\n";
}

void Center::finishCar(Car* c)
{
    c->setStatus(FNSH);
    c->setFinishTime(timestep);
    c->addWaitTime(timestep - c->getVT() - c->getTS() - c->getTW());
    if (!Finished_cars.push(c))
        std::cout << "ERROR: Finished_cars stack is full!\n";
}

void Center::releaseOne(Bay* b)
{
    if (!b) return;

    if (DiagBay* d = dynamic_cast<DiagBay*>(b)) { d->release(); Free_D_List.enqueue(d); }
    else if (MechBay* m = dynamic_cast<MechBay*>(b)) { m->release(); Free_MU_List.enqueue(m); }
    else if (ElecBay* e = dynamic_cast<ElecBay*>(b)) { e->release(); Free_EU_List.enqueue(e); }
    else if (RescueBay* r = dynamic_cast<RescueBay*>(b)) { r->release(); Free_RB_List.enqueue(r); }
    else if (WashBay* w = dynamic_cast<WashBay*>(b))
    {
        bool wasFull = !w->isFree();
        w->release();
        if (wasFull) Free_WU_List.enqueue(w);
    }
}

void Center::releaseBay(Car* c)
{
    Bay* b = c->getAssignedBay();
    Bay* b2 = c->getAssignedBay2();
    c->setAssignedBay(nullptr);
    c->setAssignedBay2(nullptr);

    int spent = timestep - c->getBayEntryTime();
    Bay* used[2] = { b, b2 };
    for (int i = 0; i < 2; i++)
    {
        if (dynamic_cast<DiagBay*>(used[i]))      busyDB += spent;
        else if (dynamic_cast<MechBay*>(used[i])) busyMB += spent;
        else if (dynamic_cast<ElecBay*>(used[i])) busyEB += spent;
        else if (dynamic_cast<WashBay*>(used[i])) busyWB += spent;
    }
    releaseOne(b);
    releaseOne(b2);
}

void Center::sendToRandomWait(Car* c)
{
    c->setStatus(WAIT);
    if (c->isCombo()) { WaitCombo.enqueue(c); return; }

    int type = rand() % 3;
    if (c->getVIPLevel() > 0)
    {
        int p = vipPriority(c->getVIPLevel(), timestep);
        if (type == 0)      VIP_WaitMU.enqueue(c, p);
        else if (type == 1) VIP_WaitEU.enqueue(c, p);
        else                VIP_WaitWU.enqueue(c, p);
        return;
    }

    switch (type)
    {
    case 0:  WaitMU.enqueue(c); break;
    case 1:  WaitEU.enqueue(c); break;
    default: WaitWU.enqueue(c); break;
    }
}




void Center::step_IdleToLists()
{
    Car* c;
    while (IDLE_cars.peek(c) && c->getVT() <= timestep)
    {
        IDLE_cars.dequeue(c);

        if (c->getDistance() > 0)
        {
            c->setStatus(RMOT);
            RMOT_cars.enqueue(c);
            continue;
        }
        if (c->getVIPLevel() > 0)
        {
            c->setStatus(REDY);
            VIP_REDY.enqueue(c, vipPriority(c->getVIPLevel(), timestep));
            continue;
        }

        if (c->getVT() < c->getPT())
        {
            c->setStatus(ERLY);
            ERLY_cars.InsertCar(c);
        }
        else if (c->getVT() > c->getPT())
        {
            if (LATE_cars.isEmpty()) onTimeSinceLate = 0;
            c->setStatus(LATE);
            LATE_cars.enqueue(c);
        }
        else
        {
            c->setStatus(REDY);
            REDY_cars.enqueue(c);
            onTimeArrived++;
            onTimeSinceLate++;
        }
    }
}

void Center::step_ErlyToRedy()
{
    Car* c; int pri;

    while (ERLY_cars.peek(c, pri) && c->getPT() <= timestep)
    {
        ERLY_cars.dequeue(c, pri);
        c->setStatus(REDY);
        REDY_cars.enqueue(c);
        onTimeArrived++;
        onTimeSinceLate++;
    }

    if (REDY_cars.isEmpty() && onTimeArrived == 0)
    {
        for (int i = 0; i < 3 && ERLY_cars.dequeue(c, pri); i++)
        {
            c->setStatus(REDY);
            REDY_cars.enqueue(c);
        }
    }
}

void Center::step_LateToRedy()
{
    Car* c;
    int moved = 0;
    bool noMoreOnTime = IDLE_cars.isEmpty() && ERLY_cars.isEmpty();
    while (moved < 2 && (onTimeSinceLate >= 3 || noMoreOnTime) && LATE_cars.dequeue(c))
    {
        c->setStatus(REDY);
        REDY_cars.enqueue(c);
        if (onTimeSinceLate >= 3) onTimeSinceLate -= 3;
        moved++;
    }
    if (LATE_cars.isEmpty()) onTimeSinceLate = 0;
}


void Center::step_CancelLate()
{
    if (LATE_cars.isEmpty() || !chance(Pcancel)) return;
    Car* victim = LATE_cars.CancelRandomCar();
    if (victim) cancelCar(victim);
}

void Center::step_RescheduleEarly()
{
    if (ERLY_cars.isEmpty() || !chance(Presc)) return;
    Car* c = ERLY_cars.RemoveRandomCar();
    if (!c) return;

    int newPT = c->getPT() + 1 + rand() % 20;
    int span = newPT - timestep;
    if (span < 1) span = 1;
    int newVT = timestep + 1 + rand() % span;

    c->setRescheduled();
    c->setPT(newPT);
    c->setVT(newVT);
    c->setStatus(IDLE);
    IDLE_cars.InsertCar(c);
}


void Center::step_RedyToDiag()
{
    while (!Free_D_List.isEmpty() && (!VIP_REDY.isEmpty() || !REDY_cars.isEmpty()))
    {
        DiagBay* d; Car* c = nullptr;
        Free_D_List.dequeue(d);
        int pri;
        if (!VIP_REDY.isEmpty()) VIP_REDY.dequeue(c, pri);
        else                     REDY_cars.dequeue(c);

        d->occupy();
        c->setAssignedBay(d);
        c->setStatus(DIAG);
        c->setBayEntryTime(timestep);
        DIAG_Cars.enqueue(c, -(timestep + c->getDD()));
    }
}

void Center::step_DiagToWait()
{
    Car* c; int pri;
    while (DIAG_Cars.peek(c, pri) && -pri <= timestep)
    {
        DIAG_Cars.dequeue(c, pri);
        releaseBay(c);

        if (!c->isCombo() && !c->hasMoreServices())
            generateServices(c);

        if (chance(Pcancel))
            cancelCar(c);
        else
            sendToWaitList(c);
    }
}


void Center::sendToWaitList(Car* c)
{
    c->setStatus(WAIT);
    if (c->isCombo()) { WaitCombo.enqueue(c); return; }

    ServiceType type = SVC_MU;
    int dur;
    if (c->getSeqType() == SS)
    {
        if (!c->peekNextService(type, dur)) { finishCar(c); return; }
    }
    else
    {
        int best = -1;
        for (int t = 0; t < 3; t++)
        {
            if (!c->hasService((ServiceType)t)) continue;
            int total = (t == SVC_MU) ? WaitMU.getTotalServiceTime()
                : (t == SVC_EU) ? WaitEU.getTotalServiceTime()
                : WaitWU.getTotalServiceTime();
            if (best == -1 || total < best) { best = total; type = (ServiceType)t; }
        }
        if (best == -1) { finishCar(c); return; }
    }

    if (c->getVIPLevel() > 0)
    {
        int p = vipPriority(c->getVIPLevel(), timestep);
        if (type == SVC_MU)      VIP_WaitMU.enqueue(c, p);
        else if (type == SVC_EU) VIP_WaitEU.enqueue(c, p);
        else                     VIP_WaitWU.enqueue(c, p);
        return;
    }
    if (type == SVC_MU)      WaitMU.enqueue(c);
    else if (type == SVC_EU) WaitEU.enqueue(c);
    else                     WaitWU.enqueue(c);
}

void Center::startService(Car* c, Bay* b, int dur)
{
    c->setAssignedBay(b);
    c->setStatus(SERV);
    c->setBayEntryTime(timestep);
    InServ_cars.enqueue(c, -(timestep + dur));
}

void Center::step_WaitToServ()
{
    Car* c = nullptr; int pri; int dur;

    while (!Free_MU_List.isEmpty() && (!VIP_WaitMU.isEmpty() || !WaitMU.isEmpty()))
    {
        MechBay* m; Free_MU_List.dequeue(m);
        if (!VIP_WaitMU.isEmpty()) VIP_WaitMU.dequeue(c, pri); else WaitMU.dequeue(c);
        c->takeService(SVC_MU, dur);
        m->occupy();
        startService(c, m, dur);
    }

    while (!Free_EU_List.isEmpty() && (!VIP_WaitEU.isEmpty() || !WaitEU.isEmpty()))
    {
        ElecBay* e; Free_EU_List.dequeue(e);
        if (!VIP_WaitEU.isEmpty()) VIP_WaitEU.dequeue(c, pri); else WaitEU.dequeue(c);
        c->takeService(SVC_EU, dur);
        e->occupy();
        startService(c, e, dur);
    }

    while (!Free_WU_List.isEmpty() && (!VIP_WaitWU.isEmpty() || !WaitWU.isEmpty()))
    {
        WashBay* w; Free_WU_List.dequeue(w);
        if (!VIP_WaitWU.isEmpty()) VIP_WaitWU.dequeue(c, pri); else WaitWU.dequeue(c);
        c->takeService(SVC_WU, dur);
        w->occupy();
        if (w->isFree()) Free_WU_List.enqueue(w);
        startService(c, w, dur);
    }
}

void Center::step_ServToFinish()
{
    Car* c; int pri;
    while (InServ_cars.peek(c, pri) && -pri <= timestep)
    {
        InServ_cars.dequeue(c, pri);
        int dur = -pri - c->getBayEntryTime();
        c->addServiceTime(dur);
        releaseBay(c);
        if (c->isCombo() || !c->hasMoreServices())
            finishCar(c);
        else
            sendToWaitList(c);
    }
}


void Center::step_Combo()
{
    while (!WaitCombo.isEmpty()
        && Free_MU_List.GetCount() > VIP_WaitMU.GetCount()
        && Free_EU_List.GetCount() > VIP_WaitEU.GetCount())
    {
        Car* c; MechBay* m; ElecBay* e;
        WaitCombo.dequeue(c);
        Free_MU_List.dequeue(m);
        Free_EU_List.dequeue(e);

        m->occupy(); e->occupy();
        c->setAssignedBay(m);
        c->setAssignedBay2(e);
        c->setStatus(SERV);
        c->setBayEntryTime(timestep);
        InServ_cars.enqueue(c, -(timestep + SERV_TIME));
    }
}

void Center::step_RescueReturn()
{
    Car* c; int pri;
    while (RESC_Cars.peek(c, pri) && -pri <= timestep)
    {
        RESC_Cars.dequeue(c, pri);
        releaseBay(c);
        c->setStatus(REDY);
        REDY_cars.enqueue(c);
    }
}

void Center::step_RescueDispatch()
{
    while (!RMOT_cars.isEmpty() && !Free_RB_List.isEmpty())
    {
        Car* c; RescueBay* rb;
        RMOT_cars.dequeue(c);
        Free_RB_List.dequeue(rb);

        int trip = 2 * travelTime(c->getDistance(), rb->getSpeed());
        rb->occupy();
        c->setAssignedBay(rb);
        c->setStatus(RESC);
        c->setBayEntryTime(timestep);
        RESC_Cars.enqueue(c, -(timestep + trip));
    }
}



int Center::carsInSystem()
{
    return IDLE_cars.GetCount() + ERLY_cars.GetCount() + LATE_cars.GetCount()
        + REDY_cars.GetCount() + DIAG_Cars.GetCount()
        + WaitMU.GetCount() + WaitEU.GetCount() + WaitWU.GetCount()
        + InServ_cars.GetCount() + Cancelled_cars.GetCount() + Finished_cars.GetCount()
        + VIP_REDY.GetCount() + VIP_WaitMU.GetCount() + VIP_WaitEU.GetCount() + VIP_WaitWU.GetCount()
        + WaitCombo.GetCount() + RMOT_cars.GetCount() + RESC_Cars.GetCount();
}

void Center::checkNoCarLost()
{
    int n = carsInSystem();
    if (n != totalCars)
    {
        std::cout << "\nERROR at timestep " << timestep << ": " << n
            << " cars found in the lists, but " << totalCars
            << " were generated (a car was lost or duplicated).\n";
        std::exit(1);
    }
}

bool Center::allDone()
{
    return Finished_cars.GetCount() + Cancelled_cars.GetCount() == totalCars;
}

void Center::run(bool interactive)
{
    UI ui;
    const int MAX_STEPS = 100000;

    if (totalCars == 0)
    {
        if (interactive) std::cout << "No cars to simulate.\n";
        return;
    }

    timestep = 1;
    while (timestep <= MAX_STEPS)
    {
        onTimeArrived = 0;

        step_IdleToLists();
        step_ErlyToRedy();
        step_LateToRedy();
        step_CancelLate();
        step_RescheduleEarly();
        step_DiagToWait();
        step_ServToFinish();
        step_RescueReturn();
        step_RedyToDiag();
        step_Combo();
        step_WaitToServ();
        step_RescueDispatch();

        checkNoCarLost();

        if (interactive)
        {
            ui.printAll(timestep, IDLE_cars, ERLY_cars, LATE_cars, REDY_cars,
                Free_D_List, DIAG_Cars, WaitMU, WaitEU, WaitWU,
                Free_MU_List, Free_EU_List, Free_WU_List,
                InServ_cars, Cancelled_cars, Finished_cars);
            ui.printBonus(VIP_REDY, VIP_WaitMU, VIP_WaitEU, VIP_WaitWU,
                WaitCombo, RMOT_cars, RESC_Cars, Free_RB_List);
            ui.waitForKey();
        }

        if (allDone())
            break;
        timestep++;
    }

    int fnsh = Finished_cars.GetCount();
    int cncl = Cancelled_cars.GetCount();

    if (!allDone())
    {
        std::cout << "\nWARNING: stopped after " << MAX_STEPS << " timesteps, cars are stuck.\n"
            << "IDLE " << IDLE_cars.GetCount() << ", ERLY " << ERLY_cars.GetCount()
            << ", LATE " << LATE_cars.GetCount() << ", REDY " << REDY_cars.GetCount()
            << ", DIAG " << DIAG_Cars.GetCount() << ", WAIT "
            << WaitMU.GetCount() + WaitEU.GetCount() + WaitWU.GetCount()
            << ", SERV " << InServ_cars.GetCount() << "\n";
    }


    if (interactive)
    {
        cout << "\n===== Simulation finished =====\n"
            << "Timesteps : " << timestep << "\n"
            << "Cars      : " << totalCars << "\n"
            << "FNSH      : " << fnsh << "\n"
            << "CNCL      : " << cncl << "\n"
            << "FNSH + CNCL == cars generated ? "
            << (fnsh + cncl == totalCars ? "YES" : "NO") << "\n";
        cout << "Bonus cars: " << numVIP << " VIP, " << numCombo << " COMBO, "
            << numRemote << " remote (rescued by " << N_RB << " vans)\n";
    }
}


void Center::collectResults(priQueue<Car*>& out)
{
    ArrayStack<Car*> temp;
    Car* c;

    while (Finished_cars.pop(c))  { out.enqueue(c, c->getFT()); temp.push(c); }
    while (temp.pop(c))           Finished_cars.push(c);

    while (Cancelled_cars.pop(c)) { out.enqueue(c, c->getFT()); temp.push(c); }
    while (temp.pop(c))           Cancelled_cars.push(c);
}


void Center::computeStatistics(Statistics& s)
{
    s = Statistics();
    s.totalTime = timestep;
    s.totalCars = totalCars;
    if (totalCars == 0) return;

    long sumTW = 0, sumTS = 0;
    int  nRescheduled = 0;
    int  nFS = 0, nSS = 0;
    long waitFS = 0, waitSS = 0;
    int  kindCount[4] = { 0, 0, 0, 0 };
    long kindWait[4] = { 0, 0, 0, 0 };

    ArrayStack<Car*> temp;
    ArrayStack<Car*>* stacks[2] = { &Finished_cars, &Cancelled_cars };
    Car* c;
    for (int k = 0; k < 2; k++)
    {
        while (stacks[k]->pop(c))
        {
            sumTW += c->getTW();
            sumTS += c->getTS();
            if (c->wasRescheduled()) nRescheduled++;
            int kind = c->getDistance() > 0 ? 2 : c->isCombo() ? 1 : c->getVIPLevel() > 0 ? 0 : 3;
            kindCount[kind]++;
            kindWait[kind] += c->getTW();
            if (k == 0 && !c->isCombo())
            {
                if (c->getSeqType() == FS) { nFS++; waitFS += c->getTW(); }
                else                       { nSS++; waitSS += c->getTW(); }
            }
            temp.push(c);
        }
        while (temp.pop(c)) stacks[k]->push(c);
    }

    s.avgTW = (double)sumTW / totalCars;
    s.avgTS = (double)sumTS / totalCars;
    s.waitServiceRatio = s.avgTS > 0 ?(s.avgTW / s.avgTS)*100 : 0;
    s.cancelRate = 100.0 * Cancelled_cars.GetCount() / totalCars;
    s.rescheduleRate = 100.0 * nRescheduled / totalCars;

    s.utilDB = 100.0 * busyDB / ((double)numDB * timestep);
    s.utilMB = 100.0 * busyMB / ((double)numMB * timestep);
    s.utilEB = 100.0 * busyEB / ((double)numEB * timestep);
    s.utilWB = 100.0 * busyWB / ((double)numWB * washCapacity * timestep);
    s.fsAvgWT = nFS > 0 ? (double)waitFS / nFS : 0;
    s.ssAvgWT = nSS > 0 ? (double)waitSS / nSS : 0;
    s.latencyReduction = (s.ssAvgWT > 0 && nFS > 0) ? 100.0 * (s.ssAvgWT - s.fsAvgWT) / s.ssAvgWT : 0;

 
    s.numVIP = kindCount[0];     s.avgTWVIP    = kindCount[0] > 0 ? (double)kindWait[0] / kindCount[0] : 0;
    s.numCombo = kindCount[1];   s.avgTWCombo  = kindCount[1] > 0 ? (double)kindWait[1] / kindCount[1] : 0;
    s.numRemote = kindCount[2];  s.avgTWRemote = kindCount[2] > 0 ? (double)kindWait[2] / kindCount[2] : 0;
    s.numNormal = kindCount[3];  s.avgTWNormal = kindCount[3] > 0 ? (double)kindWait[3] / kindCount[3] : 0;
}

void Center::simulate(int numCars, bool interactive)
{
    generateCars(numCars);
    run(interactive);
}