// The archive behind the saved profile and other JSON files: named values that are read from and written to a json_spirit
// object. All names are ours.
#pragma once
#include <vector>
#include <boost/unordered_map.hpp>
#include <boost/unordered_set.hpp>
#include <map>
#include <stack>
#include <string>
#define JSON_SPIRIT_VALUE_ENABLED
#include <json_spirit_value.h>
#include <boost/variant.hpp>
#include "mc_min.h"

template <class T> struct NamedValue {
  NamedValue(const std::string &n, const T &v) : name(n), value(const_cast<T *>(&v)), found(true) {}
  NamedValue(std::string &n, const T &v, int) : name(std::move(n)), value(const_cast<T *>(&v)), found(true) {}
  std::string name;
  T *value;                   // +0x18
  mutable bool found;         // +0x20, set by Field
};

// The same, moving the name.
template <class T> inline NamedValue<T> Named(std::string n, const T &v) { return NamedValue<T>(n, v, 0); }

// The containers that are open, for reading and for writing.
class JSONArchive {
public:
  typedef boost::variant<json_spirit::Object, json_spirit::Array> Container;

  JSONArchive() : unknownd0(0) {}
  template <class Obj> bool Deserialize(Obj &object, const std::string &text, bool versioned);
  template <class Obj> bool Serialize(const Obj &object, const float &version, std::string &text);
  void Clear();                           // 0xbcd2a4
  std::string Text() const;               // 0xbcd3ac, of the outer object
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
  static int Kind(const std::stack<Container> &c) { return c.top().which(); }

protected:
  float version;                          // read first when a file has one
  std::stack<Container> containers;       // +0x8, from the outside in
  std::stack<unsigned> indexes;           // +0x38, the value read last in each
  std::stack<std::string> names;          // +0x68, for the next values written
  bool named;                             // +0x98, the next value written takes a name
  std::stack<char> elements;              // +0xa0
  int unknownd0;
};

// Takes the values of one container after the other: by name (Field) or in their order (Load of an element).
class JSONInArchive : public JSONArchive {
public:
  static const bool kReading = true;
  template <class T> JSONInArchive &Item(T &v) { return Load(v); }  // a value without a name
  void SetText(const std::string &text);  // 0xbcd590
  unsigned Size() const;                  // 0xbcd8a0, of the inner container
  bool IsElement();                       // 0xbcd970, whether the next value has no name; forgets it
  bool Enter();                           // 0xbcda10, into the next value if it is a container
  bool Get(bool &v);                      // 0xbce334
  bool Get(int &v);                       // 0xbce608
  bool Get(unsigned long &v);             // 0xbce924
  bool Get(long &v);                      // 0xbcebf4
  bool Get(double &v);                    // 0xbcef04
  bool Get(std::string &v);               // 0xbcf1e0
  template <class T> JSONInArchive &Field(const NamedValue<T> &v);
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
  template <class K, class V> JSONInArchive &Load(boost::unordered_map<K, V> &v);
  JSONInArchive &Load(bool &v);           // 0xbce310
  JSONInArchive &Load(unsigned char &v);  // 0xbce5cc
  JSONInArchive &Load(long &v);           // 0xbcebb8
  JSONInArchive &Load(int &v);            // 0xbce8ac
  JSONInArchive &Load(unsigned &v);       // 0xbce8e8
  JSONInArchive &Load(unsigned long &v);  // 0xbcee88
  JSONInArchive &Load(float &v);          // 0xbceec4
  JSONInArchive &Load(double &v);         // 0xbcf198
  JSONInArchive &Load(std::string &v);    // 0xbcf1bc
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

template <class K, class V> JSONInArchive &JSONInArchive::Load(boost::unordered_map<K, V> &v) {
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

template <class T> JSONInArchive &JSONInArchive::Field(const NamedValue<T> &v) {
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

// Builds the containers from the inside out.
class JSONOutArchive : public JSONArchive {
public:
  static const bool kReading = false;
  template <class T> JSONOutArchive &Item(const T &v) { return Save(v); }  // a value without a name
  template <class T> void Field(const NamedValue<T> &v) {
    names.push(v.name);
    named = true;
    Save(*v.value);
  }
  template <class T> void Save(const T &v);
  template <class A, class B> JSONOutArchive &Save(const std::pair<A, B> &v);
  template <class T> JSONOutArchive &Save(const Obfuscated<T> &v) {
    T x = v.Get();
    return Save(x);
  }
  template <class T> JSONOutArchive &Save(const std::vector<T> &v);
  template <class T> JSONOutArchive &Save(const boost::unordered_set<T> &v);
  template <class K, class V> JSONOutArchive &Save(const std::map<K, V> &v);
  template <class K, class V> JSONOutArchive &Save(const boost::unordered_map<K, V> &v);
  JSONOutArchive &Save(const bool &v);           // 0xbce148
  JSONOutArchive &Save(const int &v);            // 0xbce174
  JSONOutArchive &Save(const unsigned &v);       // 0xbce1b4
  JSONOutArchive &Save(const long &v);           // 0xbce1f4
  JSONOutArchive &Save(const unsigned long &v);  // 0xbce234
  JSONOutArchive &Save(const float &v);          // 0xbce274
  JSONOutArchive &Save(const double &v);         // 0xbce2b8
  JSONOutArchive &Save(const std::string &v);    // 0xbce2e4

  bool TakeNamed() {
    bool n = named;
    named = false;
    return n;
  }
  void BeginObject() { containers.push(json_spirit::Object()); }  // 0x724dd4
  void BeginArray() { containers.push(json_spirit::Array()); }    // 0x73cc58
  // Adds a value to the inner container, in an object with the last name.
  template <class T> void Put(const T &v, bool takeName);
};

template <class T> void JSONOutArchive::Put(const T &v, bool takeName) {
  std::string name;
  if (takeName && !names.empty()) {
    name = names.top();
    names.pop();
  }
  if (Kind(containers) == 0)
    boost::get<json_spirit::Object>(&containers.top())->push_back(json_spirit::Pair(name, v));
  else if (Kind(containers) == 1)
    boost::get<json_spirit::Array>(&containers.top())->push_back(json_spirit::Value(v));
}

// A class whose values have no names becomes a list.
template <class T> void JSONOutArchive::Save(const T &v) {
  bool n = TakeNamed();
  BeginObject();
  const_cast<T &>(v).Serialize(*this, *this);
  if (containers.size() > 1) {
    json_spirit::Object object = LeaveObject();
    if (!object.empty() && object.front().name_.empty()) {
      json_spirit::Array array;
      for (json_spirit::Object::iterator i = object.begin(); i != object.end(); ++i) array.push_back(i->value_);
      Put(array, n);
    } else {
      Put(object, n);
    }
  }
}

template <class T> JSONOutArchive &JSONOutArchive::Save(const std::vector<T> &v) {
  bool n = TakeNamed();
  BeginArray();
  for (typename std::vector<T>::const_iterator i = v.begin(); i != v.end(); ++i) Save(*i);
  Put(LeaveArray(), n);
  return *this;
}

template <class T> JSONOutArchive &JSONOutArchive::Save(const boost::unordered_set<T> &v) {
  bool n = TakeNamed();
  BeginArray();
  for (typename boost::unordered_set<T>::const_iterator i = v.begin(); i != v.end(); ++i) Save(*i);
  Put(LeaveArray(), n);
  return *this;
}

template <class A, class B> JSONOutArchive &JSONOutArchive::Save(const std::pair<A, B> &v) {
  bool n = TakeNamed();
  BeginArray();
  Save(v.first);
  Save(v.second);
  Put(LeaveArray(), n);
  return *this;
}

template <class K, class V> JSONOutArchive &JSONOutArchive::Save(const std::map<K, V> &v) {
  bool n = TakeNamed();
  BeginArray();
  for (typename std::map<K, V>::const_iterator i = v.begin(); i != v.end(); ++i) {
    BeginArray();
    Save(i->first);
    Save(i->second);
    Put(LeaveArray(), false);
  }
  Put(LeaveArray(), n);
  return *this;
}

template <class K, class V> JSONOutArchive &JSONOutArchive::Save(const boost::unordered_map<K, V> &v) {
  bool n = TakeNamed();
  BeginArray();
  for (typename boost::unordered_map<K, V>::const_iterator i = v.begin(); i != v.end(); ++i) {
    BeginArray();
    Save(i->first);
    Save(i->second);
    Put(LeaveArray(), false);
  }
  Put(LeaveArray(), n);
  return *this;
}
