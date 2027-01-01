// BTD5
// MATCH 0x82e27c _GLOBAL__sub_I_ScriptingSystem.cpp
// MATCH 0x82ea9c _ZN15ScriptingSystem8AllocateEPvS0_mm
// MATCH 0x82e810 _ZN10ScriptRefsC2Ev
// MATCH 0x82eb8c _ZN15ScriptingSystem8SetSceneEP13ActiveUiScene
// MATCH 0x82eba4 _ZN15ScriptingSystem4CallEi
// MATCH 0x82e81c _ZN10ScriptRefs7ReleaseEP9lua_Statei
// MATCH 0x82e8dc _ZN15ScriptingSystemC2ER13IBasePointers
// MATCH 0x82eaf0 _ZN15ScriptingSystemD2Ev
// MATCH 0x82ebc4 _ZN15ScriptingSystem9RunScriptERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x59e43c _ZN13ActiveUiSceneD2Ev
// MATCH 0x59e47c _ZN13ActiveUiSceneD0Ev
// MATCH 0x82dda8 __cxx_global_array_dtor
// MATCH 0x82decc __cxx_global_array_dtor.23
// MATCH 0x82dff0 __cxx_global_array_dtor.45
// Runs the game's Lua scripts.
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "scripting.h"
#include "assert_reporter.h"
#include "file_io.h"
#include <boost/scoped_ptr.hpp>
#include <cstdlib>

ScriptRefs::ScriptRefs() : onBackButton(LUA_NOREF), onCleanup(LUA_NOREF), onInit(LUA_NOREF), onUpdate(LUA_NOREF) {}

void ScriptRefs::Release(lua_State *lua, int table) {
  if (onBackButton != LUA_NOREF) luaL_unref(lua, table, onBackButton);
  if (onCleanup != LUA_NOREF) luaL_unref(lua, table, onCleanup);
  if (onInit != LUA_NOREF) luaL_unref(lua, table, onInit);
  if (onUpdate != LUA_NOREF) luaL_unref(lua, table, onUpdate);
  onBackButton = onCleanup = onInit = onUpdate = LUA_NOREF;
}

static ActiveUiScene noScene;

ScriptingSystem::ScriptingSystem(IBasePointers &systems) : systems(systems), lua(0), memory(0), scene(&noScene) {
  SetLuaSystems(&systems);
  searchPaths.push_back("Assets/Scripts/?.lua");
  searchPaths.push_back("Assets/Scripts/?/init.lua");
  lua = lua_newstate(Allocate, &memory);
  if (lua) {
    luaL_openlibs(lua);
    OpenLuaLibraries(lua);
  } else {
    NKAssertReporter::Instance().Report("Scripting/ScriptingSystem.cpp", __PRETTY_FUNCTION__, 67, "Failed to create lua state");
  }
}

void *ScriptingSystem::Allocate(void *memory, void *block, size_t oldSize, size_t newSize) {
  size_t *used = (size_t *)memory;
  if (newSize == 0) {
    *used -= oldSize;
    free(block);
    return 0;
  }
if (block) *used -= oldSize; *used += newSize;
  return realloc(block, newSize);
}

ScriptingSystem::~ScriptingSystem() {
  if (lua) lua_close(lua);
}

void ScriptingSystem::SetScene(ActiveUiScene *s) { scene = s ? s : &noScene; }

bool ScriptingSystem::Call(int arguments) { return CallWithTrace(lua, arguments, LUA_MULTRET) == LUA_OK; }

ScriptRefs ScriptingSystem::RunScript(const std::string &path) {
  ScriptRefs refs;
  boost::scoped_ptr<IFile> file(systems.files->OpenFile(path, systems.files->assets, OPEN_READ));
  if (file) {
    std::string text;
    if (file->ReadString(text)) {
      lua_State *lua = this->lua;
      if (luaL_loadbuffer(lua, text.c_str(), text.size(), path.c_str()) == LUA_OK) {
        if (CallWithTrace(lua, 0, LUA_MULTRET) == LUA_OK) {
          if (lua_istable(lua, -1)) {
            refs.onBackButton = GetReference(lua, "on_back_button", -1, LUA_TFUNCTION);
            refs.onCleanup = GetReference(lua, "on_cleanup", -1, LUA_TFUNCTION);
            refs.onInit = GetReference(lua, "on_init", -1, LUA_TFUNCTION);
            refs.onUpdate = GetReference(lua, "on_update", -1, LUA_TFUNCTION);
          } else {
            NKAssertReporter::Instance().Report("Scripting/ScriptingSystem.cpp", __PRETTY_FUNCTION__, 132, "script '%s' doesn't return a module table to use", path.c_str());
          }
          lua_settop(lua, 0);
        } else {
          NKAssertReporter::Instance().Report("Scripting/ScriptingSystem.cpp", __PRETTY_FUNCTION__, 140, "Failed to execute %s script", path.c_str());
          NKAssertReporter::Instance().Report("Scripting/ScriptingSystem.cpp", __PRETTY_FUNCTION__, 141, "%s", luaL_checkstring(lua, lua_gettop(lua)));
          lua_pop(lua, 1);
        }
      } else {
        NKAssertReporter::Instance().Report("Scripting/ScriptingSystem.cpp", __PRETTY_FUNCTION__, 147, "Failed to load %s script", path.c_str());
        NKAssertReporter::Instance().Report("Scripting/ScriptingSystem.cpp", __PRETTY_FUNCTION__, 148, "%s", luaL_checkstring(lua, lua_gettop(lua)));
        lua_pop(lua, 1);
      }
    } else {
      NKAssertReporter::Instance().Report("Scripting/ScriptingSystem.cpp", __PRETTY_FUNCTION__, 154, "Failed to read script from file");
    }
  }
  return refs;
}
