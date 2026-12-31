// CBaseUnlockPopup: see base_unlock_popup.h.
// MATCH 0x601944 _GLOBAL__sub_I_BaseUnlockPopup.cpp
// MATCH 0x601e90 _ZN16CBaseUnlockPopupC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEP19CGameSystemPointers
// MATCH 0x601f34 _ZN16CBaseUnlockPopupD2Ev
// MATCH 0x601f38 _ZThn392_N16CBaseUnlockPopupD1Ev
// MATCH 0x601f40 _ZN16CBaseUnlockPopupD0Ev
// MATCH 0x601f58 _ZThn392_N16CBaseUnlockPopupD0Ev
// MATCH 0x601f74 _ZN16CBaseUnlockPopup4DrawEv
// MATCH 0x601f78 _ZN16CBaseUnlockPopup9AddArrowsEv
// MATCH 0x6022a0 _ZN16CBaseUnlockPopup4InitEP11IScreenData
// MATCH 0x6023c4 _ZN16CBaseUnlockPopup11UpdateInputERKf
// MATCH 0x602434 _ZN16CBaseUnlockPopup6UpdateERKf
// MATCH 0x6025ac _ZN16CBaseUnlockPopup6UninitEv
// MATCH 0x60260c _ZN16CBaseUnlockPopup6OnBackEv
// MATCH 0x602658 _ZN16CBaseUnlockPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6027cc _ZThn392_N16CBaseUnlockPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../hud/button.h"
#include "../hud/sprite_button.h"
#include "../transition/transitions.h"
#include "base_unlock_popup.h"
#include "menu_systems.h"

CBaseUnlockPopup::CBaseUnlockPopup(const std::string &name, CGameSystemPointers *systems)
    : CPopupScreenBase(std::string(name), systems), scroller(0), scrolling(false), target(0) {
  flags |= STOPS_INPUT;
  prev = 0;
  next = 0;
}

CBaseUnlockPopup::~CBaseUnlockPopup() {}

void CBaseUnlockPopup::Draw() { CPopupScreenBase::Draw(); }

void CBaseUnlockPopup::AddArrows() {
  prev = new CSpriteButton(input, "Prev", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_blue_arrow"), true);
  prev->MoveTo(Vec2(-200, 0));
  prev->SetParent(bottom);
  prev->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  next = new CSpriteButton(input, "Next", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_blue_arrow"), true);
  next->MoveTo(Vec2(200, 0));
  next->SetParent(bottom);
  next->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  next->SetScaleX(-1);
  prev->SetTouchScale(Vec2(1.5f, 1.5f));
  next->SetTouchScale(Vec2(1.5f, 1.5f));
}

void CBaseUnlockPopup::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  unknown1fd = true;
  unknown1fe = false;
  AddCloseButton(0, "");
  top = new CBasePositionableObject;
  top->MoveTo(0, -80);
  top->SetParent(content);
  bottom = new CBasePositionableObject;
  bottom->MoveTo(0, 100);
  bottom->SetParent(top);
  scroll = transitions->Create(0, true);
  AddOnTop(bottom, top, true, true);
}

void CBaseUnlockPopup::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (scroller) scroller->UpdateInput(dt);
  if (prev) prev->UpdateTouches(dt);
  if (next) next->UpdateTouches(dt);
}

void CBaseUnlockPopup::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (scroller) {
    if (prev) {
      prev->SetAlpha((unsigned char)(scroller->middle == 0 ? 125 : 255), 4);
      prev->SetDisabled(scroller->middle == 0);
      prev->Update(dt);
    }
    if (next) {
      int last = scroller->GetCount() - 1;
      next->SetAlpha((unsigned char)(scroller->middle == last ? 125 : 255), 4);
      next->SetDisabled(scroller->middle == scroller->GetCount() - 1);
      next->Update(dt);
    }
    if (scrolling) {
      scroller->ScrollTo(-transitions->GetValue(scroll));
      scroller->snaps = false;
      scroller->Update(dt);
      scroller->snaps = true;
      if (scroller->middle == target) scrolling = false;
    }
  }
}

void CBaseUnlockPopup::Uninit() {
  transitions->DeleteTransition(scroll);
  if (scroller) {
    while (scroller->GetCount() > 0) scroller->Delete(0);
    scroller->items.clear();
  }
  CPopupScreenBase::Uninit();
}

void CBaseUnlockPopup::OnBack() {
  if (popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CBaseUnlockPopup::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) {
    ClosePopup();
    return;
  }
  if (button->name == "Prev") {
    if (scroller->middle != 0 && !scrolling) {
      scrolling = true;
      target = scroller->middle - 1;
      float offset = scroller->offset;
      CBaseScrollerItem *item = scroller->GetItem(target);
      transitions->Set(scroll, -offset, item->GetOffset() - offset, 0.3f, (TRANSITION_TYPE)11, 0, true);
    }
  } else if (button->name == "Next") {
    if (scroller->middle != scroller->GetCount() - 1 && !scrolling) {
      scrolling = true;
      target = scroller->middle + 1;
      float offset = scroller->offset;
      CBaseScrollerItem *item = scroller->GetItem(target);
      transitions->Set(scroll, -offset, item->GetOffset() - offset, 0.3f, (TRANSITION_TYPE)11, 0, true);
    }
  }
}
