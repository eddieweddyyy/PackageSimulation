#ifndef HELICOPTER_H_
#define HELICOPTER_H_

#include <vector>

#include "IEntity.h"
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
class Helicopter : public IEntity {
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
        * @brief Updates the helicopter's position
        * @param dt Delta time
        */
        void update(double dt);


    private:
        IStrategy* toRandom = nullptr;
};

#endif






// INCLUDED Helicopter.h File:

// #ifndef Helicopter_H_
// #define Helicopter_H_

// #include "IEntity.h"
// #include "IStrategy.h"

// class Helicopter : public IEntity {
//  public:
//   /**
//    * @brief Helicopter are created with a name
//    * @param obj JSON object containing the drone's information
//    */
//   Helicopter(JsonObject& obj);

//   ~Helicopter();

//   void update(double dt);

//  private:
//   IStrategy* movement = nullptr;
// };

// #endif
