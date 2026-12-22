// Reads named values from a json_spirit object. JSON_PropertyReader is in the binary,
// member and method names are ours.
#pragma once
#include <stdexcept>
#include <string>
#define JSON_SPIRIT_MVALUE_ENABLED
#include <json_spirit_value.h>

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
bool read_string(const std::string &text, mValue &value);  // 0xcbad48
std::string write_string(const mValue &value, unsigned options = 0, unsigned precision = 0);  // 0xcc87e8
}

class JSON_PropertyReader {
public:
  JSON_PropertyReader();                               // 0xbd3b50
  void Reset();                                        // 0xbd3b68
  void SetObject(json_spirit::mObject &o) { Reset(); object = &o; }
  void SetArray(json_spirit::mArray &a) { Reset(); array = &a; }
  void ReadElement(json_spirit::mObject &out, int index);  // 0x67d500
  void ReadFloat(float &out, const std::string &name);  // 0xbd40ec

  template <class T> void Read(T &out, std::string name) { ReadValue(out, name); }
  bool Has(const std::string &name) const {
    return (object && object->find(name) != object->end()) ||
           (adjustments && adjustments->find(name) != adjustments->end());
  }
  // Leaves out alone when there is no such value or it has another type.
  template <class T> bool TryRead(T &out, const std::string &name) {
    bool old = optional;
    if (!Has(name)) return false;
    bool ok;
    try {
      optional = false;
      Read(out, name);
      ok = true;
    } catch (JSON_IncompatibleTypeException e) {
      ok = false;
    } catch (JSON_PropertyException e) {
      ok = false;
    }
    optional = old;
    return ok;
  }

  json_spirit::mObject *object;    // +0x0
  json_spirit::mObject *adjustments;  // +0x8, added to the values in object
  json_spirit::mArray *array;      // +0x10
  json_spirit::mArray *arrayAdjustments;  // +0x18
  bool optional;                   // +0x20
  float adjustmentScale, propertyScale;  // +0x24

private:
  // Defined in JsonReader.cpp.
  template <class T> void ReadValue(T &out, std::string name);
public:
  template <class T> void ReadElementValue(T &out, int index);
private:
  template <class T> void Adjust(T &out, const T &by) { out += by; }
  void Adjust(bool &out, const bool &by) { out |= by; }
  void Adjust(json_spirit::mArray &out, const json_spirit::mArray &by);  // 0xbd43a4
  void Adjust(json_spirit::mObject &out, const json_spirit::mObject &by);  // 0xbd4464
};
