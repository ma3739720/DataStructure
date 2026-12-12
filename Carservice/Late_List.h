#pragma once
#include <iostream>
using namespace std;   
#include <cstdlib>
#include "QueueLinked.h"   
#include "Car.h"


class LATE_List : public LinkedQueue<Car*>
{
public:
   
    int getCount() const
    {
        return GetCount();
    }

    Car* CancelRandomCar()
    {
        int n = getCount();
        if (n == 0)
            return nullptr;

        int k = rand() % n;

        Node<Car*>* prev = nullptr;
        Node<Car*>* cur = frontPtr;
        for (int i = 0; i < k; i++)
        {
            prev = cur;
            cur = cur->getNext();
        }

        if (prev == nullptr)                    
            frontPtr = cur->getNext();
        else
            prev->setNext(cur->getNext());

        if (cur == backPtr)                    
            backPtr = prev;

        Car* chosen = cur->getItem();
        count--;
        delete cur;
        return chosen;
    }
    void Print(std::ostream& out = std::cout) const
    {
        out << getCount() << " LATE: ";

        for (Node<Car*>* p = frontPtr; p; p = p->getNext())
            out << p->getItem() << " ";
        out << "\n";
    }
};