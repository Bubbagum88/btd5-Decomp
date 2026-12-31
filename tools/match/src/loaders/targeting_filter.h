// Which towers or bloons something is for. Class names are in the binary, member names ours.
#pragma once
#include <vector>

struct FilterRule {
  FilterRule(unsigned p, unsigned long v, unsigned m) : property(p), mode(m), value(v) {}
  unsigned property, mode;
  unsigned long value;
};
class CTargetingFilter {
public:
  CTargetingFilter();
  ~CTargetingFilter() {}
  virtual unsigned long Get(const void *target, int property) const = 0;
  std::vector<FilterRule> excluded;    // +0x8
  std::vector<FilterRule> required;    // +0x20
};
class CTowerTargetingFilter : public CTargetingFilter {
public:
  virtual unsigned long Get(const void *target, int property) const;
};
