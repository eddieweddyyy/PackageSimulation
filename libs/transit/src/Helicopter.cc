#define _USE_MATH_DEFINES
#include "Helicopter.h"

#include <cmath>
#include <limits>

#include "BeelineStrategy.h"

#include "SimulationModel.h"

Helicopter::Helicopter(JsonObject &obj) : IEntity(obj) {
  available = true;
}

Helicopter::~Helicopter() {
    if (toRandom) delete toRandom;
    if (toPackage) delete toPackage;
    if (toFinalDestination) delete toFinalDestination;
}

void Helicopter::init() {
  if (model && model->packageForHelicopter.size() > 0) {
    package = model->packageForHelicopter.front();
    package->addObserver(this);
    model->packageForHelicopter.pop_front();
  } else if (!toRandom && !toPackage) {
    Vector3 randPos = Vector3((-1400 + rand() % 1500),
      (240 + rand() % 600), (-800 + rand() % 800));
    toRandom = new BeelineStrategy(position, randPos);
  }
}


void Helicopter::update(double dt) {
  if (available) {
    init();
  }
  if (package && package->getState() == Package::State::Stolen) {
    delete toPackage;
    toPackage = nullptr;
    available = true;
  }
  if (toPackage) {    // If on the way to package
    toPackage->move(this, dt);

    if (toPackage->isCompleted()) {
      delete toPackage;
      toPackage = nullptr;
      package->setState(Package::State::PickedUp);
      toFinalDestination = new BeelineStrategy(
          package->getPosition(),
          package->getDestination());
    }
  } else if (toFinalDestination) {
    // If on the way to final destination with package
    toFinalDestination->move(this, dt);

    if ((package) && (package->getState() == Package::State::PickedUp)
      && package->getState() != Package::State::Stolen) {
      package->setPosition(position);
      package->setDirection(direction);
    }

    if (toFinalDestination->isCompleted()) {
      delete toFinalDestination;
      toFinalDestination = nullptr;
      package->setState(Package::State::Delivered);
      package->handOff();
      package = nullptr;
      available = true;
    }
  } else if (toRandom) {   // If on the way to random position
    toRandom->move(this, dt);
    if (toRandom->isCompleted()) {
      delete toRandom;
      toRandom = nullptr;
    }
  }
}

void Helicopter::ObserverUpdate() {
  if (package->getState() == Package::State::WaitingHelicopter && available) {
    available = false;
    if (toRandom) {
      delete toRandom;
      toRandom = nullptr;
    }
    Vector3 packagePosition = package->getPosition();
    toPackage = new BeelineStrategy(position, packagePosition);
  }
}

