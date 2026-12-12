#pragma once
#include <iostream>
using namespace std;



class Bay
{
protected:
    int  id;
    bool busy;

public:
    Bay(int i = 0) : id(i), busy(false) {}
    virtual ~Bay() {}

    int  getID() const { return id; }

    virtual bool isFree() const { return !busy; }
    virtual void occupy() { busy = true; }
    virtual void release() { busy = false; }

    virtual const char* getTag() const = 0;
    virtual const char* getFreeTag() const = 0;

    void print(ostream& out) const { out << getTag() << id; }
    void printFree(ostream& out) const { out << getFreeTag() << id; }
};

class DiagBay : public Bay
{
public:
    DiagBay(int i = 0) : Bay(i) {}
    const char* getTag() const { return "D"; }
    const char* getFreeTag() const { return "D"; }
};

class MechBay : public Bay
{
public:
    MechBay(int i = 0) : Bay(i) {}
    const char* getTag() const { return "MB"; }
    const char* getFreeTag() const { return "M"; }
};

class ElecBay : public Bay
{
public:
    ElecBay(int i = 0) : Bay(i) {}
    const char* getTag() const { return "EB"; }
    const char* getFreeTag() const { return "E"; }
};

class WashBay : public Bay
{
    int capacity;
    int used;

public:
    WashBay(int i = 0, int cap = 3) : Bay(i), capacity(cap), used(0) {}

    int  getCapacity() const { return capacity; }
    int  getUsed() const { return used; }
    int  getFreeCapacity() const { return capacity - used; }

    bool isFree() const { return used < capacity; }
    bool isEmpty() const { return used == 0; }

    void occupy()
    {
        if (used < capacity) used++;
    }
    void release()
    {
        if (used > 0) used--;
    }

    const char* getTag() const { return "WB"; }
    const char* getFreeTag() const { return "W"; }
};

class RescueBay : public Bay
{
    int speed;

public:
    RescueBay(int i = 0, int spd = 10) : Bay(i), speed(spd) {}
    int getSpeed() const { return speed; }

    const char* getTag() const { return "RB"; }
    const char* getFreeTag() const { return "R"; }
};

inline ostream& operator<<(ostream& out, const Bay* b)
{
    b->print(out);
    return out;
}

inline ostream& operator<<(ostream& out, DiagBay* b) { b->printFree(out); return out; }
inline ostream& operator<<(ostream& out, MechBay* b) { b->printFree(out); return out; }
inline ostream& operator<<(ostream& out, ElecBay* b) { b->printFree(out); return out; }
inline ostream& operator<<(ostream& out, RescueBay* b)
{
    b->printFree(out);
    out << "(" << b->getSpeed() << "km/step)";
    return out;
}
inline ostream& operator<<(ostream& out, WashBay* b)
{
    b->printFree(out);
    out << "(cap " << b->getFreeCapacity() << ")";
    return out;
}