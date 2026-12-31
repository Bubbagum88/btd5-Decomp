// BTD5
// MATCH 0x8a018c _GLOBAL__sub_I_LuaHelper.cpp
// MATCH 0x8a0ecc _Z13InsertInTableP9lua_Stateiii
// MATCH 0x8a0a50 _Z13CallWithTraceP9lua_Stateii
// MATCH 0x8a0708 _Z13SetLuaSystemsP13IBasePointers
// MATCH 0x380480 _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE9get_int64Ev
// MATCH 0x38052c _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE10get_uint64Ev
// MATCH 0x3806c8 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorIKmEEEEPKvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1W_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x380708 _ZN5boost6detail7variant13forced_returnIPKmEET_v
// MATCH 0x380d48 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorIKlEEEEPKvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1W_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x8a06d0 _Z13GetLuaSystemsP9lua_State
// MATCH 0x8a0714 _Z9CheckBoolP9lua_Statei
// MATCH 0x8a074c _Z12GetReferenceP9lua_StatePKcii
// MATCH 0x8a07dc _Z9CheckVec2P9lua_Statei
// MATCH 0x8a08b0 _Z9CheckVec4P9lua_Statei
// MATCH 0x8a09fc _Z12OptionalBoolP9lua_Stateib
// MATCH 0x8a0ae8 _Z8PushJsonP9lua_StateRKN11json_spirit10Value_implINS1_10Config_mapINSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEEEEE
// MATCH 0x8a0da4 _Z8PushVec2P9lua_StateRK4Vec2
// MATCH 0x8a0e08 _Z11AddSearcherP9lua_StatePFiS0_Ei
// MATCH 0x8a0fb8 _Z8ToObjectP9lua_Statei
// Helpers of the game's Lua functions.
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "lua_helper.h"

static IBasePointers *luaSystems;

IBasePointers *GetLuaSystems(lua_State *lua) {
  if (!luaSystems) luaL_error(lua, "scene is not set");
  return luaSystems;
}

void SetLuaSystems(IBasePointers *systems) { luaSystems = systems; }

bool CheckBool(lua_State *lua, int at) {
  luaL_checktype(lua, at, LUA_TBOOLEAN);
  return lua_toboolean(lua, at) != 0;
}

int GetReference(lua_State *lua, const char *name, int table, int type) {
  table = lua_absindex(lua, table);
  lua_pushstring(lua, name);
  if (lua_gettable(lua, table) == type) return luaL_ref(lua, LUA_REGISTRYINDEX);
  lua_pop(lua, 1);
  return LUA_NOREF;
}

static inline float GetNumberAt(lua_State *lua, int table, int at) {
  lua_pushinteger(lua, at);
  lua_gettable(lua, table);
  float v = luaL_checknumber(lua, -1);
  lua_pop(lua, 1);
  return v;
}

Vec2 CheckVec2(lua_State *lua, int at) {
  luaL_checktype(lua, at, LUA_TTABLE);
  if (lua_rawlen(lua, at) != 2) luaL_argerror(lua, at, "vec2 must be a table with 2 elements");
  int table = lua_absindex(lua, at);
  float x = GetNumberAt(lua, table, 1);
  float y = GetNumberAt(lua, table, 2);
  return Vec2(x, y);
}

SFloatColour CheckVec4(lua_State *lua, int at) {
  luaL_checktype(lua, at, LUA_TTABLE);
  if (lua_rawlen(lua, at) != 4) luaL_argerror(lua, at, "vec4 must be a table with 4 elements");
  int table = lua_absindex(lua, at);
  SFloatColour c;
  c.r = GetNumberAt(lua, table, 1);
  c.g = GetNumberAt(lua, table, 2);
  c.b = GetNumberAt(lua, table, 3);
  c.a = GetNumberAt(lua, table, 4);
  return c;
}

bool OptionalBool(lua_State *lua, int at, bool value) {
  if (lua_isnoneornil(lua, at)) return value;
  luaL_checktype(lua, at, LUA_TBOOLEAN);
  return lua_toboolean(lua, at) != 0;
}

int CallWithTrace(lua_State *lua, int arguments, int results) {
  lua_getglobal(lua, "debug");
  lua_getfield(lua, -1, "traceback");
  lua_remove(lua, -2);
  lua_insert(lua, -2 - arguments);
  return lua_pcall(lua, arguments, results, -2 - arguments);
}

void PushJson(lua_State *lua, const json_spirit::mValue &value) {
  switch (value.type()) {
    case json_spirit::obj_type: {
      lua_newtable(lua);
      int table = lua_gettop(lua);
      const json_spirit::mObject &object = value.get_obj();
      for (json_spirit::mObject::const_iterator i = object.begin(); i != object.end(); ++i) {
        PushJson(lua, i->second);
        lua_setfield(lua, table, i->first.c_str());
      }
      break;
    }
    case json_spirit::array_type: {
      lua_newtable(lua);
      int table = lua_gettop(lua);
      const json_spirit::mArray &array = value.get_array();
      for (size_t i = 0; i < array.size(); ++i) {
        PushJson(lua, array[i]);
        lua_rawseti(lua, table, i + 1);
      }
      break;
    }
    case json_spirit::str_type: lua_pushstring(lua, value.get_str().c_str()); break;
    case json_spirit::bool_type: lua_pushboolean(lua, value.get_bool()); break;
    case json_spirit::int_type: lua_pushinteger(lua, value.get_int()); break;
    case json_spirit::real_type: lua_pushnumber(lua, value.get_real()); break;
    case json_spirit::null_type: lua_pushnil(lua); break;
  }
}

void PushVec2(lua_State *lua, const Vec2 &v) {
  lua_newtable(lua);
  lua_pushnumber(lua, v.x);
  lua_rawseti(lua, -2, 1);
  lua_pushnumber(lua, v.y);
  lua_rawseti(lua, -2, 2);
}

int AddSearcher(lua_State *lua, lua_CFunction searcher, int place) {
  if (lua_getglobal(lua, "package") != LUA_TTABLE) return luaL_error(lua, "package table does not exist.");
  lua_getfield(lua, -1, "searchers");
  if (lua_isnil(lua, -1)) return luaL_error(lua, "package.searchers table does not exist.");
  lua_pushcfunction(lua, searcher);
  InsertInTable(lua, -2, -1, place);
  lua_pop(lua, 3);
  return 0;
}

int InsertInTable(lua_State *lua, int table, int value, int place) {
  table = lua_absindex(lua, table);
  value = lua_absindex(lua, value);
  if (place < 0) place = place + (int)lua_rawlen(lua, table) + 1;
  int length = (int)lua_rawlen(lua, table);
  if (place <= length) {
    for (int i = length + 1; i > place; --i) {
      lua_rawgeti(lua, table, i - 1);
      lua_rawseti(lua, table, i);
    }
  }
  lua_pushvalue(lua, value);
  lua_rawseti(lua, table, place);
  return 0;
}

CBasePositionableObject *ToObject(lua_State *lua, int at) {
  SLuaObject *o = (SLuaObject *)lua_touserdata(lua, at);
  return o ? o->convert(o->object) : 0;
}
