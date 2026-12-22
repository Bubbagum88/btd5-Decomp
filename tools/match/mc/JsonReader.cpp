// JSON_PropertyReader: named values from a json_spirit object, plus the same names in
// a second object that is added on top (used for difficulty and event changes).
// MATCH 0x67d500 _ZN19JSON_PropertyReader16ReadElementValueINSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEEEvRT_i
// The next one is identical but for the file name: the original holds the full path on the build machine.
// NEAR  0x67d79c _Z17GetValueFromArrayINSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEEbPKNS0_6vectorISC_NS5_ISC_EEEERT_i
// MATCH 0x673338 _ZN19JSON_PropertyReader9ReadValueIiEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x6745d0 _ZN19JSON_PropertyReader9ReadValueIbEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x672374 _ZN19JSON_PropertyReader9ReadValueINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEvRT_S7_
// MATCH 0x672db8 _ZN19JSON_PropertyReader9ReadValueINSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEEEvRT_S8_
// MATCH 0x6b60d4 _ZN19JSON_PropertyReader9ReadValueIdEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x66ba70 _ZN19JSON_PropertyReader4ReadIiEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x66d120 _ZN19JSON_PropertyReader4ReadIbEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x66bb8c _ZN19JSON_PropertyReader4ReadINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEvRT_S7_
// MATCH 0x66b954 _ZN19JSON_PropertyReader4ReadINSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEEEvRT_S8_
// MATCH 0x6b5668 _ZN19JSON_PropertyReader4ReadIdEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x66f7bc _ZN19JSON_PropertyReader7TryReadIbEEbRT_RKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0xbd40ec _ZN19JSON_PropertyReader9ReadFloatERfRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0xbd3b50 _ZN19JSON_PropertyReaderC1Ev
// MATCH 0xbd3b68 _ZN19JSON_PropertyReader5ResetEv
// MATCH 0x67263c _Z18GetValueFromObjectINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEbPKNS0_3mapIS6_N11json_spirit10Value_implINS8_10Config_mapIS6_EEEENS0_4lessIS6_EENS4_INS0_4pairIKS6_SC_EEEEEERT_S6_
// MATCH 0x673068 _Z18GetValueFromObjectINSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEEbPKSJ_RT_S7_
// MATCH 0x674850 _Z18GetValueFromObjectIbEbPKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERT_S7_
// MATCH 0x6b6378 _Z18GetValueFromObjectIdEbPKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERT_S7_
// MATCH 0x6735b8 _Z18GetValueFromObjectIiEbPKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERT_S7_
// MATCH 0x669e50 _ZN11json_spirit9internal_9get_valueINS_10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEEEEEEENT_11String_typeERKSD_NS0_12Type_to_typeISE_EE
// MATCH 0x6731ac _ZN11json_spirit9internal_9get_valueINS_10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEEEEEEENT_6ObjectERKSD_NS0_12Type_to_typeISE_EE
// MATCH 0x6661ec _ZN22JSON_PropertyExceptionC2EPKcS1_
// MATCH 0x6664b0 _ZN30JSON_IncompatibleTypeExceptionC2EPKcS1_
// MATCH 0x67374c _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE10get_uint64Ev
// MATCH 0x67493c _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE8get_boolEv
// MATCH 0x6b6460 _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE8get_realEv
// MATCH 0x6736b0 _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE9get_int64Ev
#include <sstream>
#include "json_reader.h"

#include "logger.h"
#define FILE_NAME "JSON_Read.h"  // the original has the full build path

JSON_PropertyReader::JSON_PropertyReader()
    : object(0), adjustments(0), array(0), arrayAdjustments(0), optional(false), adjustmentScale(1), propertyScale(1) {}

void JSON_PropertyReader::Reset() {
  object = 0;
  adjustments = 0;
  array = 0;
  arrayAdjustments = 0;
}

template <class T> bool GetValueFromObject(const json_spirit::mObject *const object, T &out, std::string name) {
  try {
    if (!object) return false;
    json_spirit::mObject::const_iterator it = object->find(name);
    if (it == object->end()) return false;
    out = it->second.get_value<T>();
    return true;
  } catch (std::runtime_error &) {
    throw JSON_IncompatibleTypeException(name.c_str(), "");
  }
}

template <class T> void JSON_PropertyReader::ReadValue(T &out, std::string name) {
  T by;
  bool found = GetValueFromObject(object, out, name);
  if (GetValueFromObject(adjustments, by, name))
    Adjust(out, by);
  else if (!found && !optional)
    throw JSON_PropertyException(name.c_str(), "No property or adjustment could be found by this name");
}

template <class T> bool GetValueFromArray(const json_spirit::mArray *const array, T &out, int index) {
  try {
    if (!array || index < 0 || index >= (int)array->size()) return false;
    out = (*array)[index].get_value<T>();
    return true;
  } catch (std::runtime_error &e) {
    Logger::Get().Log(FILE_NAME, __PRETTY_FUNCTION__, 0xec, e.what());
    throw JSON_IncompatibleTypeException("", "");
  }
}

template <class T> void JSON_PropertyReader::ReadElementValue(T &out, int index) {
  T by;
  bool found = GetValueFromArray(array, out, index);
  if (GetValueFromArray(arrayAdjustments, by, index)) {
    Adjust(out, by);
  } else if (!found && !optional) {
    std::stringstream at;
    at << index;
    throw JSON_PropertyException(at.str().c_str(), "No property or adjustment could be found at this index");
  }
}

template <> void JSON_PropertyReader::ReadValue(double &out, std::string name) {
  double by;
  bool found = GetValueFromObject(object, out, name);
  bool adjusted = GetValueFromObject(adjustments, by, name);
  if (found) out *= propertyScale;
  if (adjusted)
    out += by * adjustmentScale;
  else if (!found && !optional)
    throw JSON_PropertyException(name.c_str(), "No property or adjustment could be found by this name");
}

void JSON_PropertyReader::ReadFloat(float &out, const std::string &name) {
  double value = out;
  Read(value, name);
  out = (float)value;
}

template void JSON_PropertyReader::Read(int &, std::string);
template void JSON_PropertyReader::Read(bool &, std::string);
template void JSON_PropertyReader::Read(std::string &, std::string);
template void JSON_PropertyReader::Read(json_spirit::mObject &, std::string);
template bool JSON_PropertyReader::TryRead(bool &, const std::string &);
template bool JSON_PropertyReader::TryRead(int &, const std::string &);
template bool JSON_PropertyReader::TryRead(std::string &, const std::string &);
template bool JSON_PropertyReader::TryRead(json_spirit::mObject &, const std::string &);
template bool JSON_PropertyReader::TryRead(unsigned &, const std::string &);
template bool JSON_PropertyReader::TryRead(unsigned long &, const std::string &);
template bool JSON_PropertyReader::TryRead(long &, const std::string &);
template bool JSON_PropertyReader::TryRead(double &, const std::string &);
template bool JSON_PropertyReader::TryRead(json_spirit::mArray &, const std::string &);
template void JSON_PropertyReader::ReadElementValue(int &, int);
template void JSON_PropertyReader::ReadElementValue(bool &, int);
template void JSON_PropertyReader::ReadElementValue(unsigned &, int);
template void JSON_PropertyReader::ReadElementValue(double &, int);
template void JSON_PropertyReader::ReadElementValue(std::string &, int);
template void JSON_PropertyReader::ReadElementValue(json_spirit::mObject &, int);
template void JSON_PropertyReader::ReadElementValue(json_spirit::mArray &, int);
