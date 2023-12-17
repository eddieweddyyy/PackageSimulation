#ifndef MINION_FACTORY_H
#define MINION_FACTORY_H

#include <vector>

#include "IEntityFactory.h"
#include "Minion.h"

/**
 *@brief Package Minion to produce Dragon class.
 **/
class MinionFactory : public IEntityFactory {
 public:
  /**
   * @brief Destructor for MinionsFactory class.
   **/
  virtual ~MinionFactory() {}

  /**
   * @brief Creates entity using the given JSON object, if possible.
   * @param entity - JsonObject to be used to create the new entity.
   * @return Entity that was created if it was created successfully, or a
   *nullpointer if creation failed.
   **/
  IEntity* CreateEntity(JsonObject& entity);
};

#endif
