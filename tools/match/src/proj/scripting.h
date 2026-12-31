// Runs the game's Lua scripts. ScriptingSystem, RunScript, ScriptRefs, IBasePointers and ActiveUiScene are in the binary; the rest is ours.
#pragma once
#include "lua_helper.h"
#include <vector>

class CBaseButton;
class IButtonDelegate;
class CAssetBag;

// The functions of a screen's script.
struct ScriptRefs {
  ScriptRefs();                                   // 0x82e810
  void Release(lua_State *lua, int table);        // 0x82e81c
  int onBackButton, onCleanup, onInit, onUpdate;
};

// Where the scripts of a screen put what they make.
class ActiveUiScene {
public:
  ActiveUiScene() : root(0), delegate(0), assets(0) {}
  virtual ~ActiveUiScene() {}                     // 0x59e43c
  struct SCallback {
    SCallback(int f, CBaseButton *b) : function(f), button(b) {}
    int function;
    CBaseButton *button;
  };
  CBasePositionableObject *root;       // +0x8
  std::vector<CBaseButton *> buttons;  // +0x10
  IButtonDelegate *delegate;           // +0x28
  CAssetBag *assets;                   // +0x30
  std::vector<SCallback> callbacks;    // +0x38
};

class ScriptingSystem {
public:
  ScriptingSystem(IBasePointers &systems);        // 0x82e8dc
  ~ScriptingSystem();                             // 0x82eaf0
  void SetScene(ActiveUiScene *scene);             // 0x82eb8c
  bool Call(int arguments);                       // 0x82eba4
  ScriptRefs RunScript(const std::string &path);  // 0x82ebc4

  static void *Allocate(void *memory, void *block, size_t oldSize, size_t newSize);  // 0x82ea9c

  IBasePointers &systems;
  lua_State *lua;
  std::vector<std::string> searchPaths;           // +0x10
  size_t memory;                                  // +0x28
  ActiveUiScene *scene;                            // +0x30

};

void OpenLuaLibraries(lua_State *lua);            // 0x87c214
