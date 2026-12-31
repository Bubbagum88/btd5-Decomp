// The templates of JSON_PropertyReader (JSON_Read.h in the original). FILE_NAME is the path of that file as each source saw it.
#pragma once
#include <sstream>
#include "json_reader.h"
#include "logger.h"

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

template <> inline void JSON_PropertyReader::ReadValue(double &out, std::string name) {
  double by;
  bool found = GetValueFromObject(object, out, name);
  bool adjusted = GetValueFromObject(adjustments, by, name);
  if (found) out *= propertyScale;
  if (adjusted)
    out += by * adjustmentScale;
  else if (!found && !optional)
    throw JSON_PropertyException(name.c_str(), "No property or adjustment could be found by this name");
}

template <> inline void JSON_PropertyReader::ReadElementValue(double &out, int index) {
  double by;
  bool found = GetValueFromArray(array, out, index);
  bool adjusted = GetValueFromArray(arrayAdjustments, by, index);
  if (found) out *= propertyScale;
  if (adjusted) {
    out += by * adjustmentScale;
  } else if (!found && !optional) {
    std::stringstream at;
    at << index;
    throw JSON_PropertyException(at.str().c_str(), "No property or adjustment could be found at this index");
  }
}

inline void JSON_PropertyReader::Read(unsigned long &out, std::string name, const CFlagStringConvertor &names,
                               unsigned category) {
  bool old = optional;
  if (old && !Has(name)) return;
  std::vector<std::string> all;
  optional = false;
  JSON_PropertyException error("", "");
  if (GetType(name) == json_spirit::str_type) {
    std::string one;
    Read(one, name);
    all.push_back(one);
  } else {
    Read(all, name);
  }
  if (!adjustments) out = 0;
  for (std::vector<std::string>::const_iterator i = all.begin(); i != all.end(); ++i) out |= names.Find(category, *i);
  optional = old;
}
