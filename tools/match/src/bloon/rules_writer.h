// Writes the rules of a battle as JSON text. Names are ours.
#pragma once
#include <string>
#include "json_reader.h"

class CRulesWriter {
public:
  CRulesWriter();
  ~CRulesWriter();
  void Begin();
  void BeginObject(const std::string &name);
  void Set(const std::string &name, int value);
  void Set(const std::string &name, const std::string &value);  // the text of a value
  void Set(const std::string &name, float value);
  void Append(const std::string &members);  // "name" : value pairs that are text already
  void EndObject();
  void End();
  void BeginArray(const std::string &name);
  void AddToArray(const std::string &value);
  void EndArray();
  json_spirit::mObject Parse() const;

private:
  std::string text;
  int members, elements, objects, depth;  // +0x18, the first three say whether a comma is needed
};
