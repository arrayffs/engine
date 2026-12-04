#pragma once

#include <Asset/AssetManager.h>

class BaseObject
{
protected:
  AssetIdentifier _asset_id{};
  glm::vec3 _position{  };
  bool _hoverable{ false };
public:
  BaseObject() = default;
  BaseObject(AssetIdentifier asset_id, bool hoverable = true)
    :_asset_id(asset_id), _hoverable(hoverable)
  { }

  void render(int u_position, int u_material);

  inline AssetIdentifier get_id() const { return _asset_id; }

  inline void set_position(glm::vec3 position) { _position = position; }
  inline glm::vec3 get_position() const { return _position; }
  
  inline bool is_hoverable() const { return _hoverable; }
  inline void set_hover(bool state) { _hoverable = state; }
};