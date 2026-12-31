// MATCH 0x76cbc8 _ZN16CTargetingFilterC2Ev
// MATCH 0x699a78 _ZN16CTargetingFilterD2Ev
// MATCH 0x76cc48 _ZNK16CTargetingFilter7AcceptsEPKv
// MATCH 0x76cd2c _ZN16CTargetingFilter5ClearEv
// MATCH 0x76cd98 _ZN16CTargetingFilter6RemoveEi10FilterRule
// MATCH 0x76cf2c _ZN16CTargetingFilter3AddEi10FilterRule
// NEAR  0x76cac8 _ZNK21CBloonTargetingFilter3GetEPKvi
// MATCH 0x76cb9c _ZNK21CTowerTargetingFilter3GetEPKvi
// MATCH 0x76cbb4 _ZNK21CEnabledSubtaskFilter3GetEPKvi
// MATCH 0x76cfa8 _ZN21CBloonTargetingFilterD0Ev
// MATCH 0x76d058 _ZN21CTowerTargetingFilterD0Ev
// MATCH 0x76d108 _ZN21CEnabledSubtaskFilterD0Ev
// MATCH 0x76d1b8 _ZNSt6__ndk16vectorI10FilterRuleNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
#include "targeting_filter.h"
#include "status_effect.h"
#include <algorithm>

CTargetingFilter::CTargetingFilter() {
  excluded.reserve(5);
  required.reserve(5);
}

bool CTargetingFilter::Accepts(const void *target) const {
  for (const FilterRule &r : excluded)
    if (r.mode == 1 && Get(target, r.property) == r.value) return false;
  bool ok = true;
  std::vector<FilterRule>::const_iterator i = required.begin();
  std::vector<FilterRule>::const_iterator end = required.end();
  for (; i != end && ok; ++i) {
    unsigned long shared = i->value & Get(target, i->property);
    ok = i->mode == 0 ? shared : shared == 0;
  }
  return ok;
}

void CTargetingFilter::Clear() {
  excluded.clear();
  required.clear();
}

void CTargetingFilter::Add(int list, FilterRule rule) {
  switch (list) {
    case 0: excluded.push_back(rule); break;
    case 1: required.push_back(rule); break;
  }
}

void CTargetingFilter::Remove(int list, FilterRule rule) {
  switch (list) {
    case 0: {
      std::vector<FilterRule>::iterator i = std::find(excluded.begin(), excluded.end(), rule);
      if (i != excluded.end()) excluded.erase(i);
      break;
    }
    case 1: {
      std::vector<FilterRule>::iterator i = std::find(required.begin(), required.end(), rule);
      if (i != required.end()) required.erase(i);
      break;
    }
  }
}

unsigned long CBloonTargetingFilter::Get(const void *target, int property) const {
  const CBloon *bloon = static_cast<const CBloon *>(target);
  switch (property) {
    case kFilterType: return bloon->GetTypeFlag();
    case kFilterStatus: return bloon->statusFlags;
    case kFilterStatusImmunity: return bloon->statusImmunity;
    case kFilterDamageImmunity: return bloon->damageImmunity;
    case kFilterBloon: return (unsigned long)bloon;
    case kFilterId: return (unsigned)bloon->id;
    case kFilterHidden: return bloon->IsHidden();
    case kFilterUnderBridge: return bloon->IsUnderBridge();
  }
  return 0;
}

unsigned long CTowerTargetingFilter::Get(const void *target, int property) const {
  return property == 1 ? *(const unsigned long *)((const char *)target + 0xf8) : 0;
}

unsigned long CEnabledSubtaskFilter::Get(const void *target, int property) const {
  return property == 1 ? 1ul << (unsigned long)target : 0;
}
