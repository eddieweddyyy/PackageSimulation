#ifndef HELICOPTER_H_
#define HELICOPTER_H_

#include <vector>

#include "IEntity.h"
#include "IObserver.h"
#include "Package.h"
#include "IStrategy.h"
#include "math/vector3.h"

/**
 * @class Helicopter
 * @brief Represents a helicopter in a physical system. helicopter moves using euler
 * integration based on a specified velocity and direction with boundaries:
 * -1400 < x < 1500
 *  240  < y < 600
 * -800  < z < 800
 */
class Helicopter : public IEntity, public IObserver {
    public: 
        /**
        * @brief Helicopters are created with a name
        * @param obj JSON object containing the drone's information
        */
        Helicopter(JsonObject& obj);

        /**
        * @brief Destructor
        */
        ~Helicopter();
        
        /**
        * @brief Observes the drone and updates ____________________
        */
        void ObserverUpdate();
        
        /**
        * @brief Updates the helicopter's position
        * @param dt Delta time
        */
        void update(double dt);
        
    private:
        IStrategy* toRandom = nullptr;
        std::vector<Package*> packages;
};

#endif
