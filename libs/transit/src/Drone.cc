#define _USE_MATH_DEFINES
#include "Drone.h"

#include <cmath>
#include <limits>

#include "AstarStrategy.h"
#include "BeelineStrategy.h"
#include "DfsStrategy.h"
#include "BfsStrategy.h"
#include "DijkstraStrategy.h"
#include "JumpDecorator.h"
#include "SpinDecorator.h"

#include "Package.h"
#include "SimulationModel.h"

using State = Package::State;

Drone::Drone(JsonObject& obj) : IEntity(obj) {
  available = true;
}

Drone::~Drone() {
  if (toPackage) delete toPackage;
  if (toFinalDestination) delete toFinalDestination;
}

void Drone::getNextDelivery() {
  if (model && model->scheduledDeliveries.size() > 0) {
    package = model->scheduledDeliveries.front();
    model->scheduledDeliveries.pop_front();
    if (package) {
      package->packageCreated();
    }
    if (package->getState() == State::WaitingDrone) { //if the drone is picked 
      available = false;
      // pickedUp = false;

      Vector3 packagePosition = package->getPosition();
      Vector3 finalDestination = package->getDestination();

      toPackage = new BeelineStrategy(position, packagePosition);

      std::string strat = package->getStrategyName();
      if (strat == "astar") {
        toFinalDestination =
          new JumpDecorator(
            new AstarStrategy(
              packagePosition,
              finalDestination,
              model->getGraph()));
      } else if (strat == "dfs") {
        toFinalDestination =
          new SpinDecorator(
            new JumpDecorator(
              new DfsStrategy(
                packagePosition,
                finalDestination,
                model->getGraph())));
      } else if (strat == "bfs") {
        toFinalDestination =
          new SpinDecorator(
            new SpinDecorator(
              new BfsStrategy(
                packagePosition,
                finalDestination,
                model->getGraph())));
      } else if (strat == "dijkstra") {
        toFinalDestination =
          new JumpDecorator(
            new SpinDecorator(
              new DijkstraStrategy(
                packagePosition,
                finalDestination,
                model->getGraph())));
      } else {
        toFinalDestination = new BeelineStrategy(
          packagePosition,
          finalDestination);
      }
    }
  }
}

void Drone::update(double dt) {
  if (available) {
    getNextDelivery();
  }
  if ((package) && (
    (package->getState() == State::WaitingHelicopter)
      || (package->getState() == State::Stolen))) {
    available = true;
    package = nullptr;
    if (toPackage) {
      delete toPackage;
      toPackage = nullptr;
    }
    if (toFinalDestination) {
      delete toFinalDestination;
      toFinalDestination = nullptr;
    }
  }

  if (toPackage) {
    toPackage->move(this, dt);
    package->checkTimeLimitExceeded();

    if (toPackage->isCompleted()) {
      delete toPackage;
      toPackage = nullptr;
      // pickedUp = true;
      package->setState(State::PickedUp);
    }
  } else if (toFinalDestination) {
    toFinalDestination->move(this, dt);

    if ((package) && (package->getState() == State::PickedUp)) {
      package->setPosition(position);
      package->setDirection(direction);
    }

    if (toFinalDestination->isCompleted()) {
      delete toFinalDestination;
      toFinalDestination = nullptr;
      package->setState(State::Delivered);
      package->handOff();
      package = nullptr;
      available = true;
    }
  }
} 