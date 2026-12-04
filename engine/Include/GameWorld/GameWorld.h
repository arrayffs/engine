#pragma once

#include "BaseObject.h"
#include <Lighting/LightSource.h>

class GameWorld
{
protected:
public:
  std::vector<BaseObject*> _objects;
  LightSource _sun = LightSource { glm::vec3(0.f, 5.f, 0.f), 10.f };

  GameWorld() = default;
  ~GameWorld()
  {
    for (auto p : _objects)
      delete[] p;
  }

  BaseObject* add_object(AssetIdentifier asset, glm::vec3 position)
  {
    BaseObject* object = new BaseObject(asset);
    object->set_position(position);

    _objects.push_back(object);
    return object;
  }

  void remove_object(size_t idx)
  {
    delete[] _objects[idx];
    _objects.erase(_objects.begin() + idx);
  }
};