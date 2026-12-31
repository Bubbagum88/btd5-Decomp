// The archive behind the saved profile and other JSON files: named values that are read from and written to a json_spirit
// object. All names are ours.
#pragma once
#include <vector>
#include <boost/unordered_set.hpp>
#include <map>
#include <stack>
#include <string>
#define JSON_SPIRIT_VALUE_ENABLED
#include <json_spirit_value.h>
#include <boost/variant.hpp>
#include "mc_min.h"

template <class T> struct NamedValue {
  NamedValue(const std::string &n, T &v) : name(n), value(&v), found(true) {}
  std::string name;
  T *value;                   // +0x18
  mutable bool found;         // +0x20, set by Read
};

// Takes the values of one container after the other: by name (Read) or in their order (Load of an element).
class JSONInArchive {
public:
  typedef boost::variant<json_spirit::Object, json_spirit::Array> Container;

  void Clear();                           // 0xbcd2a4
  std::string Text() const;               // 0xbcd3ac, of the outer object
  void SetText(const std::string &text);  // 0xbcd590
  unsigned Size() const;                  // 0xbcd8a0, of the inner container
  bool IsElement();                       // 0xbcd970, whether the next value has no name; forgets it
  bool Enter();                           // 0xbcda10, into the next value if it is a container
  json_spirit::Object LeaveObject() {
    json_spirit::Object object = *boost::get<json_spirit::Object>(&containers.top());
    containers.pop();
    if (!indexes.empty()) indexes.pop();
    if (!indexes.empty()) ++indexes.top();
    return object;
  }
  json_spirit::Array LeaveArray() {
    json_spirit::Array array = *boost::get<json_spirit::Array>(&containers.top());
    containers.pop();
    if (!indexes.empty()) indexes.pop();
    if (!indexes.empty()) ++indexes.top();
    return array;
  }
  bool Get(bool &v);                      // 0xbce334
  bool Get(int &v);                       // 0xbce608
  bool Get(unsigned long &v);             // 0xbce924
  bool Get(long &v);                      // 0xbcebf4
  bool Get(double &v);                    // 0xbcef04
  bool Get(std::string &v);               // 0xbcf1e0
  template <class T> JSONInArchive &Read(const NamedValue<T> &v);
  template <class T> void Load(T &v);
  template <class A, class B> JSONInArchive &Load(std::pair<A, B> &v);
  template <class T> JSONInArchive &Load(Obfuscated<T> &v) {
    T x;
    Load(x);
    v.Set(x);
    return *this;
  }
  template <class T> JSONInArchive &Load(std::vector<T> &v);
  template <class T> JSONInArchive &Load(boost::unordered_set<T> &v);
  template <class K, class V> JSONInArchive &Load(std::map<K, V> &v);
  JSONInArchive &Load(bool &v);           // 0xbce310
  JSONInArchive &Load(unsigned char &v);  // 0xbce5cc
  JSONInArchive &Load(long &v);           // 0xbcebb8
  JSONInArchive &Load(int &v);            // 0xbce8ac
  JSONInArchive &Load(unsigned &v);       // 0xbce8e8
  JSONInArchive &Load(unsigned long &v);  // 0xbcee88
  JSONInArchive &Load(float &v);          // 0xbceec4
  JSONInArchive &Load(double &v);         // 0xbcf198
  JSONInArchive &Load(std::string &v);    // 0xbcf1bc

  static int Kind(const std::stack<Container> &c) { return c.top().which(); }
private:
  void *unknown0;
  std::stack<Container> containers;       // +0x8, from the outside in
  std::stack<unsigned> indexes;           // +0x38, the value read last in each
  std::stack<void *> unknown68;
  bool unknown98;
  std::stack<char> elements;              // +0xa0
};

// A value that reads its own parts, by name. Why Serialize gets the archive twice isn't known.
template <class T> void JSONInArchive::Load(T &v) {
  bool element = IsElement();
  if (!element || Enter()) {
    v.Serialize(*this, *this);
    if (element) {
      switch (Kind(containers)) {
      case 0:
        LeaveObject();
        break;
      case 1:
        LeaveArray();
        break;
      }
    }
  }
}

// Lists; a map is a list of lists of two.
template <class A, class B> JSONInArchive &JSONInArchive::Load(std::pair<A, B> &v) {
  bool element = IsElement();
  if (!element || Enter()) {
    if (Size() >= 2) {
      Load(v.first);
      Load(v.second);
      if (element) LeaveArray();
    }
  }
  return *this;
}

template <class T> JSONInArchive &JSONInArchive::Load(std::vector<T> &v) {
  v.clear();
  bool element = IsElement();
  if (!element || Enter()) {
    for (unsigned i = 0; i < Size(); ++i) {
      T x;
      Load(x);
      v.push_back(x);
    }
    if (element) LeaveArray();
  }
  return *this;
}

template <class T> JSONInArchive &JSONInArchive::Load(boost::unordered_set<T> &v) {
  v.clear();
  bool element = IsElement();
  if (!element || Enter()) {
    for (unsigned i = 0; i < Size(); ++i) {
      T x;
      Load(x);
      v.insert(x);
    }
    if (element) LeaveArray();
  }
  return *this;
}

template <class K, class V> JSONInArchive &JSONInArchive::Load(std::map<K, V> &v) {
  v.clear();
  bool element = IsElement();
  if (!element || Enter()) {
    for (unsigned i = 0; i < Size(); ++i) {
      if (Enter()) {
        K key;
        V x;
        Load(key);
        Load(x);
        v[key] = x;
        LeaveArray();
      }
    }
    if (element) LeaveArray();
  }
  return *this;
}

template <class T> JSONInArchive &JSONInArchive::Read(const NamedValue<T> &v) {
  v.found = false;
  switch (Kind(containers)) {
  case 0: {
    const json_spirit::Object &object = *boost::get<json_spirit::Object>(&containers.top());
    int index = 0;
    for (json_spirit::Object::const_iterator i = object.begin(); i != object.end(); ++index, ++i) {
      if (i->name_ == v.name) {
        try {
          if (!i->value_.is_null()) {
            bool pushed = true;
            if (i->value_.type() == json_spirit::obj_type) {
              containers.push(i->value_.get_obj());
            } else if (i->value_.type() == json_spirit::array_type) {
              containers.push(i->value_.get_array());
            } else {
              indexes.top() = index;
              pushed = false;
            }
            if (pushed) indexes.push(0);
            if (!elements.empty()) elements.pop();
            elements.push(false);
            Load(*v.value);
            if (pushed) {
              indexes.pop();
              containers.pop();
            }
            v.found = true;
          }
        } catch (std::exception &) {
        }
        break;
      }
    }
    break;
  }
  case 1:
    containers.push(*boost::get<json_spirit::Array>(&containers.top()));
    indexes.push(0);
    if (!elements.empty()) elements.pop();
    elements.push(false);
    Load(*v.value);
    indexes.pop();
    containers.pop();
    v.found = true;
    break;
  }
  return *this;
}
