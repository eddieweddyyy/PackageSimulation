#define _USE_MATH_DEFINES
#include "Minion.h"

#include <cmath>
#include <limits>

#include "AstarStrategy.h"

#include "SimulationModel.h"

Minion::Minion(JsonObject &obj) : IEntity(obj) {}

Minion::~Minion() {
    if (toRandom) delete toRandom;
    if (toPackage) delete toPackage;
}

void Minion::update(double dt) {
  if (!toRandom && !toPackage) {
    init();
    Vector3 currentPosition = this->getPosition(); 
    Vector3 randPos = Vector3((-1400 + rand() % 1500), (240 + rand() % 600), (-800 + rand() % 800));
    toRandom = new AstarStrategy(currentPosition, randPos, model->getGraph());
  }
  if (toPackage) {
    toPackage->move(this, dt);

    if (toPackage->isCompleted()) {
      delete toPackage;
      toPackage = nullptr;

      package->setState(Package::State::Stolen);
    }
    else if(package->getState() == Package::State::PickedUp) {
      package = nullptr;
      delete toPackage;
      delete toRandom;
      toPackage = nullptr;
      toRandom = nullptr;
    }
  } else if (toRandom) {
    toRandom->move(this, dt);

    if ((package) && (package->getState() == Package::State::Stolen)) {
      package->setPosition(position);
      package->setDirection(direction);
    }
    
    if (toRandom->isCompleted()) {
      if (package) {
      package->setState(Package::State::Stolen);
      }
    delete toRandom;
    toRandom = nullptr;
    }
  }
}

void Minion::init() {
  if (model && model->scheduledDeliveries.size() > 0) {
    package = model->scheduledDeliveries.front();
    package->addObserver(this);
    // model->scheduledDeliveries.pop_front();
  }
}

void Minion::ObserverUpdate() {
  // if (model && model->scheduledDeliveries.size() > 0) {
  //   package = model->scheduledDeliveries.front();
  //   // package->addObserver(this);
  // //   // model->scheduledDeliveries.pop_front();
  // }
  if (package->getState() == Package::State::Stolen || package->getState() == Package::State::PickedUp) {
    Vector3 currentPosition = this->getPosition(); 
    Vector3 randPos = Vector3((-1400 + rand() % 1500), (240 + rand() % 600), (-800 + rand() % 800));
    toRandom = new AstarStrategy(currentPosition, randPos, model->getGraph());
  }
  else {
    Vector3 curr = this->getPosition();
    Vector3 packagePosition = package->getPosition();
    // Vector3 dest = package->getPosition();
    toPackage = new AstarStrategy(curr, packagePosition, model->getGraph());
  }
}
