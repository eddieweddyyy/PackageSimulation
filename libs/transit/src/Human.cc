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






// INCLUDED Human.cc File:

// #define _USE_MATH_DEFINES
// #include "Human.h"

// #include <cmath>
// #include <limits>

// #include "AstarStrategy.h"
// #include "SimulationModel.h"

// Human::Human(JsonObject& obj) : IEntity(obj) {}

// Human::~Human() {
//   if (movement) delete movement;
// }

// void Human::update(double dt) {
//   if (movement && !movement->isCompleted()) {
//     movement->move(this, dt);
//   } else {
//     if (movement) delete movement;
//     Vector3 dest;
//     dest.x = ((static_cast<double>(rand())) / RAND_MAX) * (2900) - 1400;
//     dest.y = position.y;
//     dest.z = ((static_cast<double>(rand())) / RAND_MAX) * (1600) - 800;
//     if (model)
//       movement = new AstarStrategy(position, dest, model->getGraph());
//   }
// }
