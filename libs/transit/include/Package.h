#ifndef PACKAGE_H
#define PACKAGE_H

#include <vector>

#include "IEntity.h"
#include "IObserver.h"
#include "math/vector3.h"
#include "util/json.h"
#include "Subject.h"

class Robot;

class Package : public IEntity, public Subject {
 public:
  /**
   * @brief Constructor
   * @param obj JSON object containing the package's information
   */
  Package(JsonObject& obj);

  /**
   * @brief Gets the Package's destination
   * @return The Package's destination
   */
  Vector3 getDestination() const;

  /**
   * @brief Returns the name of the strategy for this package
   * @returns String name of strategy
   */
  std::string getStrategyName() const;

  /**
   * @brief Set the Strategy Name
   * @param strategyName_ Strategy name
   */
  void setStrategyName(std::string strategyName_);

  /**
   * @brief Updates the Package
   * @param dt difference in time since last update
   */
  void update(double dt);

  /**
   * @brief Sets the attributes for delivery
   * @param owner Robot for the package to be delivered to
   */
  void initDelivery(Robot* owner);

  /**
   * @brief Gives the robot/owner this package
   */
  void handOff();

  /** 
  * @brief gets the time of the package's creation
  * @return a time_t object 
  */
  time_t getCreationTime();

  /** 
  * @brief sets the time of the package's creation 
  * @param[in] t a time_t object
  */
  void setCreationTime(time_t t);

  /** 
  * @brief Checks whether the time limit for waiting to be picked up
  * is exceeded;  sends a notification to the entities observing it 
  */
  void checkTimeLimitExceeded();

  bool requiresDelivery = true;

  /** 
  * @brief This function will notify the observers that the package 
    has been created
  */
  void packageCreated();
  
  /** 
  @brief Sets the state of the package and is, 
    in a way, the "notification" for the entities 
    observing it
  */
  enum class State { WaitingDrone,
    WaitingHelicopter, Stolen, PickedUp, Delivered };

  /** 
  * @brief Sets the state of the package
  * @param[out] newState a State object which describes the state of the package
  */
  void setState(State newState);

  /** 
  * @brief Gets the current state of the package
  * @return a State object
  */
  State getState();

 private:
  State state = State::WaitingDrone;
  Vector3 destination;
  std::string strategyName;
  Robot* owner = nullptr;
  time_t creationTime;
};

#endif  // PACKAGE_H
