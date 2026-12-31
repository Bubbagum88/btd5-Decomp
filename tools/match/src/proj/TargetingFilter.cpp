// BTD5
// MATCH 0x4386a4 __cxx_global_array_dtor
// MATCH 0x4387c8 __cxx_global_array_dtor.23
// MATCH 0x4388ec __cxx_global_array_dtor.45
// MATCH 0x438b78 _GLOBAL__sub_I_TargetingFilter.cpp
// NEAR  0x4390bc _ZNK21CBloonTargetingFilter3GetEPKvi
// MATCH 0x439168 _ZNK21CTowerTargetingFilter3GetEPKvi
// MATCH 0x439180 _ZNK21CEnabledSubtaskFilter3GetEPKvi
// MATCH 0x439194 _ZN16CTargetingFilterC2Ev
// MATCH 0x43920c _ZNK16CTargetingFilter7AcceptsEPKv
// MATCH 0x4392e4 _ZN16CTargetingFilter5ClearEv
// MATCH 0x4392f8 _ZN16CTargetingFilter6RemoveEiRK10FilterRule
// MATCH 0x4393e8 _ZN16CTargetingFilter3AddEiRK10FilterRule
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "targeting_filter.h"
#include "bloon.h"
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

void CTargetingFilter::Add(int list, const FilterRule &rule) {
  switch (list) {
    case 0: excluded.push_back(rule); break;
    case 1: required.push_back(rule); break;
  }
}

void CTargetingFilter::Remove(int list, const FilterRule &rule) {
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
    case kFilterUnderground: return bloon->IsUndergroundNonMOAB();
    case kFilterHidden: return bloon->IsHidden();
  }
  return 0;
}

unsigned long CTowerTargetingFilter::Get(const void *target, int property) const {
  return property == 1 ? *(const unsigned long *)((const char *)target + 0x108) : 0;
}

unsigned long CEnabledSubtaskFilter::Get(const void *target, int property) const {
  return property == 1 ? 1ul << (unsigned long)target : 0;
}
