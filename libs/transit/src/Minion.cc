#define _USE_MATH_DEFINES
#include "Minion.h"

#include <cmath>
#include <limits>

#include "AstarStrategy.h"

#include "SimulationModel.h"

Minion::Minion(JsonObject &obj) : IEntity(obj) {
  if (model && model->availableDrones.size() > 0) {
    drone = model->availableDrones.front();
    drone->addObserver(this);
  }
}

Minion::~Minion() {
    if (toRandom) delete toRandom;
    if (drone) delete drone;
}

void Minion::update(double dt) {
  if (!toRandom) {
    Vector3 currentPosition = this->getPosition();
    Vector3 randPos = Vector3((-1400 + rand() % 1500), (240 + rand() % 600), (-800 + rand() % 800));
    if (model && model->targets.size() > 0) {
      package = model->targets.front();
      if (chase(package)) {
        std::cout << "Hi, I'm chasing!\n";
      }
    }
    toRandom = new AstarStrategy(currentPosition, randPos, model->getGraph());
  }
  else {
    toRandom->move(this, dt);
  }
  if (toRandom->isCompleted()) {
    std::cout << "Got it!\n";
    delete toRandom;
    toRandom = nullptr;
  }
}

void Minion::ObserverUpdate() {
  stopChasing();
  model->targets.pop_front();
}

bool Minion::chase(Package* package) {
  if (package) {
    Vector3 curr = this->getPosition();
    // Vector3 dest = package->getPosition();
    toRandom = new AstarStrategy(curr, package->getPosition(), model->getGraph());
    return true;
  }
  return false;
}

void Minion::stopChasing() {
  Vector3 currentPosition = this->getPosition(); 
  Vector3 randPos = Vector3((-1400 + rand() % 1500), (240 + rand() % 600), (-800 + rand() % 800));
  toRandom = new AstarStrategy(currentPosition, randPos, model->getGraph());
}