#include "MinionFactory.h"

IEntity* MinionFactory::CreateEntity(JsonObject& entity) {
  std::string type = entity["type"];
  if (type.compare("minion") == 0) {
    std::cout << "Minion Created" << std::endl;
    return new Minion(entity);
  }
  return nullptr;
}
