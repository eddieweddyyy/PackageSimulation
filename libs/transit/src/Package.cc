#include "Package.h"

#include "Robot.h"

Package::Package(JsonObject &obj) : IEntity(obj) {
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
}

void Package::handOff() {
  if (owner) {
    owner->receive(this);
  }
}

void Package::notifyObservers(int type) override {
  switch(type) {
    case 1:
      for(IObserver* observer : observerList) {
        observer->information.push_back(this.position);
      }
      break;
    case 2:
      for(IObserver* observer : observerList) {
        observer->information.push_back(this.timeElapsed);
      }
      break;
    default:
      std::cerr << "Invalid notification type" << std::endl;
      break;
  }
}