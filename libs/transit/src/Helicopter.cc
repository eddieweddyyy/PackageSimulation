#define _USE_MATH_DEFINES
#include "Helicopter.h"

#include <cmath>
#include <limits>

#include "BeelineStrategy.h"

#include "SimulationModel.h"

Helicopter::Helicopter(JsonObject &obj) : IEntity(obj) {}

Helicopter::~Helicopter() {
    if (toRandom) delete toRandom;
    if (toPackage) delete toPackage;
}

void Helicopter::update(double dt) {
  if (!toRandom) {
    Vector3 currentPosition = this->getPosition();
    Vector3 randPos = Vector3((-1400 + rand() % 1500), (240 + rand() % 600), (-800 + rand() % 800));
    toRandom = new BeelineStrategy(currentPosition, randPos);

    // Package* package = packages.front();
    // if (pickUp(package)) {
    //   toRandom = new BeelineStrategy(this->getPosition(), package->getDestination());
    // }
  } else {
    toRandom->move(this, dt);
    Package* package = packages.size() > 0 ? packages.front() : nullptr;
    if (package) {
      package->setPosition(this->getPosition());
    }
  }
  if (toRandom->isCompleted()) {
    delete toRandom;
    toRandom = nullptr;
    if (!packages.empty()) {
      packages.pop_front();
    }
  }
}

void Helicopter::ObserverUpdate() {
  for (Package* package : packages) {
    if (package && package->getState() == Package::State::WaitingHelicopter) {
      // package->asdfjahsdlf;
    }
  }
}