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

void Helicopter::update(double dt) { // Might need to change
  if (!toRandom) {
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

void Helicopter::ObserverUpdate() {
  for(Package* package : packages) {
    if(difftime(time(0), package->getCreationTime()) >= 9) {
      // TODO: observers to react to changes or events in the subject, enabling 
      // them to update their state, trigger actions, or handle notifications
      //  as required by the application's design and requirements.

    }
  }
}