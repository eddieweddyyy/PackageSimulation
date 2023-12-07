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
  if(!toRandom) {
    Vector3 currentPosition = this->getPosition();
    Vector3 randPos = Vector3((-1400 + rand() % 1500), (240 + rand() % 600), (-800 + rand() % 800));
    toRandom = new BeelineStrategy(currentPosition, randPos);
  } else {
    toRandom->move(this, dt);
  }
  if (toRandom->isCompleted()) {
    delete toRandom;
    toRandom = nullptr;
  }
}








// INCLUDED Helicopter.cc File:

// #define _USE_MATH_DEFINES
// #include "Helicopter.h"

// #include <cmath>
// #include <limits>

// #include "BeelineStrategy.h"

// Helicopter::Helicopter(JsonObject& obj) : IEntity(obj) {}

// Helicopter::~Helicopter() {
//   if (movement) delete movement;
// }

// void Helicopter::update(double dt) {
//   if (movement && !movement->isCompleted()) {
//     movement->move(this, dt);
//   } else {
//     if (movement) delete movement;
//     Vector3 dest;
//     dest.x = ((static_cast<double>(rand())) / RAND_MAX) * (2900) - 1400;
//     dest.y = position.y;
//     dest.z = ((static_cast<double>(rand())) / RAND_MAX) * (1600) - 800;
//     movement = new BeelineStrategy(position, dest);
//   }
// }
