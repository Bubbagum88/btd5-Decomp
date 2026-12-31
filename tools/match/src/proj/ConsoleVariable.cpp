// BTD5
// MATCH 0x76e6a0 _ZN15ConsoleVariableC2EPKcS1_S1_
// MATCH 0x76e7cc _ZN15ConsoleVariable3SetERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x76e8b0 _ZN15ConsoleVariable5FirstEv
// MATCH 0x76e8bc _ZN15ConsoleVariable4FindERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// Console variables: a text value that is also kept as a float and an int. Names are ours.
#include <cstdlib>
#include "console.h"

ConsoleVariable *ConsoleVariable::first;

ConsoleVariable::ConsoleVariable(const char *name, const char *help, const char *value) {
  this->name = name;
  this->help = help;
  next = first;
  first = this;
  Set(value);
}

void ConsoleVariable::Set(const std::string &text) {
  if (value == text) return;
  value = text;
  const char *s = value.c_str();
  number = (float)atof(s);
  whole = atoi(s);
}

ConsoleVariable *ConsoleVariable::First() { return first; }

ConsoleVariable *ConsoleVariable::Find(const std::string &name) {
  for (ConsoleVariable *v = first; v; v = v->next) {
    if (name == v->name) return v;
  }
  return 0;
}
