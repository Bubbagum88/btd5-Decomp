// BTD5
// MATCH 0x4461d4 __cxx_global_array_dtor
// MATCH 0x4462f8 __cxx_global_array_dtor.23
// MATCH 0x44641c _GLOBAL__sub_I_WeaponTaskManager.cpp
// MATCH 0x44669c _ZN18CWeaponTaskManagerC2Ev
// MATCH 0x4466c4 _ZN18CWeaponTaskManager5ClearEv
// MATCH 0x446740 _ZN13ObjectManagerIP11CWeaponTaskE5ClearEv
// MATCH 0x4467a8 _ZN18CWeaponTaskManager6UpdateERKf
// MATCH 0x446890 _ZN13ObjectManagerIP11CWeaponTaskE3AddES1_
// MATCH 0x4469a0 _ZN18CWeaponTaskManager3AddEP11CWeaponTask
// MATCH 0x446aec _ZN18CWeaponTaskManager6RemoveEP11CWeaponTask
// MATCH 0x446b90 _ZN13ObjectManagerIP11CWeaponTaskE6RemoveES1_
// MATCH 0x446c00 _ZN18CWeaponTaskManager10DrawLayersEj
// MATCH 0x446c58 _ZN18CWeaponTaskManager17ForgetGoneTargetsEv
// MATCH 0x446cb0 _ZNK18CWeaponTaskManager10GetInRangeEiRK4Vec2fRNSt6__ndk16vectorIP11CWeaponTaskNS3_9allocatorIS6_EEEE
// MATCH 0x446e34 _ZN18CWeaponTaskManagerD2Ev
// MATCH 0x446ed0 _ZN18CWeaponTaskManagerD0Ev
// MATCH 0x446f6c _ZN13ObjectManagerIP11CWeaponTaskE4DrawEv
// MATCH 0x446fac _ZN13ObjectManagerIP11CWeaponTaskE10SetSystemsEP13BattleSystems
// MATCH 0x446fb4 _ZN13ObjectManagerIP11CWeaponTaskED2Ev
// MATCH 0x447034 _ZN13ObjectManagerIP11CWeaponTaskED0Ev
// MATCH 0x4470b4 _ZN13ObjectManagerIP11CWeaponTaskE6UpdateERKf
// All shots, effects and other tasks of weapons that are under way.
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "task.h"

CWeaponTaskManager::CWeaponTaskManager() : updating(false) {}

void CWeaponTaskManager::Clear() {
  for (std::vector<CWeaponTask *>::iterator i = objects.begin(); i != objects.end(); ++i) {
    if ((*i)->weapon) (*i)->weapon->RemoveTask(*i);
    if (*i) {
      delete *i;
      *i = 0;
    }
  }
  objects.clear();
  ObjectManager<CWeaponTask *>::Clear();
}

void CWeaponTaskManager::Update(const float &dt) {
  updating = true;
  for (std::vector<CWeaponTask *>::iterator i = objects.begin(); i != objects.end();) {
    CWeaponTask *t = *i;
    if (t->done) {
      if (t->weapon) t->weapon->RemoveTask(t);
      delete t;
      i = objects.erase(i);
    } else {
      ++i;
      t->Update(dt);
    }
  }
  updating = false;
  for (std::vector<CWeaponTask *>::iterator i = added.begin(); i != added.end(); ++i) {
    ObjectManager<CWeaponTask *>::Add(*i);
  }
  added.clear();
}

void CWeaponTaskManager::Add(CWeaponTask *task) {
  if (task->weapon) task->weapon->AddTask(task);
  if (updating) added.push_back(task);
  else ObjectManager<CWeaponTask *>::Add(task);
}

void CWeaponTaskManager::Remove(CWeaponTask *task) {
  if (updating) {
    task->Finish();
  } else {
    if (task->weapon) task->weapon->RemoveTask(task);
    ObjectManager<CWeaponTask *>::Remove(task);
  }
}

// The newest first.
void CWeaponTaskManager::DrawLayers(unsigned layers) {
  for (std::vector<CWeaponTask *>::reverse_iterator i = objects.rbegin(); i != objects.rend(); ++i)
    if ((*i)->layer & layers) (*i)->Draw();
}

void CWeaponTaskManager::ForgetGoneTargets() {
  for (std::vector<CWeaponTask *>::iterator i = objects.begin(); i != objects.end(); ++i)
    if (!(*i)->done) CBloonManager::ForgetGone((*i)->GetTarget());
}

void CWeaponTaskManager::GetInRange(int kind, const Vec2 &at, float radius, std::vector<CWeaponTask *> &out) const {
  for (unsigned i = 0; i < objects.size(); ++i) {
    CWeaponTask *t = objects[i];
    if (t->kind == kind && (t->GetPosition() - at).LengthSquared() <= radius * radius) out.push_back(t);
  }
}
