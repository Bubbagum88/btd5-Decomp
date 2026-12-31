// The developer console's commands and variables. CommandArgs is named in the binary; the other names are ours.
#pragma once
#include <string>

struct CommandArgs {
  unsigned count;
  char *words[32];  // +0x8
  char text[0x800]; // +0x108
};

struct ConsoleCommand {
  ConsoleCommand(const char *name, const char *help, void (*run)(const CommandArgs &));  // 0x76e2dc

  const char *name;
  const char *help;
  void (*run)(const CommandArgs &);
  ConsoleCommand *next;  // +0x18
};

struct ConsoleVariable {
  ConsoleVariable(const char *name, const char *help, const char *value);  // 0x76e6a0
  void Set(const std::string &text);                                        // 0x76e7cc
  static ConsoleVariable *First();                                          // 0x76e8b0
  static ConsoleVariable *Find(const std::string &name);                    // 0x76e8bc

  const char *name;
  const char *help;
  std::string value;      // +0x10
  float number;           // +0x28
  int whole;              // +0x2c
  ConsoleVariable *next;  // +0x30

  static ConsoleVariable *first;  // 0xbe3df0
};

void ReadConsoleCommands();                                         // 0x76e2f8
void SplitConsoleLine(const std::string &line, CommandArgs &args);  // 0x76e518
