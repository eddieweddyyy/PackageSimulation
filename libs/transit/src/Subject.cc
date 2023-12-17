#include "Subject.h"

void Subject::addObserver(IObserver* observer) {
    this->list_observers.push_back(observer);
}

void Subject::removeObserver(IObserver* observer) {
    this->list_observers.remove(observer);
}

void Subject::notifyObservers() {
    for (IObserver* observer : this->list_observers) {
        observer->ObserverUpdate();
    }
}
