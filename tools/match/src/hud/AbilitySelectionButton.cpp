// CAbilitySelectionButton: the button of an activated ability in a battle.
// MATCH 0x4bf764 _GLOBAL__sub_I_AbilitySelectionButton.cpp
// MATCH 0x4bfca8 _ZN23CAbilitySelectionButtonC2EP11SSpriteInfoRKN5boost10shared_ptrI5CFontEERKNSt6__ndk13setIP7CWeaponNS8_4lessISB_EENS8_9allocatorISB_EEEE
// MATCH 0x4bfeb8 _ZNSt6__ndk13setIP7CWeaponNS_4lessIS2_EENS_9allocatorIS2_EEED2Ev
// MATCH 0x4bfec0 _ZN23CAbilitySelectionButtonD2Ev
// MATCH 0x4bff14 _ZN23CAbilitySelectionButtonD0Ev
// MATCH 0x4bff70 _ZN23CAbilitySelectionButton4DrawEb
// MATCH 0x4bffc4 _ZN23CAbilitySelectionButton3UseEv
// MATCH 0x4bffc8 _ZN23CAbilitySelectionButton13UseFirstReadyEv
// MATCH 0x4c00e8 _ZN23CAbilitySelectionButton6UpdateERKf
// MATCH 0x4c0370 _ZN23CAbilitySelectionButton14UpdateCooldownEv
// MATCH 0x4c04e8 _ZNSt6__ndk13setIP7CWeaponNS_4lessIS2_EENS_9allocatorIS2_EEE6insertINS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_PvEElEEEEvT_SF_
// MATCH 0x4c0608 _ZNSt6__ndk16__treeIP7CWeaponNS_4lessIS2_EENS_9allocatorIS2_EEE12__find_equalIS2_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_SA_EElEERPNS_15__tree_end_nodeISC_EESD_RKT_
// MATCH 0x4c080c _ZNSt6__ndk16__treeIP7CWeaponNS_4lessIS2_EENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <sstream>
#include "ability_selection_button.h"
#include "debug_circle.h"
#include "local_timer.h"
#include "math_helper.h"
#include "network_events.h"
#include "sprite.h"
#include "systems.h"
#include "text_object.h"

// Both are plain constants in the binary, so the colour isn't made by a constructor.
static const float kCooldownRadius = 10;
static const UColour kCooldownColour = {0xc00000ff};

CAbilitySelectionButton::CAbilitySelectionButton(SSpriteInfo *info, const boost::shared_ptr<CFont> &font, const std::set<CWeapon *> &a)
    : icon(0), countText(0), ready(0), abilities(a) {
  icon = new CSprite(0, 0, info, false);
  icon->SetParent(this);
  cooldown = new CDebugCircle(Vec2(0, 0), kCooldownRadius, (const CColour &)kCooldownColour, -360.0f);
  cooldown->SetEdge(0x300000ff);
  cooldown->SetParent(icon);
  cooldown->TurnBy(-90);
  countText = new CTextObject(Vec2(0, 0), font, "");
  countText->MoveTo(Vec2(2.5f, 2.5f));
  countText->visible = false;
  countText->SetParent(this);
  SNoTime t;
  Update(t.seconds);
}

CAbilitySelectionButton::~CAbilitySelectionButton() { DeleteChildren(); }

void CAbilitySelectionButton::Draw(bool withChildren) {
  UpdateMatrix(false);
  if (icon) icon->Draw(true);
  if (countText) countText->Draw(true);
}

void CAbilitySelectionButton::Use() { UseFirstReady(); }

void CAbilitySelectionButton::UseFirstReady() {
  if (abilities.empty()) return;
  for (std::set<CWeapon *>::iterator i = abilities.begin(); i != abilities.end(); ++i) {
    if ((*i)->state != CWeapon::IS_READY) continue;
    (*i)->Fire(0);
    SOpponentUsedAbility event;
    event.towerId = (*i)->GetTower()->towerId;
    event.slot = (*i)->GetTower()->IndexOf((*i)->GetTower()->GetSlot(*i));
    event.isAircraft = (*i)->GetTower()->isAircraft;
    Send(&event, (*i)->systems->connection);
    return;
  }
}

void CAbilitySelectionButton::Update(const float &dt) {
  if (icon) icon->Update(dt);
  unsigned count = 0;
  for (std::set<CWeapon *>::iterator i = abilities.begin(); i != abilities.end(); ++i) {
    if ((*i)->state == CWeapon::IS_READY) count++;
  }
  if (count != ready) {
    std::stringstream s;
    s << count;
    countText->SetText(s.str());
    countText->visible = count > 1;
  }
  ready = count;
  if (count == 0) UpdateCooldown();
  CDebugCircle *circle = cooldown;
  circle->visible = ready == 0;
}

inline float CAbilitySelectionButton::GetCooledPart() const {
  if (abilities.begin() == abilities.end()) return 1;
  float least = 1e37f, whole = 1e37f;
  for (std::set<CWeapon *>::const_iterator i = abilities.begin(); i != abilities.end(); ++i) {
    CWeapon *weapon = *i;
    if (weapon->state != CWeapon::COOLS_DOWN) continue;
    float left = weapon->GetCooldown() - weapon->cooldownLeft;
    if (left < least) {
      whole = (*i)->GetCooldown();
      least = left;
    }
  }
  return least / whole;
}

void CAbilitySelectionButton::UpdateCooldown() {
  float part = GetCooledPart();
  cooldown->SetDegrees(Clamp(part, 0.0f, 1.0f) * -360);
}
