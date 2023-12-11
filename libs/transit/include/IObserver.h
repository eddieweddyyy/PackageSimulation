#ifndef OBSERVER_H_
#define OBSERVER_H_

#include "IEntity.h"

/**
 * @brief class for IObserver
 **/
class IObserver {
 public:
  /**
   * @brief A constructor for IObserver
   **/
  IObserver();

  /**
   * @brief A destructor for IObserver
   **/
  virtual ~IObserver() {}

  /**
   * @brief To update ff
   * @param 
   **/
  virtual void ObserverUpdate() = 0;

  protected:
    vector<auto> information;

};

#endif
