// All shots, effects and other tasks of weapons that are under way.
// MATCH 0x7758d4 _ZN18CWeaponTaskManagerC2Ev
// MATCH 0x7758fc _ZN18CWeaponTaskManager5ClearEv
// MATCH 0x775a58 _ZN18CWeaponTaskManager6UpdateERKf
// MATCH 0x775c0c _ZN18CWeaponTaskManager3AddEP11CWeaponTask
// MATCH 0x775cac _ZN18CWeaponTaskManager6RemoveEP11CWeaponTask
// MATCH 0x775e04 _ZN18CWeaponTaskManager10DrawLayersEj
// MATCH 0x775e60 _ZN18CWeaponTaskManager17ForgetGoneTargetsEv
// MATCH 0x775eb4 _ZNK18CWeaponTaskManager10GetInRangeEiRK5CVec2fRNSt6__ndk16vectorIP11CWeaponTaskNS3_9allocatorIS6_EEEE
// MATCH 0x775f98 _ZN18CWeaponTaskManagerD2Ev
// MATCH 0x7760a4 _ZN18CWeaponTaskManagerD0Ev
// MATCH 0x7759e4 _ZN13ObjectManagerIP11CWeaponTaskE5ClearEv
// MATCH 0x775bc4 _ZN13ObjectManagerIP11CWeaponTaskE3AddES1_
// MATCH 0x775d74 _ZN13ObjectManagerIP11CWeaponTaskE6RemoveES1_
// MATCH 0x7761ac _ZN13ObjectManagerIP11CWeaponTaskE4DrawEv
// MATCH 0x7761ec _ZN13ObjectManagerIP11CWeaponTaskE10SetSystemsEP13BattleSystems
// MATCH 0x7761f4 _ZN13ObjectManagerIP11CWeaponTaskED2Ev
// MATCH 0x7762c0 _ZN13ObjectManagerIP11CWeaponTaskED0Ev
// MATCH 0x776388 _ZN13ObjectManagerIP11CWeaponTaskE6UpdateERKf
#include "weapon_task.h"

CWeaponTaskManager::CWeaponTaskManager() : updating(false) {}

void CWeaponTaskManager::Clear() {
  if (objects.empty()) return;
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
  if (!added.empty()) {
    for (std::vector<CWeaponTask *>::iterator i = added.begin(); i != added.end(); ++i) {
      CWeaponTask *t = *i;
      objects.push_back(t);
    }
    added.clear();
  }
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

void CWeaponTaskManager::GetInRange(int kind, const CVec2 &at, float radius, std::vector<CWeaponTask *> &out) const {
  for (unsigned i = 0; i < objects.size(); ++i) {
    CWeaponTask *t = objects[i];
    if (t->kind == kind && (t->GetPosition() - at).LengthSquared() <= radius * radius) out.push_back(t);
  }
}
