// CTowerSelectionButtons: a tower in the shop of a battle.
// MATCH 0x523f80 _GLOBAL__sub_I_TowerSelectionButtons.cpp
// MATCH 0x5244c4 _ZN22CTowerSelectionButtonsC2EmP11SSpriteInfoS1_RKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEESA_RKN5boost10shared_ptrI5CFontEEP23CBasePositionableObjectP19CGameSystemPointers
// MATCH 0x524cec _ZN22CTowerSelectionButtonsD2Ev
// MATCH 0x524e5c _ZN22CTowerSelectionButtonsD0Ev
// MATCH 0x524e74 _ZN22CTowerSelectionButtons6UpdateERKf
// MATCH 0x5250f4 _ZN22CTowerSelectionButtons4DrawEb
// MATCH 0x5251d8 _ZN22CTowerSelectionButtons9DrawTextsEv
// MATCH 0x52521c _ZN22CTowerSelectionButtons9SetHiddenEb
// MATCH 0x525274 _ZN22CTowerSelectionButtons11UpdateTouchERKfRK4Vec2
// MATCH 0x525444 _ZNK22CTowerSelectionButtons11IsPreferredEv
// MATCH 0x525464 _ZN22CTowerSelectionButtons14StartPreferredEv
// MATCH 0x5254b8 _ZN22CTowerSelectionButtons13ShowPreferredEv
// MATCH 0x525508 _ZN22CTowerSelectionButtons12EndPreferredEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../tower/string_helper.h"
#include "tower_selection_buttons.h"
#include "animation_system.h"
#include "sprite.h"
#include "systems.h"
#include "text_object.h"

inline Vec2 Rounded(const Vec2 &v) { return Vec2(RoundToInteger(v.x), RoundToInteger(v.y)); }

CTowerSelectionButtons::CTowerSelectionButtons(unsigned long t, SSpriteInfo *iconInfo, SSpriteInfo *boxInfo, const std::string &f,
                                               const std::string &n, const boost::shared_ptr<CFont> &font,
                                               CBasePositionableObject *p, CGameSystemPointers *s)
    : systems(s), showsBox(true), cross(0), lock(0), icon(0), box(0), price(0), preferredIn(0), preferredOut(0), type(0),
      unknown16c(false), freeOwned(0), freeHere(0), unknown180(0), unknown188(0) {
  CTextureManager *textures = systems->textures;
  if (iconInfo) {
    icon = new CSprite(0, 0, iconInfo, false);
    icon->SetParent(this);
    SetSize(icon->GetScaledSize());
  }
  if (boxInfo) {
    box = new CSprite(0, 0, boxInfo, false);
    box->SetParent(this);
  }
  if (p) {
    price = p;
    price->SetParent(this);
  }
  cross = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_unavailable_cross"), false);
  cross->SetParent(this);
  cross->visible = false;
  lock = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_locked"), false);
  lock->SetParent(this);
  lock->visible = false;
  preferredIn = new CCompoundSprite(
      Vec2(8, -8), textures->GetCompoundSprite("Assets/JSON/UILayout/Preferred Monkey/", "preferred_monkey_icon_in.json", true), 0);
  preferredIn->visible = false;
  preferredIn->SetParent(this);
  preferredOut = new CCompoundSprite(
      Vec2(8, -8), textures->GetCompoundSprite("Assets/JSON/UILayout/Preferred Monkey/", "preferred_monkey_icon_out.json", true), 0);
  preferredOut->visible = false;
  preferredOut->SetParent(this);
  if (font) {
    freeOwned = new CTextObject(Vec2(0, 0), font, "");
    freeOwned->SetParent(this);
    freeOwned->MoveTo(Rounded(box->halfSize - Vec2(8, 8)));
    freeHere = new CTextObject(Vec2(0, 0), font, "");
    freeHere->SetParent(this);
    freeHere->MoveTo(Rounded(Vec2(8 - box->halfSize.x, box->halfSize.y - 8)));
    freeHere->SetColour(CColour(0xff, 0xea, 0, 0xff), 0);
  }
  type = t;
  file = f;
  state = 4;
  name = n;
  pop = systems->transitions->Create(0, true);
  systems->transitions->AddStep(pop, 0.4f, 1.2f, 1, 0.3f, TRANSITION_QUAD_OUT);
  systems->transitions->AddStep(pop, 1.2f, 1, 1, 0.2f, TRANSITION_QUAD_IN_OUT);
  systems->transitions->AddStep(pop, 1, 1.1f, 1, 0.1f, TRANSITION_QUAD_IN_OUT);
  systems->transitions->AddStep(pop, 1.1f, 1, 1, 0.1f, TRANSITION_QUAD_IN_OUT);
  systems->transitions->Pause(pop);
  shrinks = true;
}

CTowerSelectionButtons::~CTowerSelectionButtons() {
  if (systems) systems->transitions->DeleteTransition(pop);
  if (cross) {
    delete cross;
    cross = 0;
  }
  if (lock) {
    delete lock;
    lock = 0;
  }
  if (icon) {
    delete icon;
    icon = 0;
  }
  if (box) {
    delete box;
    box = 0;
  }
  if (price) {
    delete price;
    price = 0;
  }
  if (preferredIn) {
    delete preferredIn;
    preferredIn = 0;
  }
  if (preferredOut) {
    delete preferredOut;
    preferredOut = 0;
  }
  if (freeOwned) {
    delete freeOwned;
    freeOwned = 0;
  }
  if (freeHere) {
    delete freeHere;
    freeHere = 0;
  }
}

void CTowerSelectionButtons::Update(const float &dt) {
  if (freeOwned) {
    int count = 0;
    if (systems && systems->profile && systems->mode->unknown80 != 3) count = systems->profile->CountFreeTowers(type);
    if (count) {
      freeOwned->SetText(StringHelper::Format("%u", count));
      freeOwned->visible = true;
    } else {
      freeOwned->visible = false;
    }
  }
  if (freeHere) {
    int count = 0;
    if (systems && systems->mode && systems->mode->unknown80 != 3) count = systems->mode->CountFreeTowers(type);
    if (count) {
      freeHere->SetText(StringHelper::Format("%u", count));
      freeHere->visible = true;
    } else {
      freeHere->visible = false;
    }
  }
  if (systems && systems->transitions->IsRunning(pop)) {
    float scale = systems->transitions->GetValue(pop);
    icon->SetScale(Vec2(scale, scale));
  }
  if (preferredIn) preferredIn->Update(dt);
  if (preferredOut) preferredOut->Update(dt);
}

void CTowerSelectionButtons::Draw(bool withChildren) {
  UpdateMatrix(false);
  if (box && showsBox) box->Draw(withChildren);
  if (icon) icon->Draw(withChildren);
  if (cross) cross->Draw(withChildren);
  if (price) price->Draw(withChildren);
  if (lock) lock->Draw(withChildren);
  if (preferredIn) preferredIn->Draw(true);
  if (preferredOut) preferredOut->Draw(true);
}

void CTowerSelectionButtons::DrawTexts() {
  if (freeOwned) freeOwned->Draw(false);
  if (freeHere) freeHere->Draw(false);
}

void CTowerSelectionButtons::SetHidden(bool hidden) {
  if (!hidden && systems) {
    systems->transitions->Restart(pop);
    systems->transitions->Resume(pop);
  }
  if (icon) icon->visible = !hidden;
}

void CTowerSelectionButtons::UpdateTouch(const float &dt, const Vec2 &at) {
  if (!systems) return;
  Vec2 middle = GetMatrix() * Vec2(0, 0);
  if (IsBetween(at.x, middle.x - halfSize.x, middle.x + halfSize.x) &&
      IsBetween(at.y, middle.y - halfSize.y, middle.y + halfSize.y)) {
    isTouched = true;
    if (shrinks && !isShrunk && !systems->transitions->IsRunning(pop) && icon->visible && state < 2) {
      isShrunk = true;
      icon->SetScale(icon->GetScale() * shrunkScale);
    }
  } else {
    isTouched = false;
    if (shrinks && isShrunk && !systems->transitions->IsRunning(pop) && icon->visible && state < 2) {
      isShrunk = false;
      icon->SetScale(icon->GetScale() / shrunkScale);
    }
  }
}

bool CTowerSelectionButtons::IsPreferred() const { return preferredIn && preferredIn->visible; }

void CTowerSelectionButtons::StartPreferred() {
  if (preferredOut) preferredOut->visible = false;
  if (preferredIn) {
    preferredIn->visible = true;
    preferredIn->SetTime(0);
    preferredIn->timeline->PlayToEnd(false);
  }
}

void CTowerSelectionButtons::ShowPreferred() {
  if (preferredOut) preferredOut->visible = false;
  if (preferredIn) {
    preferredIn->visible = true;
    preferredIn->SetTime(preferredIn->timeline->length - 0.00001f);
  }
}

void CTowerSelectionButtons::EndPreferred() {
  if (preferredIn) preferredIn->visible = false;
  if (preferredOut) {
    preferredOut->visible = true;
    preferredOut->SetTime(0);
    preferredOut->timeline->PlayToEnd(false);
  }
}
