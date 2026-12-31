// Base of everything placed on a map. CBasePositionableObject is in the binary, member names are ours.
#pragma once
#include <boost/intrusive/list.hpp>
#include "mc_min.h"
#include "vec2.h"

class CBasePositionableObject;
typedef boost::intrusive::list_base_hook<boost::intrusive::link_mode<boost::intrusive::auto_unlink> > PositionableHook;

// A transform. The name is ours.
struct PositionMatrix {
  explicit PositionMatrix(bool identity);                  // 0xbed28c
  void Set(const CVec2 &at, float degrees);                // 0xbed3e8
  void Scale(const CVec2 &s);                              // 0xbedc08
  PositionMatrix operator*(const PositionMatrix &o) const;  // 0xbed894
  PositionMatrix &operator=(const PositionMatrix &o);      // 0xbed870
  float m[16];
};

class CBasePositionableObject : public PositionableHook {
public:
  typedef boost::intrusive::list<CBasePositionableObject, boost::intrusive::base_hook<PositionableHook>,
                                 boost::intrusive::constant_time_size<false> > Children;
  CBasePositionableObject();                // 0xb6fdbc
  virtual ~CBasePositionableObject();       // 0xb6fe94
  virtual void Draw(int pass);
  virtual void Update(const float &dt);
  virtual void UpdateAll(const float &dt);
  virtual bool Contains(CVec2 at, float scale);  // slot 5
  virtual void AddChildFront(CBasePositionableObject *child);
  virtual void AddChildBefore(CBasePositionableObject *child, CBasePositionableObject *other);
  virtual void AddChildAfter(CBasePositionableObject *child, CBasePositionableObject *other);
  virtual void DeleteChildren();
  virtual void vf10();
  virtual void MoveTo(CVec2 to);             // 0x65c688
  virtual void MoveTo(float x, float y);
  virtual void SetX(float x);
  virtual void SetY(float y);
  virtual void vf15();
  virtual void vf16();
  virtual void MoveBy(CVec2 by);
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void SetScale(float x, float y);
  virtual void SetScale(CVec2 s);            // 0x65c71c
  virtual void SetScaleX(float x);
  virtual void SetScaleY(float y);
  virtual void SetAngle(float degrees);     // 0x65c734
  virtual void vf26();
  virtual void vf27();
  virtual void vf28();
  virtual void SetAnchor(int place);         // 2 = right or left edge, not traced
  virtual void vf30();
  virtual void SetAnchors(int x, int y);     // slot 31, which numbers mean what isn't traced
  virtual void vf32();
  virtual const CVec2 &GetPosition() const;
  virtual const float &GetX() const;
  virtual const float &GetY() const;
  virtual void vf36();
  virtual void vf37();
  virtual void vf38();
  virtual void vf39();
  virtual void UpdateOwnMatrix();
  virtual void UpdateMatrix(bool force);
  virtual void UpdateMatrices();
  virtual void vf43();
  virtual void vf44();
  virtual void SetStaysChanged(bool on);
  virtual void OnDeleteChildren();
  virtual void DrawChildren();

  CVec2 GetWorldPosition() const;            // 0x888134
  // Recomputes this object's matrix and its children's before the next use.
  void MarkMoved();                         // 0xb7010c
  void AddChild(CBasePositionableObject *child);     // 0xb70474
  void UseMatrixOf(CBasePositionableObject *other);  // 0xb70508
  void SetParent(CBasePositionableObject *p, bool add);  // 0xb70340
  void SetPosition(float x_, float y_) {
    x = x_;
    y = y_;
    MarkMoved();
  }

public:
  bool visible;              // +0x18
  bool unknown19;
  CBasePositionableObject *parent;          // +0x20
  Children children;         // +0x28
  bool unknown38;
  CVec2 size;                 // +0x3c
  CVec2 halfSize;             // +0x44
  int unknown4c, unknown50;
  PositionMatrix matrix;     // +0x54
  bool changed;              // +0x94
  bool staysChanged;         // +0x95
  int unknown98, unknown9c;
  int id;                    // +0xa0
  int unknowna4;
  void (*onDelete)();  // +0xa8
  float x, y;                // +0xb0
  float padb8;
  float angle;               // +0xbc, degrees
  CVec2 scale;                // +0xc0
};
