// MATCH 0x6834f8 _ZNK20CFlagStringConvertor14GetCategoryPtrEj
// MATCH 0x696140 _ZN20CFlagStringConvertor16RegisterCategoryEjPKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEjNS_4KindE
// MATCH 0x697408 _ZN20CFlagStringConvertorD2Ev
// MATCH 0x697428 _ZN20CFlagStringConvertorD0Ev
// MATCH 0x697464 _ZN20CFlagStringConvertor13ValidateStateE11tCategories
// MATCH 0x69d620 _ZNK20CFlagStringConvertor4NameEjm
// MATCH 0x6831f8 _ZNK20CFlagStringConvertor4FindEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x698638 _ZNSt6__ndk16__treeINS_12__value_typeIjN20CFlagStringConvertor9tCategoryEEENS_19__map_value_compareIjS4_NS_4lessIjEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
#include "flag_string_convertor.h"

const CFlagStringConvertor::tCategory *CFlagStringConvertor::GetCategoryPtr(unsigned category) const {
  Categories::const_iterator i = categories.find(category);
  if (i == categories.end()) {
    Problem(0, StringHelper::Format<unsigned>("CFlagStringConvertor: No category of index %x has been loaded", category).c_str(),
            FLAG_FILE, "const tCategory *CFlagStringConvertor::GetCategoryPtr(uint32)", 0xe5);
    return 0;
  }
  return &i->second;
}

std::string CFlagStringConvertor::Name(unsigned category, unsigned long value) const {
  const tCategory *c = GetCategoryPtr(category);
  if (!c) return std::string();
  int i = -1;
  switch (c->kind) {
  case kNumbers: i = value; break;
  case kFlags:
    while (value) {
      value >>= 1;
      ++i;
    }
    break;
  }
  if (i < 0 || (size_t)i >= c->names.size()) return "INVALID";
  return c->names[i];
}

unsigned long CFlagStringConvertor::Find(unsigned category, const std::string &name) const {
  const tCategory *c = GetCategoryPtr(category);
  if (!c) return 0;
  for (unsigned i = 0; i < c->names.size(); ++i)
    if (c->names[i] == name) return c->kind == kFlags ? 1ul << i : i;
  return 0;
}

void CFlagStringConvertor::RegisterCategory(unsigned category, const std::string *names, unsigned count, Kind kind) {
  std::vector<std::string> all;
  for (unsigned i = 0; i < count; ++i) all.push_back(names[i]);
  categories[category] = tCategory(kind, all);
}

CFlagStringConvertor *MakeEmpty() { return new CFlagStringConvertor; }
