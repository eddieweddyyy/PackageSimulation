#ifndef MINION_H_
#define MINION_H_

#include <vector>

#include "IEntity.h"
#include "IStrategy.h"
#include "math/vector3.h"
#include "IObserver.h"
#include "Package.h"

class Package;

/**
 * @class Minions
 * @brief Represents a minion in a physical system. Minion moves using euler
 * integration based on a specified velocity and direction with boundaries:
 * -1400 < x < 1500
 *  240  < y < 300
 * -800  < z < 800
 */
class Minion : public IEntity, public IObserver {
    public: 
        /**
        * @brief Minion is created with a name
        * @param obj JSON object containing the drone's information
        */
        Minion(JsonObject& obj);

        /**
        * @brief Destructor
        */
        ~Minion();
        
        /**
        * @brief Updates the Minion's position
        * @param dt Delta time
        */
        void update(double dt);

        /**
        * @brief Observes package and sets the strategy toRandom
        *   to either move randomly or move towards the package
        */
        void ObserverUpdate();

        void init();

    private:
        // bool available = false;
        IStrategy* toRandom = nullptr;
        IStrategy* toPackage = nullptr;
        // IStrategy* toFinalDestination = nullptr;
        Package* package = nullptr;
};

#endif