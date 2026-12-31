// Base of everything placed on a map. CBasePositionableObject is in the binary, member names are ours.
#pragma once
#include "mc_min.h"
#include "vec2.h"
#include <boost/intrusive/list.hpp>

struct Vec3 {
  float x, y, z;
};

class CBasePositionableObject;
typedef boost::intrusive::list_base_hook<boost::intrusive::link_mode<boost::intrusive::auto_unlink> > ChildHook;

class CBasePositionableObject : public ChildHook {
public:
  typedef boost::intrusive::list<CBasePositionableObject, boost::intrusive::constant_time_size<false> > Children;

  CBasePositionableObject();                // 0xb6fdbc
  virtual ~CBasePositionableObject();       // 0xb6fe94
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);
  virtual void UpdateTree(const float &dt);  // this and its children, a guess
  virtual bool HitTest(Vec2 at, float radius);
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void DeleteChildren();
  virtual void vf10();
  virtual void MoveTo(Vec2 to);             // 0x65c688
  virtual void MoveTo(float x, float y);
  virtual void SetX(float x);
  virtual void SetY(float y);
  virtual void vf15();
  virtual void vf16();
  virtual void MoveBy(Vec2 by);
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void SetScale(float x, float y);
  virtual void SetScale(Vec2 s);            // 0x65c71c
  virtual void SetScaleX(float x);
  virtual void SetScaleY(float y);
  virtual void SetAngle(float degrees);     // 0x65c734
  virtual void SetSize(Vec2 s);
  virtual void SetWidth(float width);
  virtual void SetHeight(float height);
  virtual void SetAnchor(int place);         // 2 = right or left edge, not traced
  virtual void SetAnchorY(int place);
  virtual void SetAnchors(int x, int y);
  virtual void vf32();
  virtual const Vec2 &GetPosition() const;
  virtual const float &GetX() const;
  virtual const float &GetY() const;
  virtual void vf36();
  virtual Vec2 GetScaledSize() const;
  virtual float GetWidth();
  virtual float GetHeight();
  virtual void vf40();
  virtual void UpdateMatrix(int pass);
  virtual void vf42();
  virtual void vf43();
  virtual void SetScale(float s, bool canMirror);  // 0x75c704
  virtual void vf45();
  virtual void vf46();
  virtual void vf47();

  Vec2 GetWorldPosition() const;            // 0x888134
  struct Vec3 GetTotalPosition() const;     // 0x361010, with the positions of its parents
  // Recomputes this object's matrix and its children's before the next use.
  float GetScaledWidth() const { return halfSize.x * scale.x; }
  float GetScaledHeight() const { return halfSize.y * scale.y; }
  void SetVisible(bool v) { visible = v; }
  const struct Matrix &GetMatrix() const;   // 0x75bfcc
  void MarkMoved();                         // 0xb7010c
  void AddChild(CBasePositionableObject *child);     // 0xb70474
  void UseMatrixOf(CBasePositionableObject *other);  // 0xb70508
  // On the screen, with the positions of its parents.
  Vec2 GetScreenPosition() const {
    if (parent) return parent->GetScreenPosition() + GetPosition();
    return GetPosition();
  }
  void SetPosition(float x_, float y_) {
    x = x_;
    y = y_;
    MarkMoved();
  }

  bool visible;              // +0x18
private:
  char pad19[7];
public:
  CBasePositionableObject *parent;          // +0x20
  Children children;         // +0x28
  bool unknown38;
  Vec2 size;                 // +0x3c
  Vec2 halfSize;             // +0x44
  Vec2 anchorAt;             // +0x4c
  float matrix[16];          // +0x54
  bool moved, alwaysMoves;   // +0x94
  unsigned anchor, anchorY;  // +0x98
  int id;                    // +0xa0
private:
  char pada4[0xc];
public:
  float x, y;                // +0xb0
  float padb8;
  float angle;               // +0xbc, degrees
  Vec2 scale;                // +0xc0
};
