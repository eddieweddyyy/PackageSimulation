#ifndef SUBJECT_H_
#define SUBJECT_H_

#include <iostream>
// #include <vector>
// #include <algorithm>
#include <list>

#include "IObserver.h"

/** @brief The interface for the thing being observed
    in this case, it is the package */
class Subject {
    public:
        /**
        * @brief Destrucutor 
        */
        virtual ~Subject() = default;

        /** 
        * @brief Adds the observer  
        * @param[out] observer an IObserver* object 
        */
        void addObserver(IObserver* observer);

        /**
        * @brief Removes the observer 
        * @param[in] observer an IObserver* object
        */
        void removeObserver(IObserver* observer);

        /** 
        * @brief Notifies the entities observing the subject--again, in this case, 
            the package
        */
        void notifyObservers();
        
    private:
        std::list<IObserver*> list_observers;
};

#endif
