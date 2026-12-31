// MATCH 0x6834f8 _ZNK20CFlagStringConvertor14GetCategoryPtrEj
// MATCH 0x696140 _ZN20CFlagStringConvertor16RegisterCategoryEjPKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEjNS_4KindE
// MATCH 0x697408 _ZN20CFlagStringConvertorD2Ev
// MATCH 0x697428 _ZN20CFlagStringConvertorD0Ev
// MATCH 0x697464 _ZN20CFlagStringConvertor13ValidateStateE11tCategories
// MATCH 0x69d620 _ZNK20CFlagStringConvertor4NameEjm
// MATCH 0x6831f8 _ZNK20CFlagStringConvertor4FindEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x698638 _ZNSt6__ndk16__treeINS_12__value_typeIjN20CFlagStringConvertor9tCategoryEEENS_19__map_value_compareIjS4_NS_4lessIjEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
#include "flag_string_convertor.h"

CFlagStringConvertor *MakeEmpty(const std::string *names, unsigned count) {
  CFlagStringConvertor *c = new CFlagStringConvertor;
  c->RegisterCategory(0, names, count, CFlagStringConvertor::kFlags);
  return c;
}

// Makes the compiler emit the functions of the header.
unsigned long UseConvertor(const CFlagStringConvertor &c) { return c.Find(0, c.Name(0, 1)); }
