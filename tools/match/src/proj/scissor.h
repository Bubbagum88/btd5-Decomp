// Draws its children only inside a rectangle. The class name is in the binary, member names are ours.
#pragma once
#include "positionable.h"
#include "render_system.h"




class CScissorObject : public CBasePositionableObject {
public:
  CScissorObject(const Vec2 &at, const Vec2 &size);   // 0x82d0b4
  virtual void Draw(bool children);                   // 0x82d0fc
private:
  Vec2 at, size;                                      // +0xc8
  bool cuts, moves;                                   // +0xd8, the rectangle moves with the object
};
