#include "Package.h"

#include "Robot.h"

Package::Package(JsonObject &obj) : IEntity(obj) {
  setCreationTime(time(0)); // need this?

}

Vector3 Package::getDestination() const {
  return destination;
}

std::string Package::getStrategyName() const {
  return strategyName;
}

void Package::setStrategyName(std::string strategyName_) {
  strategyName = strategyName_;
}

void Package::update(double dt) {}

void Package::initDelivery(Robot* owner) {
  this->owner = owner;
  owner->requestedDelivery = false;
  requiresDelivery = false;
  destination = owner->getPosition();
  // creationTime = time(0);
  setCreationTime(time(0));
  // notifyObservers();
}

void Package::handOff() {
  if (owner) {
    owner->receive(this);
  }
}

time_t Package::getCreationTime() {
  return creationTime;
}

void Package::setCreationTime(time_t t) {
  this->creationTime = t;
}

void Package::checkTimeLimitExceeded() {
  if (difftime(time(0), getCreationTime()) >= 20) {
    this->setState(State::WaitingHelicopter);
    notifyObservers(); // Notifies the observers (e.g., the drone and minion)
  }
}

void Package::packageCreated() {
  //if package is created, notifyObservers() so that minion gets notified
  notifyObservers();
}

void Package::setState(State state) {
  this->state = state;
}

Package::State Package::getState() {
  return this->state;
}