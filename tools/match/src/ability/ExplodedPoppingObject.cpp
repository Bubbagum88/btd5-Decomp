// CExplodedPoppingObject: a group of popping objects that come one after the other.
// MATCH 0x4e63d4 _GLOBAL__sub_I_ExplodedPoppingObject.cpp
// MATCH 0x4e6920 _ZN22CExplodedPoppingObjectC2EP19CGameSystemPointersNS_5OrderE8PopState15TRANSITION_TYPES4_ff
// MATCH 0x4e69cc _ZN22CExplodedPoppingObjectD2Ev
// MATCH 0x4e69fc _ZN22CExplodedPoppingObjectD0Ev
// MATCH 0x4e6a34 _ZN22CExplodedPoppingObject6UpdateERKf
// MATCH 0x4e6a90 _ZN22CExplodedPoppingObject4ShowEv
// MATCH 0x4e6aa0 _ZN22CExplodedPoppingObject4ShowEf
// MATCH 0x4e6d2c _ZN22CExplodedPoppingObject4HideEv
// MATCH 0x4e6d3c _ZN22CExplodedPoppingObject4HideEf
// MATCH 0x4e6fd8 _ZN22CExplodedPoppingObject8SetStateE8PopState
// MATCH 0x4e70cc _ZN22CExplodedPoppingObject3AddEP14CPoppingObject
// MATCH 0x4e71f4 _ZN22CExplodedPoppingObject4WrapEP23CBasePositionableObject
// MATCH 0x4e72b0 _ZNSt6__ndk124uniform_int_distributionIlEclINS_12__rs_defaultEEElRT_RKNS1_10param_typeE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/easing_names.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include <algorithm>
#include "popping.h"

struct ScreenSize { int width, height; };
ScreenSize *GetScreen();                       // 0x7a4e2c

CExplodedPoppingObject::CExplodedPoppingObject(CGameSystemPointers *s, Order order, PopState state, TRANSITION_TYPE in,
                                               TRANSITION_TYPE out, float spread, float seconds)
    : CPoppingObject(s, state, in, out, seconds), order(order), spread(spread), centre(0, 0) {
  scale = Vec2(1, 1);
  MarkMoved();
  SetState(state);
}
CExplodedPoppingObject::~CExplodedPoppingObject() {}
void CExplodedPoppingObject::Update(const float &) {
  if (state == POP_SHOWING || state == POP_HIDING) {
    if (objects.empty()) {
      state = state == POP_SHOWING ? POP_SHOWN : POP_HIDDEN;
    } else {
      for (std::vector<CPoppingObject *>::iterator i = objects.begin(); i != objects.end(); ++i) {
        state = (*i)->state;
        if ((state & ~POP_SHOWN) == POP_SHOWING) break;  // showing or hiding
      }
    }
  }
}
void CExplodedPoppingObject::Show() { Show(0); }
void CExplodedPoppingObject::Show(float delay) {
  state = POP_SHOWING;
  switch (order) {
    case ORDER_RANDOM: {
      std::random_shuffle(objects.begin(), objects.end());
      float step = spread / objects.size();
      for (std::vector<CPoppingObject *>::iterator i = objects.begin(); i != objects.end(); ++i) {
        (*i)->delay = delay;
        (*i)->Show();
        delay += step;
      }
      break;
    }
    case ORDER_LIST: {
      float step = spread / objects.size();
      for (size_t i = 0; i < objects.size(); ++i) {
        CPoppingObject *p = objects[i];
        p->delay = step * i + delay;
        p->Show();
      }
      break;
    }
    case ORDER_DISTANCE: {
      float width = GetScreen()->width;
      float height = GetScreen()->height;
      float most = Sqrt(width * width + height * height);
      for (std::vector<CPoppingObject *>::iterator i = objects.begin(); i != objects.end(); ++i) {
        Vec3 at = (*i)->GetTotalPosition();
        float far = (Vec2(at.x, at.y) - centre).Length();
        if (far > most) far = most;
        float when;
        if (most == 0) {
          when = delay;
        } else {
          far = far / most * spread;
          when = far + delay;
        }
        (*i)->delay = when;
        (*i)->Show();
      }
      break;
    }
  }
}
void CExplodedPoppingObject::Hide() { Hide(0); }
void CExplodedPoppingObject::Hide(float delay) {
  state = POP_HIDING;
  switch (order) {
    case ORDER_RANDOM: {
      std::random_shuffle(objects.begin(), objects.end());
      float step = spread / objects.size();
      for (std::vector<CPoppingObject *>::iterator i = objects.begin(); i != objects.end(); ++i) {
        (*i)->delay = delay;
        (*i)->Hide();
        delay += step;
      }
      break;
    }
    case ORDER_LIST: {
      float step = spread / objects.size();
      for (size_t i = 0; i < objects.size(); ++i) {
        CPoppingObject *p = objects[i];
        p->delay = step * i + delay;
        p->Hide();
      }
      break;
    }
    case ORDER_DISTANCE: {
      float width = GetScreen()->width;
      float height = GetScreen()->height;
      float most = Sqrt(width * width + height * height);
      for (std::vector<CPoppingObject *>::iterator i = objects.begin(); i != objects.end(); ++i) {
        Vec3 at = (*i)->GetTotalPosition();
        float far = (Vec2(at.x, at.y) - centre).Length();
        if (far > most) far = most;
        float when;
        if (most == 0) {
          when = delay;
        } else {
          far = (1 - far / most) * spread;
          when = far + delay;
        }
        (*i)->delay = when;
        (*i)->Hide();
      }
      break;
    }
  }
}
void CExplodedPoppingObject::SetState(PopState s) {
  if (s == POP_SHOWING) state = POP_HIDDEN;
  else if (s == POP_HIDING) state = POP_SHOWN;
  else state = s;
  for (std::vector<CPoppingObject *>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->SetState(state);
  if (s == POP_SHOWING) Show();
  else if (s == POP_HIDING) Hide();
}
void CExplodedPoppingObject::Add(CPoppingObject *p) {
  if (!p) return;
  p->SetState(state);
  objects.push_back(p);
}
void CExplodedPoppingObject::Wrap(CBasePositionableObject *p) {
  if (!p) return;
  CPoppingObject *holder = new CPoppingObject(systems, state, in, out, seconds);
  holder->MoveTo(p->GetPosition());
  holder->UseMatrixOf(p->parent);
  p->MoveTo(0, 0);
  p->UseMatrixOf(holder);
  Add(holder);
}
