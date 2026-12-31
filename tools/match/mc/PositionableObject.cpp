// The base of everything placed on a map: a tree of objects with a transform each.
// CBasePositionableObject is in the binary, the member names are ours.
// MATCH 0xb6fdbc _ZN23CBasePositionableObjectC2Ev
// MATCH 0xb6fe94 _ZN23CBasePositionableObjectD2Ev
// NEAR  0xb7000c _ZN23CBasePositionableObject4DrawEi
// MATCH 0xb70064 _ZN23CBasePositionableObject12DrawChildrenEv
// MATCH 0xb700a8 _ZN23CBasePositionableObject9UpdateAllERKf
// MATCH 0xb7010c _ZN23CBasePositionableObject9MarkMovedEv
// MATCH 0xb70154 _ZN23CBasePositionableObject15SetStaysChangedEb
// MATCH 0xb701a8 _ZN23CBasePositionableObject15UpdateOwnMatrixEv
// MATCH 0xb70220 _ZN23CBasePositionableObject12UpdateMatrixEb
// MATCH 0xb702a8 _ZN23CBasePositionableObject14UpdateMatricesEv
// NEAR  0xb70340 _ZN23CBasePositionableObject9SetParentEPS_b
// MATCH 0xb70474 _ZN23CBasePositionableObject8AddChildEPS_
// MATCH 0xb70508 _ZN23CBasePositionableObject11UseMatrixOfEPS_
// MATCH 0xb70510 _ZN23CBasePositionableObject13AddChildFrontEPS_
// MATCH 0xb705a4 _ZN23CBasePositionableObject14AddChildBeforeEPS_S0_
// MATCH 0xb70660 _ZN23CBasePositionableObject13AddChildAfterEPS_S0_
// MATCH 0xb70728 _ZN23CBasePositionableObject14DeleteChildrenEv
// MATCH 0xb6ffe8 _ZN23CBasePositionableObjectD0Ev
#include "positionable.h"

extern int kMatricesBuilt;

CBasePositionableObject::CBasePositionableObject()
    : visible(true), unknown19(false), parent(0), unknown38(false), size(0, 0), halfSize(0, 0), unknown4c(0), unknown50(0),
      matrix(true), changed(true), staysChanged(false), unknown98(0), unknown9c(0), id(0), unknowna4(9), x(0), y(0), padb8(0),
      angle(0), scale(1, 1) {
  onDelete = 0;
}

CBasePositionableObject::~CBasePositionableObject() {
  if (onDelete) onDelete();
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->parent = 0;
  if (parent) {
    parent = 0;
    MarkMoved();
    unlink();
  }
}

void CBasePositionableObject::Draw(int pass) {
  if (!visible) return;
  UpdateMatrix(false);
  if (!(pass & 1)) return;
  DrawChildren();
}

void CBasePositionableObject::DrawChildren() {
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->Draw(1);
}

void CBasePositionableObject::UpdateAll(const float &dt) {
  Update(dt);
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->UpdateAll(dt);
}

void CBasePositionableObject::MarkMoved() {
  if (changed) return;
  changed = true;
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->MarkMoved();
}

void CBasePositionableObject::SetStaysChanged(bool on) {
  staysChanged = on;
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->SetStaysChanged(on);
}

void CBasePositionableObject::UpdateOwnMatrix() {
  if (!changed) return;
  ++kMatricesBuilt;
  matrix.Set(*(CVec2 *)&x, angle);
  if (scale.x != 1 || scale.y != 1) matrix.Scale(scale);
  changed = staysChanged;
}

void CBasePositionableObject::UpdateMatrix(bool force) {
  if (!changed) return;
  UpdateOwnMatrix();
  if (parent) {
    if (force || parent->changed) parent->UpdateMatrix(force);
    matrix = parent->matrix * matrix;
  }
}

void CBasePositionableObject::UpdateMatrices() {
  UpdateMatrix(false);
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->UpdateMatrices();
}

void CBasePositionableObject::SetParent(CBasePositionableObject *p, bool add) {
  if (parent == p) return;
  if (parent) {
    parent = 0;
    MarkMoved();
    unlink();
  }
  if (p) {
    if (add != false) {
      p->AddChildFront(this);
    } else {
      if (p->staysChanged) SetStaysChanged(true);
      if (parent) {
        parent = 0;
        MarkMoved();
        unlink();
      }
      parent = p;
      MarkMoved();
      p->children.push_back(*this);
    }
    if (p->staysChanged) SetStaysChanged(true);
  }
  MarkMoved();
}

void CBasePositionableObject::AddChild(CBasePositionableObject *child) {
  if (!child) return;
  if (staysChanged) child->SetStaysChanged(true);
  if (child->parent) {
    child->parent = 0;
    child->MarkMoved();
    child->unlink();
  }
  child->parent = this;
  child->MarkMoved();
  children.push_back(*child);
}

void CBasePositionableObject::UseMatrixOf(CBasePositionableObject *other) { SetParent(other, false); }

void CBasePositionableObject::AddChildFront(CBasePositionableObject *child) {
  if (!child) return;
  if (staysChanged) child->SetStaysChanged(true);
  if (child->parent) {
    child->parent = 0;
    child->MarkMoved();
    child->unlink();
  }
  child->parent = this;
  child->MarkMoved();
  children.push_front(*child);
}

void CBasePositionableObject::AddChildBefore(CBasePositionableObject *child, CBasePositionableObject *other) {
  if (!child) return;
  if (staysChanged) child->SetStaysChanged(true);
  if (child->parent) {
    child->parent = 0;
    child->MarkMoved();
    child->unlink();
  }
  child->parent = this;
  child->MarkMoved();
  for (Children::iterator i = children.begin(); i != children.end(); ++i) {
    if (&*i == other) {
      children.insert(i, *child);
      break;
    }
  }
}

void CBasePositionableObject::AddChildAfter(CBasePositionableObject *child, CBasePositionableObject *other) {
  if (!child) return;
  if (staysChanged) child->SetStaysChanged(true);
  if (child->parent) {
    child->parent = 0;
    child->MarkMoved();
    child->unlink();
  }
  child->parent = this;
  child->MarkMoved();
  for (Children::iterator i = children.begin(); i != children.end(); ++i) {
    if (&*i == other && ++i != children.end()) {
      children.insert(i, *child);
      break;
    }
  }
}

void CBasePositionableObject::DeleteChildren() {
  OnDeleteChildren();
  for (Children::iterator i = children.begin(); i != children.end();) {
    CBasePositionableObject *c = &*i;
    i = children.erase(i);
    c->DeleteChildren();
    delete c;
  }
}
