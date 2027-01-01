// BTD5
// MATCH 0x596b94 _Z15RegisterScriptsPv
// MATCH 0x596c4c _ZL15luaopen_profileP9lua_State
// MATCH 0x596cc4 _ZL14luaopen_screenP9lua_State
// MATCH 0x596d24 _ZL11luaopen_sfxP9lua_State
// MATCH 0x596d84 _ZL22luaopen_special_eventsP9lua_State
// MATCH 0x596e1c _ZL10luaopen_uiP9lua_State
// MATCH 0x596ebc _ZL14luaopen_windowP9lua_State
// MATCH 0x596f4c _ZL34profile_get_monkeymoney_multiplierP9lua_State
// MATCH 0x596f78 _ZL32profile_get_collectible_currencyP9lua_State
// MATCH 0x596fac _ZL36profile_get_collectible_reward_indexP9lua_State
// MATCH 0x596fe4 _ZL33profile_give_collectible_currencyP9lua_State
// MATCH 0x597028 _ZL12profile_saveP9lua_State
// MATCH 0x59705c _ZL36profile_set_collectible_reward_indexP9lua_State
// MATCH 0x5970c4 _ZL38profile_try_spend_collectible_currencyP9lua_State
// MATCH 0x597118 _ZL11screen_killP9lua_State
// MATCH 0x59717c _ZL8sfx_playP9lua_State
// MATCH 0x59731c _ZL38special_events_give_collectible_rewardP9lua_State
// MATCH 0x59754c _ZL37special_events_show_collectible_popupP9lua_State
// MATCH 0x597940 _ZL15ui_make_scissorP9lua_State
// MATCH 0x597a58 _ZL22ui_set_scissor_enabledP9lua_State
// MATCH 0x597ae0 _ZL24ui_get_agent_avatar_iconP9lua_State
// MATCH 0x597c18 _ZL24ui_get_tower_avatar_iconP9lua_State
// MATCH 0x597cf4 _ZL18window_has_bordersP9lua_State
// The functions that the scripts of the collectible event's pop-ups call. The texts are the binary's, most names are ours.
#include "../proj/scripting.h"
#include "../proj/positionable.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "../screen/special_events.h"
#include "../screen/flag_string_convertor.h"
#include <boost/function.hpp>
#include <functional>
#include <map>

class CFileSystem;
class CGameSystemPointers;

class CPlayerProfileV1 {
public:
  void AddCurrency(unsigned n);    // 0x4a88e8
  bool SpendCurrency(unsigned n);  // 0x4a88f8
};

class CPlayerProfile : public CPlayerProfileV1 {
public:
  void Save(CFileSystem *files, bool unknown1, bool unknown2);  // 0x48ab5c
  char unknown0[0x4f8];
  unsigned collectibleCurrency;  // +0x4f8
  unsigned collectibleReward;  // +0x4fc
};


struct STowerInfo {
  char unknown0[0x20];
  std::string name;  // +0x20
};

class CTowerFactory {
public:
  STowerInfo *GetInfoByType(unsigned long type);  // 0x390d24
  char unknown0[0x80];
  CFlagStringConvertor names;  // +0x80
};

class CBaseScreen {
public:
  virtual ~CBaseScreen();
  CBaseScreen *FindFromSelf(const std::string &name);  // 0x75db58
};

class CTrackSelectionScreen : public CBaseScreen {
public:
  virtual ~CTrackSelectionScreen();
  void ShowCollectibleInfo(int button);  // 0x6f4f8c
};

class CPopupScreenBase {
public:
  void ClosePopup();                                      // 0x6a4850
  void HideAllButtons(boost::function1<void, int> then);  // 0x6a4ca0
};

class GameActiveUiScene : public ActiveUiScene {
public:
  CPopupScreenBase *popup;  // +0x50
};

class CMultipliers {
public:
  static CMultipliers *Get();  // 0x435530
  float Find(int kind) const;  // 0x43594c
};

class C_GameSFXManager {
public:
  static C_GameSFXManager *Instance();  // 0x433664
  int Find(std::string name);           // 0x4342a4
  void Play(int sound);                 // 0x4337fc
};

class CGameRewardData {
public:
  typedef std::map<unsigned long, unsigned> Counts;
  static CGameRewardData ReadFromJSON(const json_spirit::mObject &object, CGameSystemPointers &systems, bool doubled);  // 0x4ac09c
  void Give(CPlayerProfile *profile, CGameSystemPointers &systems) const;                                             // 0x4aca20
  unsigned monkeyMoney, tokens, multiplier, multiplierHours;
  int specialItem;
  Counts agents, towers;
};

class IEvent {
public:
  virtual ~IEvent() {}
  virtual bool CanWait() { return false; }
};
class CollectibleRewardIndexUpdated : public IEvent {};

class NKManager {
public:
  NKManager();       // 0x7f6700
  int64_t GetTime();  // 0x7f6cf0
  static NKManager *Get() {
    if (!instance) instance = new NKManager();
    return instance;
  }
  static NKManager *instance;
  char unknown0[0x90];
};

class CEventManager {
public:
  void Send(IEvent *event);  // 0x799920
};

namespace BTD5 {
class CScissorObject : public CBasePositionableObject {
public:
  CScissorObject();  // 0x5110f0
  virtual void Draw(bool withChildren);
  bool on;  // +0xc8
};
}  // namespace BTD5

// The game's systems, of which Lua only sees the IBasePointers half.
struct SSystemsHead {
  void *unknown0;
};
class CGameSystemPointers : public SSystemsHead, public IBasePointers {
public:
  char unknowne0[0x138 - 0xe0];
  CTowerFactory *towerFactory;  // +0x138
  char unknown140[0x180 - 0x140];
  CPlayerProfile *profile;  // +0x180

  CEventManager *events() { return (CEventManager *)unknownb8[1]; }        // +0xc8
};

static inline CGameSystemPointers *GetGame(lua_State *lua) { return static_cast<CGameSystemPointers *>(GetLuaSystems(lua)); }

static inline ActiveUiScene &GetScene(IBasePointers *systems) { return *systems->scripting->scene; }

// profile
static int profile_get_monkeymoney_multiplier(lua_State *lua) {
  lua_pushnumber(lua, CMultipliers::Get()->Find(101));
  return 1;
}
static int profile_get_collectible_currency(lua_State *lua) {
  lua_pushinteger(lua, GetGame(lua)->profile->collectibleCurrency);
  return 1;
}
static int profile_get_collectible_reward_index(lua_State *lua) {
  lua_pushinteger(lua, GetGame(lua)->profile->collectibleReward + 1);
  return 1;
}
static int profile_give_collectible_currency(lua_State *lua) {
  CGameSystemPointers *game = GetGame(lua);
  int amount = luaL_checkinteger(lua, 1);
  game->profile->AddCurrency(amount);
  return 0;
}
static int profile_save(lua_State *lua) {
  CGameSystemPointers *game = GetGame(lua);
  game->profile->Save((CFileSystem *)game->files, true, true);
  return 0;
}
static int profile_set_collectible_reward_index(lua_State *lua) {
  CGameSystemPointers *game = GetGame(lua);
  game->profile->collectibleReward = luaL_checkinteger(lua, 1) - 1;
  game->events()->Send(new CollectibleRewardIndexUpdated);
  return 0;
}
static int profile_try_spend_collectible_currency(lua_State *lua) {
  CGameSystemPointers *game = GetGame(lua);
  int amount = luaL_checkinteger(lua, 1);
  lua_pushboolean(lua, game->profile->SpendCurrency(amount));
  return 1;
}

// screen
static int screen_kill(lua_State *lua) {
  GameActiveUiScene *scene = dynamic_cast<GameActiveUiScene *>(&GetScene(GetLuaSystems(lua)));
  if (!scene || !scene->delegate) return luaL_error(lua, "scene is not set");
  scene->popup->ClosePopup();
  return 0;
}

// sfx
static int sfx_play(lua_State *lua) {
  const char *name = luaL_checkstring(lua, 1);
  luaL_argcheck(lua, name != 0, 1, "null string found");
  int sound = C_GameSFXManager::Instance()->Find(name);
  C_GameSFXManager::Instance()->Play(sound);
  lua_pushinteger(lua, sound);
  return 1;
}

// special_events
static int special_events_give_collectible_reward(lua_State *lua) {
  CGameSystemPointers *game = GetGame(lua);
  const char *id = luaL_checkstring(lua, 1);
  int index = luaL_checkinteger(lua, 2);
  CSpecialEvents *events = CSpecialEvents::Get();
  if (!events) return luaL_error(lua, "no special events");
  CBTD5SpecialEvents::CollectibleEvent *event =
      dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(events->FindById(id));
  int at = index - 1;
  luaL_argcheck(lua, event != 0, 1, "event doesn't exist");
  luaL_argcheck(lua, index >= 1 && (unsigned)at < event->rewardData.size(), 2, "invalid reward index");
  CGameRewardData reward = CGameRewardData::ReadFromJSON(event->rewardData[at], *game, true);
  reward.Give(game->profile, *game);
  return 0;
}
static int special_events_show_collectible_popup(lua_State *lua) {
  IBasePointers *systems = GetLuaSystems(lua);
  GameActiveUiScene *scene = dynamic_cast<GameActiveUiScene *>(&GetScene(systems));
  if (!scene || !scene->delegate) return luaL_error(lua, "scene is not set");
  CTrackSelectionScreen *screen = dynamic_cast<CTrackSelectionScreen *>(
      ((CBaseScreen *)systems->unknown30[0])->FindFromSelf("TrackSelectionScreen"));
  if (!screen) return 0;
  CSpecialEvents *events = CSpecialEvents::Get();
  if (!events) return luaL_error(lua, "no special events");
  if (!dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(
          events->FindRunning(CBTD5SpecialEvents::kCollectible, NKManager::Get()->GetTime())))
    return luaL_error(lua, "no collectable events");
  scene->popup->HideAllButtons(std::bind1st(std::mem_fun(&CTrackSelectionScreen::ShowCollectibleInfo), screen));
  return 0;
}

// ui
static int ui_make_scissor(lua_State *lua) {
  ActiveUiScene *scene = GetLuaSystems(lua)->scripting->scene;
  if (!scene->root) return luaL_error(lua, "scene not set");
  Vec2 at = CheckVec2(lua, 1);
  Vec2 size = CheckVec2(lua, 2);
  BTD5::CScissorObject *scissor = new BTD5::CScissorObject;
  scissor->MoveTo(at);
  scissor->SetSize(size);
  scissor->SetParent(scene->root);
  lua_newtable(lua);
  SLuaObject *o = (SLuaObject *)lua_newuserdata(lua, sizeof(SLuaObject));
  o->object = scissor;
  struct Convert {
    static CBasePositionableObject *Run(void *object) { return (BTD5::CScissorObject *)object; }
  };
  o->convert = &Convert::Run;
  return 1;
}
static int ui_set_scissor_enabled(lua_State *lua) {
  luaL_checktype(lua, 1, LUA_TUSERDATA);
  BTD5::CScissorObject *scissor = dynamic_cast<BTD5::CScissorObject *>(ToObject(lua, 1));
  luaL_argcheck(lua, scissor != 0, 1, "not a CScissorObject");
  scissor->on = CheckBool(lua, 2);
  return 0;
}
static int ui_get_agent_avatar_icon(lua_State *lua) {
  CGameSystemPointers *game = GetGame(lua);
  const char *name = luaL_checkstring(lua, 1);
  unsigned long type = game->towerFactory->names.Find(0, name);
  STowerInfo *info = game->towerFactory->GetInfoByType(type);
  if (info) lua_pushstring(lua, info->name.c_str());
  return 1;
}
static int ui_get_tower_avatar_icon(lua_State *lua) {
  const char *name = luaL_checkstring(lua, 1);
  std::string icon = StringHelper::Format("%s_avatar", name);
  lua_pushstring(lua, icon.c_str());
  return 1;
}

// window
static int window_has_borders(lua_State *lua) {
  CBaseScreen *screens = (CBaseScreen *)GetLuaSystems(lua)->unknown30[0];
  CBaseScreen *borders = screens->FindFromSelf("InGameBorders");
  lua_pushboolean(lua, borders != 0);
  return 1;
}

// Modules. The ones that Lua already has get the functions added to their tables.

static int luaopen_profile(lua_State *lua) {
  const luaL_Reg functions[] = {{"get_monkeymoney_multiplier", profile_get_monkeymoney_multiplier},
                                {"get_collectible_currency", profile_get_collectible_currency},
                                {"get_collectible_reward_index", profile_get_collectible_reward_index},
                                {"give_collectible_currency", profile_give_collectible_currency},
                                {"save", profile_save},
                                {"set_collectible_reward_index", profile_set_collectible_reward_index},
                                {"try_spend_collectible_currency", profile_try_spend_collectible_currency},
                                {NULL, NULL}};
  luaL_newlib(lua, functions);
  return 1;
}
static int luaopen_screen(lua_State *lua) {
  const luaL_Reg functions[] = {{"kill", screen_kill}, {NULL, NULL}};
  luaL_newlib(lua, functions);
  return 1;
}
static int luaopen_sfx(lua_State *lua) {
  const luaL_Reg functions[] = {{"play", sfx_play}, {NULL, NULL}};
  luaL_newlib(lua, functions);
  return 1;
}
static int luaopen_special_events(lua_State *lua) {
  const luaL_Reg functions[] = {{"give_collectible_reward", special_events_give_collectible_reward},
                                {"show_collectible_popup", special_events_show_collectible_popup},
                                {NULL, NULL}};
  if (lua_getglobal(lua, luaL_checkstring(lua, 1)) != LUA_TTABLE) {
    lua_pop(lua, 1);
    luaL_checkversion(lua);
    luaL_newlibtable(lua, functions);
  }
  luaL_setfuncs(lua, functions, 0);
  return 1;
}
static int luaopen_ui(lua_State *lua) {
  const luaL_Reg functions[] = {{"get_agent_avatar_icon", ui_get_agent_avatar_icon},
                                {"get_tower_avatar_icon", ui_get_tower_avatar_icon},
                                {"make_scissor", ui_make_scissor},
                                {"set_scissor_enabled", ui_set_scissor_enabled},
                                {NULL, NULL}};
  if (lua_getglobal(lua, luaL_checkstring(lua, 1)) != LUA_TTABLE) {
    lua_pop(lua, 1);
    luaL_checkversion(lua);
    luaL_newlibtable(lua, functions);
  }
  luaL_setfuncs(lua, functions, 0);
  return 1;
}
static int luaopen_window(lua_State *lua) {
  const luaL_Reg functions[] = {{"has_borders", window_has_borders}, {NULL, NULL}};
  if (lua_getglobal(lua, luaL_checkstring(lua, 1)) != LUA_TTABLE) {
    lua_pop(lua, 1);
    luaL_checkversion(lua);
    luaL_newlibtable(lua, functions);
  }
  luaL_setfuncs(lua, functions, 0);
  return 1;
}

void RegisterScripts(void *state) {
  lua_State *lua = (lua_State *)state;
  const luaL_Reg modules[] = {{"profile", luaopen_profile},
                              {"screen", luaopen_screen},
                              {"sfx", luaopen_sfx},
                              {"special_events", luaopen_special_events},
                              {"ui", luaopen_ui},
                              {"window", luaopen_window},
                              {NULL, NULL}};
  for (const luaL_Reg *m = modules; m->func; ++m) {
    luaL_getsubtable(lua, LUA_REGISTRYINDEX, "_LOADED");
    lua_pushnil(lua);
    lua_setfield(lua, -2, m->name);
    lua_pop(lua, 1);
    luaL_requiref(lua, m->name, m->func, 1);
    lua_pop(lua, 1);
  }
}
