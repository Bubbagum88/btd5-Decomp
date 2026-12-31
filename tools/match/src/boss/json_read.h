// The templates of JSON_PropertyReader (JSON_Read.h in the original). FILE_NAME is the path of that file as each source saw it.
#pragma once
#include <sstream>
#include "../ability/json_reader.h"
#include "../ability/logger.h"

template <class T> bool GetValueFromObject(const json_spirit::mObject *const object, T &out, std::string name) {
  if (object) {
    json_spirit::mObject::const_iterator it = object->find(name);
    if (it != object->end()) {
      try {
        out = it->second.get_value<T>();
        return true;
      } catch (std::runtime_error &) {
        throw JSON_IncompatibleTypeException(name.c_str(), "");
      }
    }
  }
  return false;
}

template <class T> void JSON_PropertyReader::ReadValue(T &out, std::string name) {
  T by;
  bool found = GetValueFromObject(object, out, name);
  bool adjusted = GetValueFromObject(adjustments, by, name);
  if (adjusted) Adjust(out, by);
  if (!found && !adjusted && !optional)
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
  bool adjusted = GetValueFromArray(arrayAdjustments, by, index);
  if (adjusted) Adjust(out, by);
  if (!found && !adjusted && !optional) {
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
