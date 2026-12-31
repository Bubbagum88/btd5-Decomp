// A named value that a developer can change while the game runs. All of them form a list. Class name chosen.
#pragma once
#include <string>

class CConsoleVariable {
public:
  CConsoleVariable(const char *name, const char *description, const char *value);  // 0x76e6a0
  ~CConsoleVariable() {}                                                           // 0x756bd4
  void Set(const std::string &value);                                              // 0x76e7cc
  int GetInt() const { return number; }

private:
  const char *name;
  const char *description;  // +0x8
  std::string text;         // +0x10
  float real;               // +0x28
  int number;               // +0x2c
  CConsoleVariable *next;   // +0x30
  static CConsoleVariable *first;  // 0xbe3df0
};
