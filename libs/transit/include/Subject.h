#ifndef SUBJECT_H_
#define SUBJECT_H_

#include <iostream>
// #include <vector>
// #include <algorithm>
#include <list>

#include "IObserver.h"

class Subject {
    public:
        virtual ~Subject() = default;

        void addObserver(IObserver* observer);

        void removeObserver(IObserver* observer);

        void notifyObservers();
        
    private:
        std::list<IObserver*> list_observers;
};

#endif
