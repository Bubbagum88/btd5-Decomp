// What the game's Lua functions share. The names are ours; the texts are the binary's.
#pragma once
#include "colour.h"
#define JSON_SPIRIT_MVALUE_ENABLED
#include "json_spirit_value.h"
#include "vec2.h"
#include <lua.hpp>
#include <string>

class CBasePositionableObject;
class CTextureManager;
class CTextureLoader;
class CInput;
class CFontManager;
class CBaseFileIO;
class CTransitions;
class CLoc;
class ScriptingSystem;

// The systems of the game (IBasePointers is in the binary), without the table of functions that CApp has.
struct IBasePointers {
  CTextureManager *textures;
  CTextureLoader *textureLoader;
  CInput *input;             // +0x10
  void *unknown18;
  CFontManager *fonts;       // +0x20
  CBaseFileIO *files;        // +0x28
  void *unknown30[3];
  CTransitions *transitions;  // +0x48
  void *unknown50[12];
  CLoc *loc;                 // +0xb0
  void *unknownb8[3];
  ScriptingSystem *scripting;  // +0xd0
};

// An object of the game as Lua sees it.
struct SLuaObject {
  void *object;
  CBasePositionableObject *(*convert)(void *);
};

IBasePointers *GetLuaSystems(lua_State *lua);                                                // 0x8a06d0
void SetLuaSystems(IBasePointers *systems);                                                  // 0x8a0708
bool CheckBool(lua_State *lua, int at);                                                      // 0x8a0714
int GetReference(lua_State *lua, const char *name, int table, int type);                     // 0x8a074c
Vec2 CheckVec2(lua_State *lua, int at);                                                      // 0x8a07dc
SFloatColour CheckVec4(lua_State *lua, int at);                                              // 0x8a08b0
bool OptionalBool(lua_State *lua, int at, bool value);                                       // 0x8a09fc
int CallWithTrace(lua_State *lua, int arguments, int results);                               // 0x8a0a50
void PushJson(lua_State *lua, const json_spirit::mValue &value);                             // 0x8a0ae8
void PushVec2(lua_State *lua, const Vec2 &v);                                                // 0x8a0da4
int AddSearcher(lua_State *lua, lua_CFunction searcher, int place);                          // 0x8a0e08
int InsertInTable(lua_State *lua, int table, int value, int place);                          // 0x8a0ecc
CBasePositionableObject *ToObject(lua_State *lua, int at);                                   // 0x8a0fb8
