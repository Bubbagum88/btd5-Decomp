// BTD5
// MATCH 0x3610b8 _ZN23CBasePositionableObject6UpdateERKf
// MATCH 0x3610bc _ZN23CBasePositionableObject7HitTestE4Vec2f
// MATCH 0x3610f0 _ZN23CBasePositionableObject6MoveToE4Vec3
// MATCH 0x361100 _ZN23CBasePositionableObject6MoveToE4Vec2
// MATCH 0x36110c _ZN23CBasePositionableObject6MoveToEff
// MATCH 0x361118 _ZN23CBasePositionableObject4SetXEf
// MATCH 0x361120 _ZN23CBasePositionableObject4SetYEf
// MATCH 0x361128 _ZN23CBasePositionableObject4SetZEf
// MATCH 0x361130 _ZN23CBasePositionableObject6MoveByE4Vec3
// MATCH 0x361150 _ZN23CBasePositionableObject6MoveByE4Vec2
// MATCH 0x361164 _ZN23CBasePositionableObject7MoveXByEf
// MATCH 0x361174 _ZN23CBasePositionableObject7MoveYByEf
// MATCH 0x361184 _ZN23CBasePositionableObject7MoveZByEf
// MATCH 0x361194 _ZN23CBasePositionableObject8SetScaleEff
// MATCH 0x3611a0 _ZN23CBasePositionableObject8SetScaleE4Vec2
// MATCH 0x3611ac _ZN23CBasePositionableObject9SetScaleXEf
// MATCH 0x3611b4 _ZN23CBasePositionableObject9SetScaleYEf
// MATCH 0x3611bc _ZN23CBasePositionableObject8SetAngleEf
// MATCH 0x3611c4 _ZN23CBasePositionableObject7SetSizeE4Vec2
// MATCH 0x3611e4 _ZN23CBasePositionableObject8SetWidthEf
// MATCH 0x361200 _ZN23CBasePositionableObject9SetHeightEf
// MATCH 0x36121c _ZN23CBasePositionableObject9SetAnchorEi
// MATCH 0x361224 _ZN23CBasePositionableObject10SetAnchorYEi
// MATCH 0x36122c _ZN23CBasePositionableObject10SetAnchorsEii
// MATCH 0x361234 _ZNK23CBasePositionableObject12GetPosition3Ev
// MATCH 0x361240 _ZNK23CBasePositionableObject11GetPositionEv
// MATCH 0x361248 _ZNK23CBasePositionableObject4GetXEv
// MATCH 0x361250 _ZNK23CBasePositionableObject4GetYEv
// MATCH 0x361258 _ZNK23CBasePositionableObject4GetZEv
// MATCH 0x361260 _ZNK23CBasePositionableObject13GetScaledSizeEv
// MATCH 0x361274 _ZNK23CBasePositionableObject14GetScaledWidthEv
// MATCH 0x361284 _ZNK23CBasePositionableObject15GetScaledHeightEv
// MATCH 0x361294 _ZN23CBasePositionableObject14UpdateVerticesEv
// MATCH 0x361298 _ZN23CBasePositionableObject16OnDeleteChildrenEv
// MATCH 0x75bb6c _GLOBAL__sub_I_BasePositionableObject.cpp
// MATCH 0x75bca8 _ZN23CBasePositionableObjectC2Ev
// MATCH 0x75bd70 _ZN5boost9intrusive9list_implINS0_8bhtraitsI23CBasePositionableObjectNS0_16list_node_traitsIPvEELNS0_14link_mode_typeE2ENS0_7dft_tagELj1EEEmLb0EvED2Ev
// MATCH 0x75bdb4 _ZN23CBasePositionableObjectD2Ev
// MATCH 0x75be90 _ZN23CBasePositionableObject11RemoveChildEPS_
// MATCH 0x75becc _ZN23CBasePositionableObjectD0Ev
// MATCH 0x75bee4 _ZN23CBasePositionableObject4DrawEb
// MATCH 0x75bf34 _ZN23CBasePositionableObject12DrawChildrenEv
// MATCH 0x75bf78 _ZN23CBasePositionableObject9UpdateAllERKf
// MATCH 0x75bfd4 _ZN23CBasePositionableObject9MarkMovedEv
// MATCH 0x75c01c _ZN23CBasePositionableObject14SetAlwaysMovesEb
// MATCH 0x75c068 _ZN23CBasePositionableObject10MakeMatrixEv
// MATCH 0x75c0dc _ZN23CBasePositionableObject12UpdateMatrixEb
// MATCH 0x75c15c _ZN23CBasePositionableObject14UpdateMatricesEv
// MATCH 0x75c1ac _ZN23CBasePositionableObject16GetWorldPositionEv
// MATCH 0x75c1e8 _ZN23CBasePositionableObject9SetParentEPS_b
// MATCH 0x75c304 _ZN23CBasePositionableObject8AddChildEPS_
// MATCH 0x75c398 _ZN23CBasePositionableObject14SetParentFirstEPS_
// MATCH 0x75c430 _ZN23CBasePositionableObject13AddChildFirstEPS_
// MATCH 0x75c4bc _ZN23CBasePositionableObject12InsertBeforeEPS_S0_
// MATCH 0x75c578 _ZN23CBasePositionableObject11InsertAfterEPS_S0_
// MATCH 0x75c634 _ZN23CBasePositionableObject14RemoveChildrenEv
// MATCH 0x75c698 _ZN23CBasePositionableObject14DeleteChildrenEv
// MATCH 0x75c704 _ZN23CBasePositionableObject8SetScaleEfb
// Position, angle and scale of everything on the screen, and what hangs on it.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "positionable.h"

int CBasePositionableObject::matrixCount = 0;

CBasePositionableObject::CBasePositionableObject()
    : visible(true), unknown19(false), parent(0), unknown38(false), size(0, 0), halfSize(0, 0), anchorAt(0, 0),
      matrix(true), moved(true), alwaysMoves(false), anchor(0), anchorY(0), id(0), kind(9), onDelete(0),
      position(0, 0, 0), angle(0), scale(1, 1) {}

CBasePositionableObject::~CBasePositionableObject() {
  if (onDelete) onDelete();
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->parent = 0;
  if (parent) parent->RemoveChild(this);
}

void CBasePositionableObject::RemoveChild(CBasePositionableObject *child) {
  if (child) {
    child->parent = 0;
    child->MarkMoved();
    child->unlink();
  }
}

void CBasePositionableObject::Draw(bool withChildren) {
  if (visible) {
    UpdateMatrix(false);
    if (withChildren) DrawChildren();
  }
}

void CBasePositionableObject::DrawChildren() {
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->Draw(true);
}

void CBasePositionableObject::UpdateAll(const float &dt) {
  Update(dt);
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->UpdateAll(dt);
}

const Matrix &CBasePositionableObject::GetMatrix() const { return matrix; }

void CBasePositionableObject::MarkMoved() {
  if (!moved) {
    moved = true;
    for (Children::iterator i = children.begin(); i != children.end(); ++i) i->MarkMoved();
  }
}

void CBasePositionableObject::SetAlwaysMoves(bool b) {
  alwaysMoves = b;
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->SetAlwaysMoves(b);
}

void CBasePositionableObject::MakeMatrix() {
  if (moved) {
    ++matrixCount;
    matrix.Set(position, angle);
    if (scale.x != 1 || scale.y != 1) matrix.Scale(scale);
    moved = alwaysMoves;
  }
}

void CBasePositionableObject::UpdateMatrix(bool parents) {
  if (moved) {
    MakeMatrix();
    if (parent) {
      if (parents || parent->moved) parent->UpdateMatrix(parents);
      matrix = parent->matrix * matrix;
    }
  }
}

void CBasePositionableObject::UpdateMatrices() {
  UpdateMatrix(false);
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->UpdateMatrices();
}

Vec3 CBasePositionableObject::GetWorldPosition() {
  UpdateMatrix(false);
  return matrix * Vec3(0, 0, 0);
}

void CBasePositionableObject::SetParent(CBasePositionableObject *p, bool first) {
  if (parent == p) return;
  if (parent) parent->RemoveChild(this);
  if (p) {
    if (first) p->AddChildFirst(this);
    else p->AddChild(this);
    if (p->alwaysMoves) SetAlwaysMoves(true);
  }
  MarkMoved();
}

void CBasePositionableObject::AddChild(CBasePositionableObject *child) {
  if (child) {
    if (alwaysMoves) child->SetAlwaysMoves(true);
    if (child->parent) child->parent->RemoveChild(child);
    child->parent = this;
    child->MarkMoved();
    children.push_back(*child);
  }
}

void CBasePositionableObject::SetParent(CBasePositionableObject *p) { SetParent(p, false); }

void CBasePositionableObject::SetParentFirst(CBasePositionableObject *p) {
  if (parent == p) return;
  if (parent) parent->RemoveChild(this);
  if (p) {
    p->AddChildFirst(this);
    if (p->alwaysMoves) SetAlwaysMoves(true);
  }
  MarkMoved();
}

void CBasePositionableObject::AddChildFirst(CBasePositionableObject *child) {
  if (child) {
    if (alwaysMoves) child->SetAlwaysMoves(true);
    if (child->parent) child->parent->RemoveChild(child);
    child->parent = this;
    child->MarkMoved();
    children.push_front(*child);
  }
}

void CBasePositionableObject::InsertBefore(CBasePositionableObject *child, CBasePositionableObject *next) {
  if (child) {
    if (alwaysMoves) child->SetAlwaysMoves(true);
    if (child->parent) child->parent->RemoveChild(child);
    child->parent = this;
    child->MarkMoved();
    for (Children::iterator i = children.begin(); i != children.end(); ++i) {
      if (&*i == next) {
        children.insert(i, *child);
        return;
      }
    }
  }
}

// Never ends when `previous` is the last child: the search steps over the end and starts again.
void CBasePositionableObject::InsertAfter(CBasePositionableObject *child, CBasePositionableObject *previous) {
  if (child) {
    if (alwaysMoves) child->SetAlwaysMoves(true);
    if (child->parent) child->parent->RemoveChild(child);
    child->parent = this;
    child->MarkMoved();
    for (Children::iterator i = children.begin(); i != children.end(); ++i) {
      if (&*i == previous) {
        ++i;
        if (i != children.end()) {
          children.insert(i, *child);
          return;
        }
      }
    }
  }
}

void CBasePositionableObject::RemoveChildren() {
  for (Children::iterator i = children.begin(); i != children.end(); ++i) {
    i->parent = 0;
    i->MarkMoved();
  }
  children.clear();
}

void CBasePositionableObject::DeleteChildren() {
  OnDeleteChildren();
  for (Children::iterator i = children.begin(); i != children.end();) {
    CBasePositionableObject *child = &*i;
    i = children.erase(i);
    child->DeleteChildren();
    delete child;
  }
}

void CBasePositionableObject::SetScale(float s, bool canMirror) {
  if (s < 0 && !canMirror) s = 0;
  SetScale(Vec2(s, s));
}
