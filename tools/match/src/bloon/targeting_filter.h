// Which targets a weapon or task takes. Class names are in the binary, member names are ours.
#pragma once
#include <vector>

struct FilterRule {
  FilterRule(int p, unsigned long v, int m) : property(p), value(v), mode(m) {}
  bool operator==(const FilterRule &o) const {
    return property == o.property && mode == o.mode && value == o.value;
  }
  int property;                // one bit, what it means depends on the filter
  unsigned long value;         // +0x8, bits
  int mode;                    // +0x10
};

class CTargetingFilter {
public:
  CTargetingFilter();                              // 0x76cbc8
  virtual ~CTargetingFilter() {}
  virtual unsigned long Get(const void *target, int property) const = 0;
  bool Accepts(const void *target) const;          // 0x76cc48
  void Clear();                                    // 0x76cd2c
  void Remove(int list, FilterRule rule);   // 0x76cd98
  void Add(int list, FilterRule rule);      // 0x76cf2c

  std::vector<FilterRule> excluded;  // +0x8, mode 1 = turned away when equal to the value
  std::vector<FilterRule> required;  // +0x20, all of them: mode 0 = shares a bit, 1 = shares none
};

enum {
  kFilterType = 1, kFilterStatus = 2, kFilterStatusImmunity = 4, kFilterDamageImmunity = 8,
  kFilterBloon = 0x10, kFilterId = 0x20, kFilterHidden = 0x40, kFilterUnderBridge = 0x80
};

class CBloonTargetingFilter : public CTargetingFilter {
public:
  virtual unsigned long Get(const void *target, int property) const;
};
class CTowerTargetingFilter : public CTargetingFilter {
public:
  virtual unsigned long Get(const void *target, int property) const;
};
class CEnabledSubtaskFilter : public CTargetingFilter {
public:
  virtual unsigned long Get(const void *target, int property) const;
  // Only these subtasks.
  void Require(const std::vector<int> &ids) {
    size_t n = ids.size();
    unsigned long mask = 0;
    for (size_t i = 0; i < n; ++i) mask |= 1 << ids[i];
    Add(1, FilterRule(1, mask, 0));
  }
};
