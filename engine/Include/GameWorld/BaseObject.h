#pragma once

#include <Asset/AssetManager.h>

struct EntityProperties
{
  bool hoverable{ true };
  bool light_affects{ true };
};

struct ObjectTransforms
{
  int u_position;
  int u_scale;
  int u_light_affects;

  int program_id;
};

class BaseObject
{
protected:
  AssetIdentifier _asset_id{};

public:
  glm::vec3 _position{  };
  glm::vec3 _scale{  };

  EntityProperties _properties{ };

  BaseObject() = default;
  BaseObject(AssetIdentifier asset_id, EntityProperties properties = EntityProperties { })
    :_asset_id(asset_id), _properties(properties)
  { }

  void render(const ObjectTransforms& transforms);

  inline AssetIdentifier get_id() const { return _asset_id; }  
};