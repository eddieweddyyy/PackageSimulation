#define _USE_MATH_DEFINES
#include "Helicopter.h"

#include <cmath>
#include <limits>

#include "BeelineStrategy.h"

#include "SimulationModel.h"

Helicopter::Helicopter(JsonObject &obj) : IEntity(obj) {}

Helicopter::~Helicopter() {
    if (toRandom) delete toRandom;
}

void Helicopter::update(double dt) {
  if (!toRandom) {
    Vector3 currentPosition = this->getPosition();
    Vector3 randPos = Vector3((-1400 + rand() % 1500), (240 + rand() % 600), (-800 + rand() % 800));
    toRandom = new BeelineStrategy(currentPosition, randPos);
    Package* package = packages.front();
    if (pickUp(package)) {
      toRandom = new BeelineStrategy(this->getPosition(), package->getDestination());
    }
  } else {
    toRandom->move(this, dt);
    Package* package = packages.front();
    if (package) {
      package->setPosition(this->getPosition());
    }
  }
  if (toRandom->isCompleted()) {
    delete toRandom;
    toRandom = nullptr;
    packages.pop_front();
  }
}

bool Helicopter::pickUp(Package* package) {
  if (package) {
    packages.push_back(package);
    Vector3 curr = this->getPosition();
    // Vector3 dest = package->getPosition();
    toRandom = new BeelineStrategy(curr, package->getPosition());
    return true;
  }
  return false;
}

