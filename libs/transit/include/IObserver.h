#ifndef OBSERVER_H_
#define OBSERVER_H_

#include "IEntity.h"

/**
 * @brief Observer interface
 **/
class IObserver {
 public:
  /**
   * @brief destructor
   **/
  virtual ~IObserver() = default;
  
  /**
   * @brief To update observers' behavior based on
   * subject's condition
   **/
  virtual void ObserverUpdate() = 0;
};

#endif
