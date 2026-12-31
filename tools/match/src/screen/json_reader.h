// Reads named values from a json_spirit object. JSON_PropertyReader is in the binary,
// member and method names are ours.
#pragma once
#include <sstream>
#include <stdexcept>
#include <string>
#define JSON_SPIRIT_MVALUE_ENABLED
#include <json_spirit_value.h>
#include "flag_string_convertor.h"

class JSON_PropertyException : public std::runtime_error {
public:
  JSON_PropertyException(const char *name, const char *what)
      : std::runtime_error(std::string("Error reading property \"") + name + "\" " + what), property(name) {}
  std::string property;  // +0x10
};

class JSON_IncompatibleTypeException : public JSON_PropertyException {
public:
  JSON_IncompatibleTypeException(const char *name, const char *what)
      : JSON_PropertyException(
            name, (std::string("Type mismatch: attempted to read property using incompatible type - ") + what).c_str()) {}
};

namespace json_spirit {
bool read_string(const std::string &text, mValue &value);
std::string write_string(const mValue &value, unsigned options = 0, unsigned precision = 0);
}

class JSON_PropertyReader {
public:
  JSON_PropertyReader();                               // 0x7b3a60
  void Reset();                                      
  void SetObject(const json_spirit::mObject &o) { Reset(); object = &o; }
  void SetArray(const json_spirit::mArray &a) { Reset(); array = &a; }
  template <class T> void ReadElement(T &out, int index) { ReadElementValue(out, index); }

  template <class T> void Read(T &out, std::string name) { ReadValue(out, name); }
  void Read(json_spirit::mArray &out, std::string name) { ReadValue(out, name); }
  void Read(float &out, std::string name);             // 0x7b3d7c
  void Read(unsigned &out, std::string name);          // 0x7b3e84
  template <class T> void Read(std::vector<T> &out, std::string name) {
    json_spirit::mArray all;
    ReadValue(all, name);
    out.clear();
    try {
      for (unsigned i = 0; i < all.size(); ++i) out.push_back(all[i].get_value<T>());
    } catch (std::runtime_error &) {
      throw JSON_IncompatibleTypeException(name.c_str(), "");
    }
  }
  template <class T> void ReadElement(std::vector<T> &out, int index) {
    json_spirit::mArray all;
    ReadElementValue(all, index);
    try {
      for (unsigned i = 0; i < all.size(); ++i) out.push_back(all[i].get_value<T>());
    } catch (std::runtime_error &) {
      std::stringstream at;
      at << index;
      throw JSON_IncompatibleTypeException(at.str().c_str(), "");
    }
  }
  void ReadElement(json_spirit::mArray &out, int index) { ReadElementValue(out, index); }
  void ReadElement(float &out, int index);             // 0x7b3e4c
  void ReadElement(unsigned &out, int index);        

  // Names from a table in place of the numbers: one, or a list whose flags are combined. With adjustments, what is in `out` stays.
  void Read(unsigned long &out, std::string name, const CFlagStringConvertor &names, unsigned category);
  void Read(unsigned &out, std::string name, const CFlagStringConvertor &names, unsigned category) {    
    unsigned long value = out;
    Read(value, name, names, category);
    out = value;
  }
  bool TryRead(unsigned &out, const std::string &name, const CFlagStringConvertor &names, unsigned category);     
  bool TryRead(unsigned long &out, const std::string &name, const CFlagStringConvertor &names, unsigned category);
  static json_spirit::Value_type TypeIn(const json_spirit::mObject *in, const std::string &name) {
    if (in) {
      json_spirit::mObject::const_iterator i = in->find(name);
      if (i != in->end()) return i->second.type();
    }
    return json_spirit::null_type;
  }
  json_spirit::Value_type GetType(const std::string &name) const {
    json_spirit::Value_type type = TypeIn(object, name);
    if (type == json_spirit::null_type) type = TypeIn(adjustments, name);
    return type;
  }
  static bool Contains(const json_spirit::mObject *const in, const std::string &name) {
    return in && in->find(name) != in->end();
  }
  bool Has(const std::string &name) const { return Contains(object, name) || Contains(adjustments, name); }
  // Leaves out alone when there is no such value or it has another type.
  template <class T> bool TryRead(T &out, std::string name) {
    bool old = optional;
    if (!Has(name)) return false;
    try {
      optional = false;
      Read(out, name);
      optional = old;
      return true;
    } catch (JSON_IncompatibleTypeException e) {
    } catch (JSON_PropertyException e) {
    }
    optional = old;
    return false;
  }

  // The same without the flag for optional values; defined in loaders/JsonReader.cpp.
  template <class T> bool TryReadValue(T &out, const std::string &name);
  template <class T> bool TryGet(T &out, std::string name) { return TryReadValue(out, name); }  // inline in the game, name is a guess

  bool HasElement(int index) const {
    if (index < 0) return false;
    if (array && (int)array->size() <= index) return false;
    return !(arrayAdjustments && (int)arrayAdjustments->size() < index);
  }
  template <class T> bool TryReadElement(T &out, int index) {
    if (!HasElement(index)) return false;
    try {
      ReadElement(out, index);
      return true;
    } catch (JSON_PropertyException e) {
      return false;
    }
  }

  const json_spirit::mObject *object;  // +0x0
  json_spirit::mObject *adjustments;  // +0x8, added to the values in object
  const json_spirit::mArray *array;      // +0x10
  json_spirit::mArray *arrayAdjustments;  // +0x18
  bool optional;                   // +0x20
  float adjustmentScale, propertyScale;  // +0x24

private:
  // Defined in json_read.h.
  template <class T> void ReadValue(T &out, std::string name);
public:
  template <class T> void ReadElementValue(T &out, int index);
private:
  template <class T> void Adjust(T &out, const T &by) { out += by; }
  void Adjust(bool &out, const bool &by) { out |= by; }
  void Adjust(json_spirit::mArray &out, const json_spirit::mArray &by);
  void Adjust(json_spirit::mObject &out, const json_spirit::mObject &by);
};
