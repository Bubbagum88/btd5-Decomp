// Base of everything that has a place on the screen. CBasePositionableObject is in the binary, member names are ours.
#pragma once
#include "assert_reporter.h"
#include "matrix.h"
#include "vec2.h"
#include <boost/intrusive/list.hpp>

class CBasePositionableObject;
typedef boost::intrusive::list_base_hook<boost::intrusive::link_mode<boost::intrusive::auto_unlink> > ChildHook;

class CBasePositionableObject : public ChildHook {
public:
  typedef boost::intrusive::list<CBasePositionableObject, boost::intrusive::constant_time_size<false> > Children;

  CBasePositionableObject();                       // 0x75bca8
  virtual ~CBasePositionableObject();              // 0x75bdb4
  virtual void Draw(bool withChildren);                     // 0x75bee4
  virtual void Update(const float &dt) {}
  virtual void UpdateAll(const float &dt);         // 0x75bf78, with its children
  virtual bool HitTest(Vec2 at, float radius) {
    NKAssertReporter::Instance().Report("$BUILD/Framework/NewFramework/Graphics/Objects/BasePositionableObject.h",
                                        "virtual bool CBasePositionableObject::HitTest(CVec2, f32)", 153,
                                        "Fallen into blank base HitTest(CVec2, float)");
    return false;
  }
  virtual void AddChildFirst(CBasePositionableObject *child);                                     // 0x75c430
  virtual void InsertBefore(CBasePositionableObject *child, CBasePositionableObject *next);       // 0x75c4bc
  virtual void InsertAfter(CBasePositionableObject *child, CBasePositionableObject *previous);    // 0x75c578
  virtual void DeleteChildren();                   // 0x75c698
  virtual void MoveTo(Vec3 to) {
    position = to;
    MarkMoved();
  }
  virtual void MoveTo(Vec2 to) {
    position.x = to.x;
    position.y = to.y;
    MarkMoved();
  }
  virtual void MoveTo(float x, float y) {
    position.x = x;
    position.y = y;
    MarkMoved();
  }
  virtual void SetX(float x) {
    position.x = x;
    MarkMoved();
  }
  virtual void SetY(float y) {
    position.y = y;
    MarkMoved();
  }
  virtual void SetZ(float z) {
    position.z = z;
    MarkMoved();
  }
  virtual void MoveBy(Vec3 by) {
    position.x += by.x;
    position.y += by.y;
    position.z += by.z;
    MarkMoved();
  }
  virtual void MoveBy(Vec2 by) {
    position.x += by.x;
    position.y += by.y;
    MarkMoved();
  }
  virtual void MoveXBy(float x) {
    position.x += x;
    MarkMoved();
  }
  virtual void MoveYBy(float y) {
    position.y += y;
    MarkMoved();
  }
  virtual void MoveZBy(float z) {
    position.z += z;
    MarkMoved();
  }
  virtual void SetScale(float x, float y) {
    scale.x = x;
    scale.y = y;
    MarkMoved();
  }
  virtual void SetScale(Vec2 s) {
    scale = s;
    MarkMoved();
  }
  virtual void SetScaleX(float x) {
    scale.x = x;
    MarkMoved();
  }
  virtual void SetScaleY(float y) {
    scale.y = y;
    MarkMoved();
  }
  virtual void SetAngle(float degrees) {
    angle = degrees;
    MarkMoved();
  }
  virtual void SetSize(Vec2 s) {
    size = s;
    halfSize = size * 0.5f;
  }
  virtual void SetWidth(float width) {
    size.x = width;
    halfSize = size * 0.5f;
  }
  virtual void SetHeight(float height) {
    size.y = height;
    halfSize = size * 0.5f;
  }
  virtual void SetAnchor(int place) { anchor = place; }  // 2 = right or left edge, not traced
  virtual void SetAnchorY(int place) { anchorY = place; }
  virtual void SetAnchors(int x, int y) {
    anchor = x;
    anchorY = y;
  }
  virtual Vec3 GetPosition3() const { return position; }
  virtual const Vec2 &GetPosition() const { return (const Vec2 &)position; }
  virtual const float &GetX() const { return position.x; }
  virtual const float &GetY() const { return position.y; }
  virtual const float &GetZ() const { return position.z; }
  virtual Vec2 GetScaledSize() const { return Vec2(size.x * scale.x, size.y * scale.y); }
  virtual float GetScaledWidth() const { return size.x * scale.x; }
  virtual float GetScaledHeight() const { return size.y * scale.y; }
  virtual void MakeMatrix();                       // 0x75c068
  virtual void UpdateMatrix(bool parents);         // 0x75c0dc
  virtual void UpdateMatrices();                   // 0x75c15c, with its children
  virtual void UpdateVertices() {}
  virtual void SetScale(float s, bool canMirror);  // 0x75c704
  virtual void SetAlwaysMoves(bool b);             // 0x75c01c
  virtual void OnDeleteChildren() {}
  virtual void DrawChildren();                     // 0x75bf34

  void RemoveChild(CBasePositionableObject *child);  // 0x75be90
  const Matrix &GetMatrix() const;                 // 0x75bfcc
  // Recomputes this object's matrix and its children's before the next use.
  void MarkMoved();                                // 0x75bfd4
  Vec3 GetWorldPosition();                         // 0x75c1ac
  void SetParent(CBasePositionableObject *p, bool first);  // 0x75c1e8
  void AddChild(CBasePositionableObject *child);   // 0x75c304
  void SetParent(CBasePositionableObject *p);      // 0x75c390
  Vec2 GetScreenPosition() const;                  // 0x4c96b0
  void SetParentFirst(CBasePositionableObject *p);  // 0x75c398
  void RemoveChildren();                           // 0x75c634
  // The sum of the positions from the root to this one.
  Vec3 GetTotalPosition() const {
    Vec3 p;
    if (parent) {
      p = parent->GetTotalPosition() + GetPosition3();
    } else {
      p = GetPosition3();
    }
    return p;
  }
  Children &GetChildren() { return children; }
  CBasePositionableObject *GetParent() const { return parent; }
  bool IsSeen() const {
    if (parent && !parent->IsSeen()) return false;
    return visible;
  }
  const Vec2 &GetScale() const { return scale; }
  float GetScaledHalfWidth() const { return halfSize.x * scale.x; }
  float GetScaledHalfHeight() const { return halfSize.y * scale.y; }
  void TurnBy(float degrees) {
    angle += degrees;
    MarkMoved();
  }
  void SetAnchorAt(const Vec2 &v) { anchorAt = v; }
  void SetPosition(float x, float y) {
    position.x = x;
    position.y = y;
    MarkMoved();
  }

  static int matrixCount;    // 0xbd9880, matrices made

  bool visible;              // +0x18
private:
  bool unknown19;
protected:
  CBasePositionableObject *parent;          // +0x20
  Children children;         // +0x28
private:
  bool unknown38;
public:
  Vec2 size;                 // +0x3c
  Vec2 halfSize;             // +0x44
protected:
  Vec2 anchorAt;              // +0x4c, for anchors of kind 5
protected:
  Matrix matrix;             // +0x54
public:
  bool moved;                // +0x94
  bool alwaysMoves;          // +0x95
protected:
  int anchor, anchorY;       // +0x98
public:
  int id;                    // +0xa0
protected:
  int kind;                  // +0xa4, 2 lines, 3 loop, 5 fan, 0 textured triangles, 9 not drawn
private:
  void (*onDelete)();  // +0xa8
public:
  Vec3 position;             // +0xb0
  float angle;               // +0xbc, degrees
  Vec2 scale;                // +0xc0
};
