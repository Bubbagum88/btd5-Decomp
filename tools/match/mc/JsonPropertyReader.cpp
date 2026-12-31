// The part of JSON_PropertyReader that is no template: numbers with scales, lists, names of flags.
// MATCH 0xbd3b74 _ZN19JSON_PropertyReader7TryReadERjRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEERK20CFlagStringConvertorj
// MATCH 0xbd3e30 _ZN19JSON_PropertyReader7TryReadERmRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEERK20CFlagStringConvertorj
// MATCH 0xbd420c _ZN19JSON_PropertyReader11ReadElementERfi
// MATCH 0xbd4250 _ZN19JSON_PropertyReader4ReadERjNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0xbd4368 _ZN19JSON_PropertyReader11ReadElementERji
// MATCH 0xbd43a4 _ZN19JSON_PropertyReader6AdjustERNSt6__ndk16vectorIN11json_spirit10Value_implINS2_10Config_mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEEEENS8_ISC_EEEERKSE_
// MATCH 0xbd4ca0 _ZN19JSON_PropertyReader16ReadElementValueIdEEvRT_i
// MATCH 0xbd4f38 _Z17GetValueFromArrayIdEbPKNSt6__ndk16vectorIN11json_spirit10Value_implINS2_10Config_mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEEEENS8_ISC_EEEERT_i
// MATCH 0xbd40ec _ZN19JSON_PropertyReader4ReadERfNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0xbd3b50 _ZN19JSON_PropertyReaderC1Ev
// MATCH 0xbd3b68 _ZN19JSON_PropertyReader5ResetEv
// MATCH 0x669424 _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE4findIS7_EENS_21__tree_const_iteratorISD_PNS_11__tree_nodeISD_PvEElEERKT_
// MATCH 0xbd503c _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_10Config_mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE21__push_back_slow_pathIRKSB_EEvOT_
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"

JSON_PropertyReader::JSON_PropertyReader()
    : object(0), adjustments(0), array(0), arrayAdjustments(0), optional(false), adjustmentScale(1), propertyScale(1) {}

void JSON_PropertyReader::Reset() {
  object = 0;
  adjustments = 0;
  array = 0;
  arrayAdjustments = 0;
}

void JSON_PropertyReader::Read(float &out, std::string name) {
  double value = out;
  Read(value, name);
  out = (float)value;
}

void JSON_PropertyReader::Read(unsigned &out, std::string name) {
  int value = out;
  Read(value, name);
  out = value;
}

void JSON_PropertyReader::ReadElement(float &out, int index) {
  double value = out;
  ReadElementValue(value, index);
  out = (float)value;
}

void JSON_PropertyReader::ReadElement(unsigned &out, int index) {
  int value = out;
  ReadElementValue(value, index);
  out = value;
}

// Lists get longer.
void JSON_PropertyReader::Adjust(json_spirit::mArray &out, const json_spirit::mArray &by) {
  for (unsigned i = 0; i < by.size(); ++i) out.push_back(by[i]);
}

bool JSON_PropertyReader::TryRead(unsigned &out, const std::string &name, const CFlagStringConvertor &names,
                                  unsigned category) {
  if (!Has(name)) return false;
  bool old = optional;
  bool ok;
  try {
    optional = false;
    Read(out, name, names, category);
    ok = true;
  } catch (JSON_PropertyException e) {
    ok = false;
  }
  optional = old;
  return ok;
}

bool JSON_PropertyReader::TryRead(unsigned long &out, const std::string &name, const CFlagStringConvertor &names,
                                  unsigned category) {
  if (!Has(name)) return false;
  bool old = optional;
  bool ok;
  try {
    optional = false;
    Read(out, name, names, category);
    ok = true;
  } catch (JSON_PropertyException e) {
    ok = false;
  }
  optional = old;
  return ok;
}

