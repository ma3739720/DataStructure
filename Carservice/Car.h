#pragma once
#include <iostream>
using namespace std;   
#include "QueueLinked.h"
#include "Bay.h"

enum CarStatus { IDLE, ERLY, LATE, REDY, DIAG, WAIT, SERV, CNCL, FNSH, RMOT, RESC };
enum ServiceType { SVC_MU, SVC_EU, SVC_WU };
enum SeqType { SS, FS };

struct Service
{
    ServiceType type;
    int         duration;
    Service(ServiceType t, int d) : type(t), duration(d) {}
};

class Car
{
private:
   
    int CID;
    int PT;
    int VT;
    int DD;

    LinkedQueue<Service*> services;
    int     serviceCount;
    SeqType seqType;

    CarStatus status;
    Bay* assignedBay;

    int TW;
    int TS;
    int FT;
    int CT;
    int bayEntryTime;

    int  vipLevel;
    bool combo;
    int  distanceKM;
    Bay* assignedBay2;
    bool rescheduled;

public:
    Car(int id, int pt, int vt, int dd)
        : CID(id), PT(pt), VT(vt), DD(dd),
        serviceCount(0), seqType(SS),
        status(IDLE), assignedBay(nullptr),
        TW(0), TS(0), FT(0), CT(0), bayEntryTime(0),
        vipLevel(0), combo(false), distanceKM(0), assignedBay2(nullptr), rescheduled(false)
    {
    }

    ~Car()
    {
        Service* s;
        while (services.dequeue(s))
            delete s;
    }

    int       getID() const { return CID; }
    int       getPT() const { return PT; }
    int       getVT() const { return VT; }
    int       getDD() const { return DD; }
    SeqType   getSeqType() const { return seqType; }
    CarStatus getStatus() const { return status; }
    Bay* getAssignedBay() const { return assignedBay; }
    Bay* getAssignedBay2() const { return assignedBay2; }
    int  getVIPLevel() const { return vipLevel; }
    bool isCombo() const { return combo; }
    int  getDistance() const { return distanceKM; }
    int       getTW() const { return TW; }
    int       getTS() const { return TS; }
    int       getFT() const { return FT; }
    int       getCT() const { return CT; }
    int       getBayEntryTime() const { return bayEntryTime; }
    int       getServiceCount() const { return serviceCount; }
    bool      hasMoreServices() const { return serviceCount > 0; }

    void setPT(int pt) { PT = pt; }
    void setRescheduled() { rescheduled = true; }
    bool wasRescheduled() const { return rescheduled; }
    void setVT(int vt) { VT = vt; }
    void setSeqType(SeqType s) { seqType = s; }
    void setStatus(CarStatus s) { status = s; }
    void setAssignedBay(Bay* b) { assignedBay = b; }
    void setAssignedBay2(Bay* b) { assignedBay2 = b; }
    void setVIPLevel(int l) { vipLevel = l; }
    void setCombo(bool c) { combo = c; }
    void setDistance(int km) { distanceKM = km; }
    void setBayEntryTime(int t) { bayEntryTime = t; }
    void setFinishTime(int t) { FT = t; }
    void setCancelTime(int t) { CT = t; FT = t; }
    void addWaitTime(int t) { TW += t; }
    void addServiceTime(int t) { TS += t; }

    void addService(ServiceType type, int duration)
    {
        services.enqueue(new Service(type, duration));
        serviceCount++;
    }

    bool peekNextService(ServiceType& type, int& duration)
    {
        Service* s;
        if (!services.peek(s))
            return false;
        type = s->type;
        duration = s->duration;
        return true;
    }

    bool takeNextService(ServiceType& type, int& duration)
    {
        Service* s;
        if (!services.dequeue(s))
            return false;
        type = s->type;
        duration = s->duration;
        delete s;
        serviceCount--;
        return true;
    }

    bool hasService(ServiceType t)
    {
        bool found = false;
        for (int i = 0; i < serviceCount; i++)
        {
            Service* s;
            services.dequeue(s);
            if (s->type == t)
                found = true;
            services.enqueue(s);
        }
        return found;
    }

    bool takeService(ServiceType t, int& duration)
    {
        bool found = false;
        int n = serviceCount;
        for (int i = 0; i < n; i++)
        {
            Service* s;
            services.dequeue(s);
            if (!found && s->type == t)
            {
                found = true;
                duration = s->duration;
                delete s;
                serviceCount--;
            }
            else
                services.enqueue(s);
        }
        return found;
    }

    int getNextServiceTimeFor(ServiceType t)
    {
        int dur = 0;
        bool found = false;
        for (int i = 0; i < serviceCount; i++)
        {
            Service* s;
            services.dequeue(s);
            if (!found && s->type == t)
            {
                found = true;
                dur = s->duration;
            }
            services.enqueue(s);
        }
        return dur;
    }

    int getServiceTimeFor(ServiceType t)
    {
        int sum = 0;
        for (int i = 0; i < serviceCount; i++)
        {
            Service* s;
            services.dequeue(s);
            if (s->type == t)
                sum += s->duration;
            services.enqueue(s);
        }
        return sum;
    }

    int getTotalRemainingServiceTime()
    {
        int sum = 0;
        for (int i = 0; i < serviceCount; i++)
        {
            Service* s;
            services.dequeue(s);
            sum += s->duration;
            services.enqueue(s);
        }
        return sum;
    }

    void print(std::ostream& out) const
    {
        if (status == RMOT)
            out << "[C" << CID << ", " << distanceKM << "km]";
        else if ((status == DIAG || status == SERV || status == RESC) && assignedBay)
        {
            out << "[C" << CID << ", " << assignedBay;
            if (assignedBay2) out << "+" << assignedBay2;
            out << "]";
        }
        else if (status == FNSH || status == CNCL)
            out << "[C" << CID << ", " << FT << "]";
        else
            out << "[C" << CID << ", " << VT << ", " << PT << "]";
    }
};

inline std::ostream& operator<<(std::ostream& out, const Car* c)
{
    c->print(out);
    return out;
}