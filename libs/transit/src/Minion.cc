#define _USE_MATH_DEFINES
#include "Minion.h"

#include <cmath>
#include <limits>

#include "AstarStrategy.h"

#include "SimulationModel.h"

Minion::Minion(JsonObject &obj) : IEntity(obj) {
  chasing = false;
}

Minion::~Minion() {
    if (toRandom) delete toRandom;
    if (toPackage) delete toPackage;
}

void Minion::init() {
  if (model && model->packageForMinion.size() > 0) {
    package = model->packageForMinion.front();
    package->addObserver(this);
    model->packageForMinion.pop_front();
  } else if (!toRandom && !toPackage) {
    Vector3 randPos =
      Vector3((-1400 + rand() % 1500),
        (240 + rand() % 600),
          (-800 + rand() % 800));
    toRandom = new AstarStrategy(position, randPos, model->getGraph());
  }
}

void Minion::update(double dt) {
  if (!chasing) {
    init();
  }
  if (toPackage) {
    toPackage->move(this, dt);

    if (toPackage->isCompleted()) {
      delete toPackage;
      toPackage = nullptr;
      chasing = false;
      package->setState(Package::State::Stolen);

    } else if (package->getState() == Package::State::PickedUp) {
      package = nullptr;
      delete toPackage;
      toPackage = nullptr;
      chasing = false;
    }
  } else if (toRandom) {
    toRandom->move(this, dt);

    if ((package) && (package->getState() == Package::State::Stolen)) {
      package->setPosition(position);
      package->setDirection(direction);
    }
    if (toRandom->isCompleted()) {
      delete toRandom;
      toRandom = nullptr;
    }
  }
}

void Minion::ObserverUpdate() {
  if (package->getState() == Package::State::WaitingHelicopter
    || package->getState() == Package::State::WaitingDrone
    && !chasing) {
      chasing = true;
      if (toRandom) {
        delete toRandom;
        toRandom = nullptr;
      }
  Vector3 packagePosition = package->getPosition();
  toPackage = new AstarStrategy(position, packagePosition, model->getGraph());
  }
}
