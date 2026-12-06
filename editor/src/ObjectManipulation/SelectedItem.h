#pragma once

#include <GameWorld/GameWorld.h>

class SelectedItem
{
private:
  BaseObject* _item{};
  BaseObject* _controls[3]{ };
  size_t _control_gw_idx[3]{ };

  inline static AssetIdentifier _asset;
public:
  SelectedItem(BaseObject* item);
  ~SelectedItem();

  void poll();
};