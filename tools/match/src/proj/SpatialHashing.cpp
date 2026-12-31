// BTD5
// MATCH 0x70c720 __cxx_global_array_dtor
// MATCH 0x70c844 __cxx_global_array_dtor.25
// MATCH 0x70c968 _GLOBAL__sub_I_SpatialHashing.cpp
// MATCH 0x70cbe8 _ZN15CSpatialHashingC2Ei
// MATCH 0x70cc88 _ZN15CSpatialHashing5SplitEP13PartitionCelli
// MATCH 0x70ce7c _ZN15CSpatialHashing4FindEP13PartitionCellRK4Vec2
// MATCH 0x70cf8c _ZNSt6__ndk14listIP23CBasePositionableObjectNS_9allocatorIS2_EEE6removeERKS2_
// MATCH 0x70d1ac _ZN15CSpatialHashing5MovedEP18CPartitionedObject
// MATCH 0x70d244 _ZN15CSpatialHashing5AddedEP18CPartitionedObject
// Splits the screen into quarters, and those again, so that a search only looks at what is near.
// CSpatialHashing and IPartitionListener are in the binary, the other names are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "geometry.h"
#include "positionable.h"
#include "task.h"
#include <list>

struct PartitionCell;
class CPartitionedObject : public CBasePositionableObject {
public:
  PartitionCell *cell;                // +0xc8
};

struct PartitionCell {
  PartitionCell(unsigned x, unsigned y, unsigned width, unsigned height, int index)
      : children(), parent(0), at(x, y), size(width, height), index(index) {}
  PartitionCell *children[4];
  PartitionCell *parent;                     // +0x20
  std::list<CBasePositionableObject *> objects;  // +0x28
  Vec2 at, size;                             // +0x40
  int index;                                 // +0x50, in the parent, 4 = has none
};

class IPartitionListener {
public:
  virtual void Added(CPartitionedObject *object) = 0;
  virtual void Moved(CPartitionedObject *object) = 0;
};

class CSpatialHashing : public IPartitionListener {
public:
  CSpatialHashing(int depth);
  ~CSpatialHashing();
  virtual void Added(CPartitionedObject *object) {}
  virtual void Moved(CPartitionedObject *object);
  void Split(PartitionCell *cell, int depth);
  PartitionCell *Find(PartitionCell *cell, const Vec2 &at);

  PartitionCell *root;                // +0x8
};

CSpatialHashing::CSpatialHashing(int depth) {
  root = new PartitionCell(0, 0, CScreen::Get()->width, CScreen::Get()->height, 4);
  Split(root, depth);
}

// `size` is used as if it was the other corner, which only is true for cells at 0, 0.
void CSpatialHashing::Split(PartitionCell *cell, int depth) {
  Vec2 at = cell->at;
  Vec2 half = (cell->size - at) * 0.5f;
  cell->children[0] = new PartitionCell(at.x, at.y, half.x, half.y, 0);
  cell->children[1] = new PartitionCell(at.x + half.x, at.y, half.x, half.y, 1);
  cell->children[2] = new PartitionCell(at.x, at.y + half.y, half.x, half.y, 2);
  cell->children[3] = new PartitionCell(at.x + half.x, at.y + half.y, half.x, half.y, 3);
  for (int i = 0; i < 4; ++i) cell->children[i]->parent = cell;
  if (--depth == 0) return;
  for (int i = 0; i < 4; ++i) Split(cell->children[i], depth);
}

CSpatialHashing::~CSpatialHashing() {}

// A child only counts when the search in it finds nothing, so this gives 0 for every second level.
PartitionCell *CSpatialHashing::Find(PartitionCell *cell, const Vec2 &at) {
  for (int i = 0; i < 4; ++i) {
    if (cell->children[i] && IsInRect(at, cell->children[i]->at, cell->children[i]->size)) {
      if (!Find(cell->children[i], at)) return cell->children[i];
    }
  }
  return 0;
}

void CSpatialHashing::Moved(CPartitionedObject *object) {
  if (!object->cell->parent) return;
  object->cell->objects.remove(object);
  PartitionCell *cell = Find(object->cell, object->GetPosition());
  cell->objects.push_back(object);
  object->cell = cell;
}
