// CGameHudScreen_Base: what the phone and tablet versions of the battle's cash, lives and rounds share.
// MATCH 0x5afdc0 _GLOBAL__sub_I_GameHudScreen_Base.cpp
// MATCH 0x5b030c _ZN19CGameHudScreen_BaseC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEP19CGameSystemPointers
// MATCH 0x5b0348 _ZN19CGameHudScreen_BaseD2Ev
// MATCH 0x5b03d8 _ZN19CGameHudScreen_BaseD0Ev
// MATCH 0x5b0470 _ZN19CGameHudScreen_Base15GetCashPositionEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "game_hud_screen.h"

CGameHudScreen_Base::CGameHudScreen_Base(const std::string &name, CGameSystemPointers *s) : CBloonsBaseScreen(name, s) {}

CGameHudScreen_Base::~CGameHudScreen_Base() {}

Vec2 CGameHudScreen_Base::GetCashPosition() { return Vec2(0, 0); }
