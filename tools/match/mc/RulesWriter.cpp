// MATCH 0x857f04 _ZN12CRulesWriterC2Ev
// MATCH 0x857f14 _ZN12CRulesWriterD2Ev
// MATCH 0x857f28 _ZN12CRulesWriter5BeginEv
// MATCH 0x857f38 _ZN12CRulesWriter11BeginObjectERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x85805c _ZN12CRulesWriter3SetERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEi
// MATCH 0x858110 _ZN12CRulesWriter3SetERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x8581d0 _ZN12CRulesWriter3SetERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEf
// MATCH 0x858280 _ZN12StringHelper6FormatIfEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x858684 _ZN12CRulesWriter6AppendERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x8586f0 _ZN12CRulesWriter9EndObjectEv
// MATCH 0x85873c _ZN12CRulesWriter3EndEv
// MATCH 0x85874c _ZN12CRulesWriter10BeginArrayERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x8587e8 _ZN12CRulesWriter10AddToArrayERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x858884 _ZN12CRulesWriter8EndArrayEv
// MATCH 0x858894 _ZNK12CRulesWriter5ParseEv
// MATCH 0x2e98ec _GLOBAL__sub_I_RulesWriter.cpp
// MATCH 0x668e80 _ZNSt6__ndk113basic_ostreamIcNS_11char_traitsIcEEElsEf
// MATCH 0x8589d8 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEfEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x8589dc _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEfEEvRNS3_13basic_ostreamIT_T0_EEPKv
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include "rules_writer.h"
#include "string_helper.h"

extern template std::string StringHelper::Format<int>(std::string format, int value);

CRulesWriter::CRulesWriter() : members(0), elements(0), objects(0), depth(0) {}
CRulesWriter::~CRulesWriter() {}

void CRulesWriter::Begin() { text = "{\n"; }

void CRulesWriter::BeginObject(const std::string &name) {
  if (objects > 0) text += ",\n";
  ++objects;
  text += "\"" + name + "\" : {\n";
  members = 0;
  ++depth;
}

void CRulesWriter::Set(const std::string &name, int value) {
  std::string number = StringHelper::Format("%d", value);
  Set(name, number);
}

void CRulesWriter::Set(const std::string &name, const std::string &value) {
  if (members > 0) text += ",\n";
  text += "\"";
  text += name;
  text += "\" : ";
  text += value;
  ++members;
}

void CRulesWriter::Set(const std::string &name, float value) {
  std::string number = StringHelper::Format("%f", value);
  Set(name, number);
}

void CRulesWriter::Append(const std::string &m) {
  if (members > 0) text += ",\n";
  text += m;
  ++members;
}

void CRulesWriter::EndObject() {
  text += "\n";
  text += "}";
  --depth;
}

void CRulesWriter::End() { text += "}\n"; }

void CRulesWriter::BeginArray(const std::string &name) {
  elements = 0;
  if (members > 0) text += ",\n";
  text += "\"";
  text += name;
  text += "\" : ";
  text += "[\n";
}

void CRulesWriter::AddToArray(const std::string &value) {
  if (elements > 0) text += ",\n";
  text += "\"";
  text += value;
  text += "\"";
  ++elements;
}

void CRulesWriter::EndArray() { text += "\n]\n"; }

// A failed read or a value that is not an object gives an empty object.
json_spirit::mObject CRulesWriter::Parse() const {
  json_spirit::mValue value;
  json_spirit::mObject out;
  if (json_spirit::read_string(text, value)) {
    try {
      out = value.get_obj();
    } catch (const std::exception &) {
    }
  }
  return out;
}
