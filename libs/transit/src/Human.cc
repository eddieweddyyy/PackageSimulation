#define _USE_MATH_DEFINES
#include "Human.h"

#include <cmath>
#include <limits>

#include "AstarStrategy.h"

#include "SimulationModel.h"

Human::Human(JsonObject &obj) : IEntity(obj) {}

Human::~Human() {
    if (toRandom) delete toRandom;
}

void Human::update(double dt) {
  if (!toRandom) {
    Vector3 currentPosition = this->getPosition();
    Vector3 randPos = Vector3((-1400 + rand() % 1500),
      (240 + rand() % 600), (-800 + rand() % 800));
    toRandom = new AstarStrategy(currentPosition, randPos, model->getGraph());
  } else {
    toRandom->move(this, dt);
  }
  if (toRandom->isCompleted()) {
    delete toRandom;
    toRandom = nullptr;
  }
}
