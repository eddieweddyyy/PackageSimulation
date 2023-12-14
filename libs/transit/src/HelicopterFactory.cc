#include "HelicopterFactory.h"

IEntity* HelicopterFactory::CreateEntity(JsonObject& entity) {
  std::string type = entity["type"];
  if (type.compare("helicopter") == 0) {
    std::cout << "Helicopter Created" << std::endl;
    // model->helicopter = new Helicopter(entity);
    // return model->helicopter;
    return new Helicopter(entity);
  }
  return nullptr;
}
