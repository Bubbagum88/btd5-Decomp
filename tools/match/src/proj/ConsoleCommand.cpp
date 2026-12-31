// BTD5
// MATCH 0x76da0c __cxx_global_array_dtor
// MATCH 0x76db30 _GLOBAL__sub_I_ConsoleCommand.cpp
// MATCH 0x76dd58 _ZN12_GLOBAL__N_110list_var_fERK11CommandArgs
// MATCH 0x76dd5c _ZN12_GLOBAL__N_110list_cmd_fERK11CommandArgs
// MATCH 0x76dd60 _ZN12_GLOBAL__N_16help_fERK11CommandArgs
// MATCH 0x76dfa4 _ZN12_GLOBAL__N_17print_fERK11CommandArgs
// MATCH 0x76e0fc _ZN12_GLOBAL__N_15set_fERK11CommandArgs
// MATCH 0x76e2dc _ZN14ConsoleCommandC2EPKcS1_PFvRK11CommandArgsE
// MATCH 0x76e2f8 _Z19ReadConsoleCommandsv
// NEAR  0x76e518 _Z16SplitConsoleLineRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEER11CommandArgs
// The developer console: commands and variables register themselves in two linked lists, and typed lines are split
// into words and run. The file name Console/ConsoleCommand.cpp, CommandArgs and the names of the five command
// functions are in the binary; the class and member names are ours. What the commands printed was compiled out,
// so list_cmd, list_var, help and print only do their look-ups.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <string>
#include "assert_reporter.h"

#include "console.h"

static ConsoleCommand *sFirst;  // 0xbe3c88

struct ConsoleInput {
  static char text[0x4000];  // 0xbdfc68
  static unsigned unknown;   // 0xbe3c68
  static unsigned length;    // 0xbe3c6c
};
char ConsoleInput::text[0x4000];
unsigned ConsoleInput::unknown;
unsigned ConsoleInput::length;

#define CONSOLE_FILE "Console/ConsoleCommand.cpp"

namespace {

void list_var_f(const CommandArgs &args) {
  for (ConsoleVariable *v = ConsoleVariable::First(); v; v = v->next) {
  }
}

void list_cmd_f(const CommandArgs &args) {
  for (ConsoleCommand *c = sFirst; c; c = c->next) {
  }
}

ConsoleCommand *FindCommand(const std::string &name) {
  for (ConsoleCommand *c = sFirst; c; c = c->next) {
    if (name == c->name) return c;
  }
  return 0;
}

void help_f(const CommandArgs &args) {
  if (args.count != 2) {
    NKAssertReporter::Instance().Report(CONSOLE_FILE, __PRETTY_FUNCTION__, 0x1e, "usage: help <NAME>");
    return;
  }
  if (FindCommand(args.words[1])) return;
  if (ConsoleVariable::Find(args.words[1])) return;
  NKAssertReporter::Instance().Report(CONSOLE_FILE, __PRETTY_FUNCTION__, 0x28,
                                      "No command or variable found with name \"%s\"", args.words[1]);
}

void print_f(const CommandArgs &args) {
  if (args.count != 2) {
    NKAssertReporter::Instance().Report(CONSOLE_FILE, __PRETTY_FUNCTION__, 0x31, "usage: print <VAR_NAME>");
    return;
  }
  ConsoleVariable *variable = ConsoleVariable::Find(args.words[1]);
  if (!variable) {
    NKAssertReporter::Instance().Report(CONSOLE_FILE, __PRETTY_FUNCTION__, 0x37, "variable \"%s\" doesn't exist",
                                        args.words[1]);
    return;
  }
}

void set_f(const CommandArgs &args) {
  if (args.count != 3) {
    NKAssertReporter::Instance().Report(CONSOLE_FILE, __PRETTY_FUNCTION__, 0x3f, "usage: set <VAR_NAME> <VALUE>");
    return;
  }
  ConsoleVariable *variable = ConsoleVariable::Find(args.words[1]);
  if (!variable) {
    NKAssertReporter::Instance().Report(CONSOLE_FILE, __PRETTY_FUNCTION__, 0x45, "variable \"%s\" doesn't exist",
                                        args.words[1]);
    return;
  }
  variable->Set(args.words[2]);
}

ConsoleCommand list_var("list_var", "Lists all available ConsoleVariables", list_var_f);
ConsoleCommand list_cmd("list_cmd", "Lists all available ConsoleCommands", list_cmd_f);
ConsoleCommand help("help", "Prints the description of a ConsoleCommand or Variable", help_f);
ConsoleCommand print("print", "Prints the value of a ConsoleVariable", print_f);
ConsoleCommand set("set", "Sets a ConsoleVariable value", set_f);

}  // namespace

ConsoleCommand::ConsoleCommand(const char *name, const char *help, void (*run)(const CommandArgs &))
    : name(name), help(help), run(run) {
  next = sFirst;
  sFirst = this;
}


// The command with this name, which also moves to the front of the list.
static ConsoleCommand *FindAndMoveToFront(const char *name) {
  ConsoleCommand *previous = 0;
  for (ConsoleCommand *command = sFirst; command; command = command->next) {
    if (strcmp(command->name, name) == 0) {
      if (previous) previous->next = command->next;
      if (command != sFirst) command->next = sFirst;
      sFirst = command;
      return command;
    }
    previous = command;
  }
  return 0;
}// Runs every whole line typed so far. A command that is found moves to the front of the list.
void ReadConsoleCommands() {
  while (ConsoleInput::length) {
    size_t end = 0;
    for (; end != ConsoleInput::length; ++end) {
      if (ConsoleInput::text[end] == '\n' || ConsoleInput::text[end] == '\r') break;
    }
    ConsoleInput::text[end] = 0;
    std::string line(ConsoleInput::text);
    if (end == ConsoleInput::length) {
      ConsoleInput::length = 0;
    } else {
      ConsoleInput::length -= end + 1;
      memmove(ConsoleInput::text, &ConsoleInput::text[end + 1], ConsoleInput::length);
    }
    CommandArgs args;
    args.count = 0;
    SplitConsoleLine(line, args);
    if (args.count) {
      ConsoleCommand *command = FindAndMoveToFront(args.words[0]);
      if (command) command->run(args);
    }
  }
}

// Words are split at white space; a word that starts with a quote runs to the closing quote. At most 32 words.
// Not exact: the same instructions in another block order (about 25 variants tried).
void SplitConsoleLine(const std::string &line, CommandArgs &args) {
  size_t size = std::min(line.size(), (size_t)0x7ff);
  char *at = args.text;
  args.count = 0;
  args.words[0] = at;
  memcpy(at, line.data(), size);
  char *end = at + size;
  *end = 0;
  for (; at < end && args.count < 32; ++at) {
    if (isspace(*at)) {
      if (args.words[args.count] != at) {
        args.count++;
        *at = 0;
        if (args.count >= 32) return;
      }
      args.words[args.count] = at + 1;
    } else if (*at == '"' && args.words[args.count] == at) {
      args.words[args.count++] = at + 1;
      at = std::find(at + 1, end, '"');
      if (at < end) {
        *at = 0;
        if (args.count >= 32) return;
        args.words[args.count] = at + 1;
      } else if (args.count < 32) {
        args.words[args.count] = at;
      }
    }
  }
  if (args.count >= 32) return;
  if (args.words[args.count] != end) args.count++;
}

