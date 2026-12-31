// Reading and writing named JSON values. All names are ours.
// MATCH 0xbcd2a4 _ZN13JSONInArchive5ClearEv
// MATCH 0xbcd3ac _ZNK13JSONInArchive4TextEv
// MATCH 0xbcd590 _ZN13JSONInArchive7SetTextERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0xbcd8a0 _ZNK13JSONInArchive4SizeEv
// MATCH 0xbcd970 _ZN13JSONInArchive9IsElementEv
// MATCH 0xbcda10 _ZN13JSONInArchive5EnterEv
// NEAR  0xbce334 _ZN13JSONInArchive3GetERb
// NEAR  0xbce608 _ZN13JSONInArchive3GetERi
// NEAR  0xbce924 _ZN13JSONInArchive3GetERm
// NEAR  0xbcebf4 _ZN13JSONInArchive3GetERl
// NEAR  0xbcef04 _ZN13JSONInArchive3GetERd
// MATCH 0xbcf1e0 _ZN13JSONInArchive3GetERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0xbce310 _ZN13JSONInArchive4LoadERb
// MATCH 0xbce5cc _ZN13JSONInArchive4LoadERh
// MATCH 0xbce8ac _ZN13JSONInArchive4LoadERi
// MATCH 0xbce8e8 _ZN13JSONInArchive4LoadERj
// MATCH 0xbcebb8 _ZN13JSONInArchive4LoadERl
// MATCH 0xbcee88 _ZN13JSONInArchive4LoadERm
// MATCH 0xbceec4 _ZN13JSONInArchive4LoadERf
// MATCH 0xbcf198 _ZN13JSONInArchive4LoadERd
// MATCH 0xbcf1bc _ZN13JSONInArchive4LoadERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
#include "json_archive.h"

namespace json_spirit {
bool read_string(const std::string &text, Value &value);                        // 0xcba8cc
std::string write_string(const Value &value, unsigned options, unsigned precision = 0);  // 0xcc8598
}

void JSONInArchive::Clear() {
  while (!elements.empty()) elements.pop();
  while (!containers.empty()) containers.pop();
  while (!indexes.empty()) indexes.pop();
}

std::string JSONInArchive::Text() const {
  return json_spirit::write_string(json_spirit::Value(*boost::get<json_spirit::Object>(&containers.top())), 4);
}

void JSONInArchive::SetText(const std::string &text) {
  Clear();
  json_spirit::Value value;
  json_spirit::read_string(text, value);
  containers.push(json_spirit::Object(static_cast<const json_spirit::Value &>(value).get_obj()));
  indexes.push(0);
}

unsigned JSONInArchive::Size() const {
  if (containers.empty()) return 0;
  if (containers.top().which() == 0) return boost::get<json_spirit::Object>(&containers.top())->size();
  if (containers.top().which() == 1) return boost::get<json_spirit::Array>(&containers.top())->size();
  return 0;
}

bool JSONInArchive::IsElement() {
  if (elements.empty()) return true;
  char element = elements.top();
  elements.pop();
  return element;
}

bool JSONInArchive::Enter() {
  if (Kind(containers) == 0) {
    json_spirit::Value &value = boost::get<json_spirit::Object>(&containers.top())->at(indexes.top()).value_;
    if (!value.is_null()) {
      if (value.type() == json_spirit::obj_type)
        containers.push(value.get_obj());
      else if (value.type() == json_spirit::array_type)
        containers.push(value.get_array());
      indexes.push(0);
      return true;
    }
  } else if (Kind(containers) == 1) {
    json_spirit::Value &value = boost::get<json_spirit::Array>(&containers.top())->at(indexes.top());
    if (!value.is_null()) {
      if (value.type() == json_spirit::obj_type)
        containers.push(value.get_obj());
      else if (value.type() == json_spirit::array_type)
        containers.push(value.get_array());
      indexes.push(0);
      return true;
    }
  }
  ++indexes.top();
  return false;
}

#define GET(Type)                                                                       \
  bool JSONInArchive::Get(Type &v) {                                                                   \
    bool element = IsElement();                                                                        \
    if (indexes.top() >= Size()) {                                                                     \
      if (element) ++indexes.top();                                                                    \
      return false;                                                                                    \
    }                                                                                                  \
    bool ok = false;                                                                                   \
    switch (Kind(containers)) {                                                                        \
      case 1:                                                                                          \
        v = boost::get<json_spirit::Array>(&containers.top())->at(indexes.top()).get_value<Type>();    \
        ok = true;                                                                                     \
        break;                                                                                         \
      case 0:                                                                                          \
        v = boost::get<json_spirit::Object>(&containers.top())->at(indexes.top()).value_.get_value<Type>();\
        ok = true;                                                                                     \
        break;                                                                                         \
    }                                                                                                  \
    if (element) ++indexes.top();                                                                      \
    return ok;                                                                                         \
  }
GET(bool)
GET(int)
GET(unsigned long)
GET(long)
GET(double)
GET(std::string)

#define LOAD(Type, As)                             \
  JSONInArchive &JSONInArchive::Load(Type &v) {    \
    As value;                                      \
    Get(value);                                    \
    v = value;                                     \
    return *this;                                  \
  }
JSONInArchive &JSONInArchive::Load(bool &v) {
  Get(v);
  return *this;
}
LOAD(unsigned char, int)
LOAD(int, int)
LOAD(unsigned, unsigned long)
LOAD(long, long)
LOAD(unsigned long, unsigned long)
LOAD(float, double)
JSONInArchive &JSONInArchive::Load(double &v) {
  Get(v);
  return *this;
}
JSONInArchive &JSONInArchive::Load(std::string &v) {
  Get(v);
  return *this;
}

