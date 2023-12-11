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

void Helicopter::ObserverUpdate() {
  std::optional<vector<double>> timeInfo;
  try {
        timeInfo.emplace(information.begin(), information.end());
        std::vector<double> data = timeInfo.value();
        for(double time : data) {
          if(time >= this.getMaxTime()) {
            this.packageStorage //TODO
          }
        }

    } catch (const std::bad_cast& e) {
        std::cerr << "Conversion to std::vector<double> failed: " << e.what() << '\n';
    }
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

double Helicopter::getMaxTime() {
  return this->maxTime;
}
