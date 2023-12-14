#define _USE_MATH_DEFINES
#include "Minion.h"

#include <cmath>
#include <limits>

#include "AstarStrategy.h"

#include "SimulationModel.h"

Minion::Minion(JsonObject &obj) : IEntity(obj) {}

Minion::~Minion() {
    if (toRandom) delete toRandom;
}

void Minion::update(double dt) {
  if (!toRandom) {
    Vector3 currentPosition = this->getPosition();
    Vector3 randPos = Vector3((-1400 + rand() % 1500), (240 + rand() % 600), (-800 + rand() % 800));
    toRandom = new AstarStrategy(currentPosition, randPos, model->getGraph());
  }
  else {
    toRandom->move(this, dt);
  }
  if (toRandom->isCompleted()) {
    delete toRandom;
    toRandom = nullptr;
  }
}

void Minion::ObserverUpdate() {}