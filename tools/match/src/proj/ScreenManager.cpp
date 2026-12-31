// BTD5
// MATCH 0x82d1a4 __cxx_global_array_dtor
// MATCH 0x82d2c8 __cxx_global_array_dtor.23
// MATCH 0x82d3ec __cxx_global_array_dtor.45
// MATCH 0x82dbc4 _ZN14CScreenManagerC2EP14CScreenSystems
// MATCH 0x82dd94 _ZN14CScreenManager9OnAdEndedEv
// MATCH 0x363bcc _ZN11CBaseScreen10LoadAssetsEv
// MATCH 0x363bd0 _ZN11CBaseScreen8screen12Ev
// MATCH 0x363bd4 _ZN11CBaseScreen8screen13Ev
// MATCH 0x363bd8 _ZN11CBaseScreen8screen14Ev
// MATCH 0x363bdc _ZN11CBaseScreen8DrawLastEv
// MATCH 0x36e19c _ZN11CBaseScreen11UpdateInputERKf
// MATCH 0x59b320 _ZN11CBaseScreen4DrawEv
// MATCH 0x82dca8 _ZN14CScreenManagerD2Ev
// MATCH 0x82dcc4 _ZThn344_N14CScreenManagerD1Ev
// MATCH 0x82dcdc _ZN14CScreenManagerD0Ev
// MATCH 0x82dd00 _ZThn344_N14CScreenManagerD0Ev
// MATCH 0x82dd88 _ZN14CScreenManager9OnAdShownEv
// MATCH 0x82dd9c _ZThn344_N14CScreenManager9OnAdShownEv
// MATCH 0x82dd20 _ZN14CScreenManager3RunERKf
// MATCH 0x82d678 _GLOBAL__sub_I_ScreenManager.cpp
// The root of all screens, which updates and draws them each frame.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "base_screen.h"
#include "transitions.h"

CScreenManager::CScreenManager(CScreenSystems *systems) : CBaseScreen("ScreenManager"), IAdListener(0), hidden(false) {
  CScreenSystems::operator=(*systems);
  screens = this;
  state = ACTIVE;
}

void CScreenManager::Run(const float &dt) {
  if (transitions) transitions->Update(dt);
  UpdateInputTree(dt);
  UpdateTree(dt);
  if (!hidden) DrawTree();
  RemoveClosed();
}

void CScreenManager::OnAdShown() { hidden = true; }

void CScreenManager::OnAdEnded() { hidden = false; }
