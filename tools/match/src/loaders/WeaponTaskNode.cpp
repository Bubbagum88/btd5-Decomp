// The tree of tasks of a weapon.
// MATCH 0x3fb42c _GLOBAL__sub_I_WeaponTaskNode.cpp
// MATCH 0x3fb6ac _ZN14WeaponTaskNodeD2Ev
// MATCH 0x3fb75c _ZN14WeaponTaskNode7SetPathERK11SubtaskPath
// MATCH 0x3fb990 _ZN14WeaponTaskNode4FindERK11SubtaskPath
// MATCH 0x3fba7c _ZN14WeaponTaskNode8FindKindEi
// MATCH 0x3fbae0 _ZNK14WeaponTaskNode5CloneEPS_
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../tower/status_effect.h"
#include "../tower/sprite.h"
#include "../tower/tower_manager.h"
#include "../tower/weapon_task.h"


WeaponTaskNode::~WeaponTaskNode() {
  for (unsigned i = 0; i < children.size(); ++i) {
    if (children[i]) {
      delete children[i];
      children[i] = 0;
    }
  }
  children.clear();
  if (task) {
    delete task;
    task = 0;
  }
}

void WeaponTaskNode::SetPath(const SubtaskPath &p) {
  path = p;
  if (task) task->path = p;
  for (unsigned i = 0; i < children.size(); ++i) {
    SubtaskPath child(p);
    child.indices.push_back(i);
    children[i]->SetPath(child);
  }
}

WeaponTaskNode *WeaponTaskNode::Find(const SubtaskPath &p) {
  SubtaskPath rest(p);
  if (!rest.indices.empty()) {
    unsigned i = rest.indices.front();
    rest.indices.erase(rest.indices.begin());
    return children[i]->Find(rest);
  }
  return this;
}

WeaponTaskNode *WeaponTaskNode::FindKind(int kind) {
  if (task && task->kind == kind) return this;
  for (std::vector<WeaponTaskNode *>::iterator i = children.begin(), end = children.end(); i != end; ++i) {
    WeaponTaskNode *found = (*i)->FindKind(kind);
    if (found) return found;
  }
  return 0;
}

WeaponTaskNode *WeaponTaskNode::Clone(WeaponTaskNode *under) const {
  WeaponTaskNode *n = new WeaponTaskNode;
  n->parent = under;
  if (task) n->task = task->Clone();
  n->path = path;
  for (std::vector<WeaponTaskNode *>::const_iterator i = children.begin(), end = children.end(); i != end; ++i)
    n->children.push_back((*i)->Clone(n));
  return n;
}
