#pragma once
#include <iostream>
using namespace std;   
#include <cstdlib>
#include "PriQueue.h"       
#include "Car.h"

class ERLY_List : public priQueue<Car*>
{
public:
    
    void InsertCar(Car* c)
    {
        enqueue(c, -(c->getPT()));
    }

    
    int getCount() const
    {
        return GetCount();
    }

    Car* RemoveRandomCar()
    {
        int n = getCount();
        if (n == 0)
            return nullptr;

        int k = rand() % n;

        priNode<Car*>* prev = nullptr;
        priNode<Car*>* cur = head;
        for (int i = 0; i < k; i++)
        {
            prev = cur;
            cur = cur->getNext();
        }

        if (prev == nullptr)
            head = cur->getNext();
        else
            prev->setNext(cur->getNext());

        int pri;
        Car* chosen = cur->getItem(pri);
        count--;
        delete cur;
        return chosen;
    }

    void Print(ostream& out =cout) const
    {
        out << getCount() << " ERLY: ";

        int pri;
        for (priNode<Car*>* p = head; p; p = p->getNext())
            out << p->getItem(pri) << " ";
        out << "\n";
    }
};