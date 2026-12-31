// The factories that own name tables, as far as the other loaders use them.
#pragma once
#include "flag_string_convertor.h"

class CTowerFactory {
public:
  char pad0[0x80];
  CFlagStringConvertor names;  // +0x80, tower types
};
class CBloonFactory {
public:
  char pad0[0x80];
  CFlagStringConvertor names;  // +0x80, bloon types
};
