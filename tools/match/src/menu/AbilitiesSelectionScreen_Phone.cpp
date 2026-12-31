// CAbilitiesSelectionScreen_Phone: the panel with the special agents and the activated abilities of a battle on phones.
// MATCH 0x70d78c _GLOBAL__sub_I_AbilitiesSelectionScreen_Phone.cpp
// MATCH 0x70de94 _ZN31CAbilitiesSelectionScreen_PhoneC2EP19CGameSystemPointers
// MATCH 0x70dfcc _ZN31CAbilitiesSelectionScreen_Phone4InitEP11IScreenData
// MATCH 0x70f598 _ZN31CAbilitiesSelectionScreen_Phone12UpdateAgentsEP16CDynamicScroller
// MATCH 0x70fb10 _ZN31CAbilitiesSelectionScreen_Phone15UpdateAbilitiesEP16CDynamicScroller
// MATCH 0x710008 _ZN31CAbilitiesSelectionScreen_Phone6UninitEv
// MATCH 0x7101a4 _ZN31CAbilitiesSelectionScreen_Phone8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x7102f4 _ZN31CAbilitiesSelectionScreen_Phone8SlideOutEv
// MATCH 0x710348 _ZN31CAbilitiesSelectionScreen_Phone8ShowInfoEv
// MATCH 0x71042c _ZThn392_N31CAbilitiesSelectionScreen_Phone8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x710434 _ZN31CAbilitiesSelectionScreen_Phone4DrawEv
// MATCH 0x710778 _ZN31CAbilitiesSelectionScreen_Phone11UpdateInputERKf
// MATCH 0x710b7c _ZN31CAbilitiesSelectionScreen_Phone6UpdateERKf
// MATCH 0x711160 _ZN31CAbilitiesSelectionScreen_Phone17UpdateAgentStatesEP16CDynamicScroller
// MATCH 0x711238 _ZN31CAbilitiesSelectionScreen_Phone5OnTapEP16CDynamicScrolleri
// MATCH 0x7114b0 _ZN19STowerPlacementDataD2Ev
// MATCH 0x7114d0 _ZThn504_N31CAbilitiesSelectionScreen_Phone5OnTapEP16CDynamicScrolleri
// MATCH 0x7114d8 _ZN31CAbilitiesSelectionScreen_Phone9OnDragOutEP16CDynamicScrolleri
// MATCH 0x711898 _ZThn504_N31CAbilitiesSelectionScreen_Phone9OnDragOutEP16CDynamicScrolleri
// MATCH 0x7118a0 _ZN31CAbilitiesSelectionScreen_Phone4ShowEv
// MATCH 0x7118bc _ZN31CAbilitiesSelectionScreen_Phone7OnPauseEv
// MATCH 0x7118d8 _ZN31CAbilitiesSelectionScreen_Phone16LoadAbilityIconsERNSt6__ndk13mapIjNS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS0_4lessIjEENS5_INS0_4pairIKjS7_EEEEEE
// MATCH 0x711dbc _ZN31CAbilitiesSelectionScreen_Phone14LoadAgentIconsERNSt6__ndk13mapIm10SAgentIconNS0_4lessImEENS0_9allocatorINS0_4pairIKmS2_EEEEEE
// MATCH 0x7123a0 _ZN31CAbilitiesSelectionScreen_Phone2OnEP16CRoundEndedEventPb
// MATCH 0x7123a4 _ZThn512_N31CAbilitiesSelectionScreen_Phone2OnEP16CRoundEndedEventPb
// MATCH 0x7123a8 _ZN31CAbilitiesSelectionScreen_Phone2OnEP14CLostGameEventPb
// MATCH 0x7123fc _ZThn528_N31CAbilitiesSelectionScreen_Phone2OnEP14CLostGameEventPb
// MATCH 0x71245c _ZN31CAbilitiesSelectionScreen_Phone2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x7124b8 _ZThn544_N31CAbilitiesSelectionScreen_Phone2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x712514 _ZNK31CAbilitiesSelectionScreen_Phone9IsAllowedERKm
// MATCH 0x7125c4 _ZN31CAbilitiesSelectionScreen_Phone6OnBackEv
// MATCH 0x7125fc _ZN31CAbilitiesSelectionScreen_PhoneD2Ev
// MATCH 0x712718 _ZN31CAbilitiesSelectionScreen_PhoneD0Ev
// MATCH 0x712730 _ZThn392_N31CAbilitiesSelectionScreen_PhoneD1Ev
// MATCH 0x712738 _ZThn392_N31CAbilitiesSelectionScreen_PhoneD0Ev
// MATCH 0x712754 _ZThn512_N31CAbilitiesSelectionScreen_PhoneD1Ev
// MATCH 0x71275c _ZThn512_N31CAbilitiesSelectionScreen_PhoneD0Ev
// MATCH 0x712778 _ZThn528_N31CAbilitiesSelectionScreen_PhoneD1Ev
// MATCH 0x712780 _ZThn528_N31CAbilitiesSelectionScreen_PhoneD0Ev
// MATCH 0x71279c _ZThn544_N31CAbilitiesSelectionScreen_PhoneD1Ev
// MATCH 0x7127a4 _ZThn544_N31CAbilitiesSelectionScreen_PhoneD0Ev
// MATCH 0x7127c0 _ZN19STowerPlacementDataD0Ev
// MATCH 0x7127f0 _ZNSt6__ndk16__treeINS_12__value_typeIjNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x71283c _ZNSt6__ndk16__treeINS_12__value_typeIm10SAgentIconEENS_19__map_value_compareImS3_NS_4lessImEELb1EEENS_9allocatorIS3_EEE7destroyEPNS_11__tree_nodeIS3_PvEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/effect_names.h"
#include "../bloon/json_wrapper.h"
#include "abilities_selection_screen_phone.h"
#include "../hud/ability_selection_button.h"
#include "../hud/info_box_pop_up.h"
#include "../hud/input.h"
#include "../hud/math_helper.h"
#include "../hud/network_events.h"
#include "../hud/screen.h"
#include "../hud/sprite.h"
#include "../hud/sprite_button.h"
#include "../hud/text_object.h"
#include "../hud/tower_placement_screen.h"
#include "../hud/tower_selection_buttons.h"

static Vec2 Rounded(Vec2 v) { return Vec2(RoundToInteger(v.x), RoundToInteger(v.y)); }

CAbilitiesSelectionScreen_Phone::CAbilitiesSelectionScreen_Phone(CGameSystemPointers *s)
    : CBloonsBaseScreen("AbilitiesSelectionScreen", s), game(0), panel(0), closeButton(0), infoButton(0), nameBox(0),
      agentsTitle(0), abilitiesTitle(0), agents(0), abilities(0), slide(-1) {
  flags |= STOPS_INPUT;
  for (int i = 0; i < 2; i++) left[i] = right[i] = 0;
}

void CAbilitiesSelectionScreen_Phone::Init(IScreenData *d) {
  CBaseScreen::Init(d);
  SAbilitiesSelectionData *data = static_cast<SAbilitiesSelectionData *>(d);
  StartUsingAsset(CAssetBag::TEXTURE, "in_game_hud");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_black_stroke");
  CObserver<CTowerPurchaseAgentEvent>::Observe(systems->events);
  CObserver<CRoundEndedEvent>::Observe(systems->events);
  CObserver<CLostGameEvent>::Observe(systems->events);
  game = data->screen;
  float middle = CScreen::Instance()->width / 2;
  panel = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "lower_hud_bg"), false);
  panel->MoveTo(Vec2(middle, CScreen::Instance()->height * 2));

  closeButton = new CSpriteButton(input, "Close", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "close_button"), true);
  closeButton->scalesPressed = true;
  closeButton->MoveTo(Vec2(closeButton->halfSize.x - panel->halfSize.x, -5 - panel->halfSize.y));
  closeButton->SetParent(panel);
  closeButton->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, this));
  if (panel->GetScaledWidth() > CScreen::Instance()->width) {
    closeButton->MoveTo(Vec2(-(CScreen::Instance()->width / 2) + closeButton->halfSize.x, -5 - panel->halfSize.y));
  }
  infoButton = new CSpriteButton(input, "Info", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "info_button"), true);
  infoButton->scalesPressed = true;
  infoButton->MoveTo(Vec2(closeButton->halfSize.x + infoButton->halfSize.x + 5, 0));
  infoButton->SetParent(closeButton);
  infoButton->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, this));

  float offset = 0;
  if (systems->mode->unknown80 == 3) offset = -(int)(panel->GetScaledHeight() * 0.45f);
  nameBox = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_name_box"), false);
  nameBox->MoveTo(Vec2(-panel->halfSize.x + (int)(nameBox->GetScaledWidth() * 0.7f), 0));
  nameBox->SetParent(panel);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_24_black_stroke");
  if (systems->mode->unknown80 != 3) {
    agentsTitle = new CTextObject(Vec2(0, nameBox->halfSize.y * -0.5f), font, loc->GetText(226, 0));
    agentsTitle->SetParent(nameBox);
    agentsTitle->SetColour(CColour(255, 234, 0, 255), 0);
  }
  abilitiesTitle = new CTextObject(Vec2(0, nameBox->halfSize.y * 0.5f), font, loc->GetText(227, 0));
  abilitiesTitle->SetParent(nameBox);
  abilitiesTitle->SetColour(CColour(255, 234, 0, 255), 0);

  SSpriteInfo *info = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  int part = panel->GetScaledHeight() * 0.25f;
  float spacing = roundf(info->width * 1.3f);
  Vec2 direction(spacing, 0);
  agents = new CDynamicScroller(this, Rounded(Vec2((int)(info->width * 1.2f), -(float)part)), Vec2(spacing * 7, info->height * 1.1f));
  agents->SetParent(panel);
  agents->SetDirection(direction);
  agents->snaps = true;
  agents->SetLimit(CDynamicScroller::LIMIT_ITEMS, Vec2(-3, 0));
  agents->AddDelegate(this);
  agents->canDragOut = true;
  agents->dragOutAngle = 20;
  agents->wheelPicksItem = true;
  abilities = new CDynamicScroller(this, Vec2((int)(info->width * 1.2f), offset + part), Vec2(spacing * 7, info->height * 1.1f));
  abilities->SetParent(panel);
  abilities->SetDirection(direction);
  abilities->snaps = true;
  abilities->SetLimit(CDynamicScroller::LIMIT_ITEMS, Vec2(-3, 0.5f));
  abilities->wheelPicksItem = true;
  abilities->AddDelegate(this);

  SSpriteInfo *background = textures->GetSpriteInfoPtr("in_game_hud", "special_bg_box");
  agentsBackground = new CSprite(agents->GetPosition(), background, false);
  agentsBackground->SetParent(panel);
  abilitiesBackground = new CSprite(abilities->GetPosition(), background, false);
  abilitiesBackground->SetParent(panel);
  box = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  greyBox = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  UpdateAgents(agents);
  UpdateAbilities(abilities);
  agents->ScrollTo(systems->mode->agentsOffset);
  abilities->ScrollTo(systems->mode->abilitiesOffset);

  if (systems->mode->unknown80 != 3) {
    left[0] = new CSpriteButton(input, "AgentPgLeft", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "scroll_arrow_left_small"), true);
    left[0]->scalesPressed = true;
    left[0]->MoveTo(Vec2(-agents->halfSize.x - left[0]->halfSize.x, 0));
    left[0]->SetParent(agents);
    left[0]->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, this));
    right[0] = new CSpriteButton(input, "AgentPgRight", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "scroll_arrow_right_small"), true);
    right[0]->scalesPressed = true;
    right[0]->MoveTo(Vec2(agents->halfSize.x + right[0]->halfSize.x, 0));
    right[0]->SetParent(agents);
    right[0]->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, this));
  }
  left[1] = new CSpriteButton(input, "AbilityPgLeft", Vec2(0, offset), textures->GetSpriteInfoPtr("in_game_hud", "scroll_arrow_left_small"), true);
  left[1]->scalesPressed = true;
  left[1]->MoveTo(Vec2(-abilities->halfSize.x - left[1]->halfSize.x, 0));
  left[1]->SetParent(abilities);
  left[1]->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, this));
  right[1] = new CSpriteButton(input, "AbilityPgRight", Vec2(0, offset), textures->GetSpriteInfoPtr("in_game_hud", "scroll_arrow_right_small"), true);
  right[1]->scalesPressed = true;
  right[1]->MoveTo(Vec2(abilities->halfSize.x + right[1]->halfSize.x, 0));
  right[1]->SetParent(abilities);
  right[1]->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, this));

  slide = transitions->Create(0, 1, 1, 0.2f, TRANSITION_LINEAR, 0, true);
  transitions->Pause(slide);
  Update(SNoTime().seconds);
}

void CAbilitiesSelectionScreen_Phone::UpdateAgents(CDynamicScroller *list) {
  if (!list) return;
  std::map<unsigned long, SAgentIcon> agentIcons;
  LoadAgentIcons(agentIcons);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_22_black_stroke");
  for (std::map<unsigned long, SAgentIcon>::iterator i = agentIcons.begin(); i != agentIcons.end(); ++i) {
    if (systems->profile->CountFreeTowers(i->first) + systems->mode->CountFreeTowers(i->first) == 0) continue;
    SSpriteInfo *icon = textures->GetSpriteInfoPtr("in_game_hud", i->second.icon);
    std::string name = systems->towerFactory->Name(0, i->first);
    CTowerSelectionButtons *button = new CTowerSelectionButtons(i->first, icon, box, name, i->second.icon, font, 0, systems);
    button->systems = systems;
    button->unknown16c = i->second.autoPlace;
    button->showsBox = false;
    list->Add(button);
  }
  // The last one opens the shop for them.
  std::string name = "add_agent_icon";
  SSpriteInfo *icon = textures->GetSpriteInfoPtr("in_game_hud", name);
  CTowerSelectionButtons *button = new CTowerSelectionButtons(0, icon, box, name, name, boost::shared_ptr<CFont>(), 0, systems);
  button->showsBox = false;
  button->unknown16c = true;
  list->Add(button);
}

void CAbilitiesSelectionScreen_Phone::UpdateAbilities(CDynamicScroller *list) {
  if (!list) return;
  CManualWeaponManager *manager = systems->manualWeapons;
  if (!manager) return;
  if (manager->weapons.size() == 0) return;
  std::map<unsigned, std::string> abilityIcons;
  LoadAbilityIcons(abilityIcons);
  textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");  // not used
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_22_black_stroke");
  for (std::map<unsigned, std::set<CWeapon *> >::iterator i = manager->weapons.begin(); i != manager->weapons.end(); ++i) {
    if (i->second.empty()) continue;
    CWeapon *weapon = *i->second.begin();
    if (!weapon->IsActive()) continue;
    std::string icon = abilityIcons[weapon->GetType()];
    if (icon.empty()) continue;
    CAbilitySelectionButton *button = new CAbilitySelectionButton(textures->GetSpriteInfoPtr("in_game_hud", icon), font, i->second);
    list->Add(button);
  }
}

void CAbilitiesSelectionScreen_Phone::Uninit() {
  CBaseScreen::Uninit();
#define DELETE(p) \
  if (p) { \
    delete p; \
    p = 0; \
  }
  DELETE(left[0])
  DELETE(right[0])
  DELETE(left[1])
  DELETE(right[1])
  DELETE(agentsBackground)
  DELETE(abilitiesBackground)
  DELETE(abilities)
  DELETE(agents)
  DELETE(abilitiesTitle)
  DELETE(agentsTitle)
  DELETE(nameBox)
  if (infoButton) infoButton->DeleteChildren();
  DELETE(infoButton)
  DELETE(closeButton)
  DELETE(panel)
  DELETE(agents)
  transitions->DeleteTransition(slide);
}

void CAbilitiesSelectionScreen_Phone::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) {
    SlideOut();
  } else if (button == infoButton) {
    ShowInfo();
  } else if (button == left[0]) {
    if (agents) agents->ScrollTo(-3.f - (agents->middle / 6 * 6 - 6));
  } else if (button == right[0]) {
    if (agents) agents->ScrollTo(-3.f - (agents->middle / 6 * 6 + 6));
  } else if (button == left[1]) {
    if (abilities) abilities->ScrollTo(-3.f - (abilities->middle / 6 * 6 - 6));
  } else if (button == right[1]) {
    if (abilities) abilities->ScrollTo(-3.f - (abilities->middle / 6 * 6 + 6));
  }
}

void CAbilitiesSelectionScreen_Phone::SlideOut() {
  transitions->Set(slide, 1, 0, 1, 0.2f, TRANSITION_LINEAR, 0, true);
  transitions->Restart(slide);
  transitions->Resume(slide);
}

void CAbilitiesSelectionScreen_Phone::ShowInfo() {
  SInfoBoxPopUpData data;
  data.title = 92;
  data.text = 93;
  data.unknown90 = 0;
  Add(CreateScreen("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
  input->Reset();
}

void CAbilitiesSelectionScreen_Phone::Draw() {
  if (panel) panel->Draw(false);
  if (closeButton) closeButton->Draw(false);
  if (infoButton) infoButton->Draw(true);
  if (nameBox) {
    if (systems->mode->unknown80 == 3)
      nameBox->UpdateMatrix(false);
    else
      nameBox->Draw(false);
  }
  if (agentsBackground) agentsBackground->Draw(true);
  if (abilitiesBackground) abilitiesBackground->Draw(true);
  if (agents && panel && systems->mode->unknown80 != 3) {
    Vec3 at = agents->GetTotalPosition();
    SetScissor(at.x - agentsBackground->halfSize.x, at.y - agentsBackground->halfSize.y, agentsBackground->GetScaledWidth(),
               panel->GetScaledHeight());
    agents->Draw(false);
    ClearScissor();
  }
  if (abilities && panel) {
    Vec3 at = abilities->GetTotalPosition();
    SetScissor(at.x - abilitiesBackground->halfSize.x, at.y - abilitiesBackground->halfSize.y,
               abilitiesBackground->GetScaledWidth(), panel->GetScaledHeight());
    abilities->Draw(false);
    ClearScissor();
  }
  if (left[0]) left[0]->Draw(false);
  if (right[0]) right[0]->Draw(false);
  if (left[1]) left[1]->Draw(false);
  if (right[1]) right[1]->Draw(false);
  if (agentsTitle && systems->mode->unknown80 != 3) agentsTitle->Draw(false);
  if (abilitiesTitle) abilitiesTitle->Draw(false);
  if (agents && panel && (int)agents->GetItems().size() > 0 && systems->mode->unknown80 != 3) {
    Vec3 at = agents->GetTotalPosition();
    SetScissor(at.x - agentsBackground->halfSize.x, at.y - agentsBackground->halfSize.y, agentsBackground->GetScaledWidth(),
               panel->GetScaledHeight());
    for (unsigned i = 0; i < (unsigned)agents->GetItems().size(); i++) static_cast<CTowerSelectionButtons *>(agents->GetItem(i))->DrawTexts();
    ClearScissor();
  }
}

void CAbilitiesSelectionScreen_Phone::UpdateInput(const float &dt) {
  if (!transitions->IsPaused(slide)) return;
  if (closeButton) closeButton->UpdateTouches(dt);
  if (infoButton) infoButton->UpdateTouches(dt);
  if (agents && systems->mode->unknown80 != 3) agents->UpdateInput(dt);
  if (abilities) abilities->UpdateInput(dt);
  if (left[0]) left[0]->UpdateTouches(dt);
  if (right[0]) right[0]->UpdateTouches(dt);
  if (left[1]) left[1]->UpdateTouches(dt);
  if (right[1]) right[1]->UpdateTouches(dt);
  if (input->IsTouch(0, HAS_ENDED)) {
    Vec2 at = input->GetTouchPosition(0, AT_START);
    bool sent = false;
    std::vector<CWeaponTask *> tasks;
    systems->tasks->GetInRange(CWeaponTaskManager::COLLECTABLE, at, tasks, 50);
    for (unsigned i = 0; i < tasks.size(); i++) {
      CCollectableTask *task = reinterpret_cast<CCollectableTask *>(tasks[i]);
      if (task->CanCollect() && task->IsOwn()) {
        task->Collect();
        if (!sent) {
          CBaseTower *tower = task->tower;
          SOpponentCollectedCollectable data;
          data.towerId = tower->towerId;
          data.offset = at - tower->GetPosition();
          data.isAircraft = tower->isAircraft;
          Send(&data, connection);
        }
        sent = true;
      }
    }
    if (!tasks.empty()) input->Reset();
  }
  if (!IsClosed() && input->IsTouch(0, HAS_ENDED)) {
    Vec2 start = input->GetTouchPosition(0, AT_START);
    Vec2 end = input->GetTouchPosition(0, AT_END);
    if (panel && infoButton && !panel->HitTest(start, 1) && !panel->HitTest(end, 1) &&
        !static_cast<CSprite *>(infoButton)->HitTest(start, 1) && !static_cast<CSprite *>(infoButton)->HitTest(end, 1)) {
      if (input->IsTouch(0, HAS_ENDED)) {
        systems->towers->UpdateInput(dt, this);
        systems->aircraft->UpdateInput(dt);
      }
      SlideOut();
    }
  }
}

void CAbilitiesSelectionScreen_Phone::Update(const float &dt) {
  if (closeButton) closeButton->Update(dt);
  if (infoButton) infoButton->Update(dt);
  if (agents && systems->mode->unknown80 != 3) agents->Update(dt);
  if (abilities) abilities->Update(dt);
  CDynamicScroller *agentList = agents, *abilityList = abilities;
  if (agentList) {
    int middle = agentList->middle;
    int count = agentList->GetItems().size();
    if (left[0]) {
      left[0]->SetAlpha(1.f, ALL_CORNERS);
      left[0]->Update(dt);
      if (middle < 4) left[0]->SetAlpha(0.5f, ALL_CORNERS);
    }
    if (right[0]) {
      right[0]->SetAlpha(1.f, ALL_CORNERS);
      right[0]->Update(dt);
      if (middle >= count - 4) right[0]->SetAlpha(0.5f, ALL_CORNERS);
    }
  }
  if (abilityList) {
    int middle = abilityList->middle;
    int count = abilityList->GetItems().size();
    if (left[1]) {
      left[1]->SetAlpha(1.f, ALL_CORNERS);
      left[1]->Update(dt);
      if (middle < 4) left[1]->SetAlpha(0.5f, ALL_CORNERS);
    }
    if (right[1]) {
      right[1]->SetAlpha(1.f, ALL_CORNERS);
      right[1]->Update(dt);
      if (middle >= count - 4) right[1]->SetAlpha(0.5f, ALL_CORNERS);
    }
  }
  systems->mode->SetAgentsOffset(agents->offset);
  systems->mode->SetAbilitiesOffset(abilities->offset);
  agents->ScrollTo(systems->mode->agentsOffset);
  abilities->ScrollTo(systems->mode->abilitiesOffset);
  UpdateAgentStates(agents);
  if (transitions->IsPaused(slide)) {
    CBaseScreen *popup = screens->FindFromSelf("SpecialAgentPopup");
    if (popup) {
      switch (popup->state) {
      case OPENING:
        if (transitions->GetValue(slide) > 0.5f) SlideOut();
        break;
      case CLOSED:
        if (transitions->GetValue(slide) < 0.5f) {
          transitions->Set(slide, 0, 1, 1, 0.2f, TRANSITION_LINEAR, 0, true);
          transitions->Restart(slide);
          transitions->Resume(slide);
        }
        break;
      }
    }
    return;
  }
  if (systems->mode->unknown80 == 3) {
    panel->SetY(Lerp(CScreen::Instance()->height * 2, CScreen::Instance()->height + panel->GetScaledHeight() * -0.048f,
                     transitions->GetValue(slide)));
  } else {
    panel->SetY(Lerp(CScreen::Instance()->height * 2, CScreen::Instance()->height - panel->halfSize.y, transitions->GetValue(slide)));
  }
  if (transitions->IsOver(slide)) {
    transitions->Pause(slide);
    if (!screens->FindFromSelf("SpecialAgentPopup") && panel->GetY() > CScreen::Instance()->height) Close(this);
  }
}

void CAbilitiesSelectionScreen_Phone::UpdateAgentStates(CDynamicScroller *list) {
  if (!list) return;
  int count = list->GetItems().size();
  for (int i = 0; i < count; i++) {
    CTowerSelectionButtons *tower = static_cast<CTowerSelectionButtons *>(list->GetItem(i));
    if (!tower) continue;
    bool allowed = IsAllowed(tower->type);
    tower->state = allowed ? CTowerSelectionButtons::AVAILABLE : CTowerSelectionButtons::NOT_ALLOWED;
    if (allowed) {
      if (tower->box) tower->box->SetSprite(box, true);
      if (tower->cross) tower->cross->visible = false;
    } else {
      if (tower->box) tower->box->SetSprite(greyBox, true);
      if (tower->cross) tower->cross->visible = true;
    }
  }
}

void CAbilitiesSelectionScreen_Phone::OnTap(CDynamicScroller *list, int item) {
  if (item < 0) return;
  if (list == abilities) {
    if (!systems->rounds->running) return;
    CAbilitySelectionButton *button = static_cast<CAbilitySelectionButton *>(list->GetItem(item));
    if (button && button->GetReady()) button->Use();
  } else if (list == agents && systems->mode->unknown80 != 3) {
    CTowerSelectionButtons *agent = static_cast<CTowerSelectionButtons *>(list->GetItem(item));
    if (!agent->unknown16c || agent->state != CTowerSelectionButtons::AVAILABLE) return;
    if (agent->type == 0) {
      SSpecialAgentScreenData data;
      screens->Add(CreateScreen("SpecialAgentPopup", CScreen::Instance()->device, systems), &data, -1, 0);
    } else if (systems->rounds->running || (systems->mode->unknown80 == 3 && systems->bloons->bloons.size() != 0)) {
      STowerPlacementData data(true);
      data.tower = systems->towerFactory->Name(0, agent->GetType());
      data.at = Vec2(-100, -100);
      game->Add(CreateScreen("TowerPlacementScreen", CScreen::Instance()->device, systems), &data, -1, 0);
      Close(this);
    }
  }
}

void CAbilitiesSelectionScreen_Phone::OnDragOut(CDynamicScroller *list, int item) {
  if (list != agents) return;
  CTowerSelectionButtons *agent = static_cast<CTowerSelectionButtons *>(list->GetItem(item));
  if (!agent || agent->state != CTowerSelectionButtons::AVAILABLE || agent->unknown16c) return;
  STowerPlacementData data;
  data.tower = systems->towerFactory->Name(0, agent->GetType());
  data.at = input->GetTouchPosition(0, AT_MOVE);
  CTowerPlacementScreen *placement =
      dynamic_cast<CTowerPlacementScreen *>(CreateScreen("TowerPlacementScreen", CScreen::Instance()->device, systems));
  float left = systems->map->GetBounds().left;
  float right = systems->map->GetBounds().right;
  {
    float bottom = CScreen::Instance()->height - 50.f;
    placement->AddBlocked(FloatRect(left, left + 60, bottom, CScreen::Instance()->height));
  }
  {
    float bottom = CScreen::Instance()->height - 50.f;
    placement->AddBlocked(FloatRect(right - 60, right, bottom, CScreen::Instance()->height));
  }
  placement->AddBlocked(FloatRect(right - 55, right, 0, 80));
  placement->AddBlocked(FloatRect(left, left + 50, 0, 60));
  game->Add(placement, &data, -1, 0);
  SlideOut();
}

void CAbilitiesSelectionScreen_Phone::Show() {
  CBloonsBaseScreen::Show();
  transitions->Resume(slide);
}

void CAbilitiesSelectionScreen_Phone::OnPause() {
  CBloonsBaseScreen::OnPause();
  Close(this);
}

void CAbilitiesSelectionScreen_Phone::LoadAbilityIcons(std::map<unsigned, std::string> &icons) {
  CJSONWrapper json(files);
  json_spirit::mObject all = json.ReadObject("Assets/JSON/ScreenDefinitions/AbilitySelectionScreen/AbilityIcons.json");
  JSON_PropertyReader reader;
  reader.SetObject(all);
  json_spirit::mArray items;
  reader.Read(items, "Items");
  for (size_t i = 0; i < items.size(); i++) {
    reader.SetArray(items);
    json_spirit::mObject item;
    reader.ReadElement(item, i);
    reader.SetObject(item);
    std::string name, icon;
    reader.Read(name, "Type");
    reader.Read(icon, "Icon");
    unsigned type = systems->weaponFactory->Find(0, name);
    icons[type] = icon;
  }
}

void CAbilitiesSelectionScreen_Phone::LoadAgentIcons(std::map<unsigned long, SAgentIcon> &icons) {
  CJSONWrapper json(files);
  json_spirit::mObject all = json.ReadObject("Assets/JSON/ScreenDefinitions/AbilitySelectionScreen/AgentIcons.json");
  JSON_PropertyReader reader;
  reader.SetObject(all);
  json_spirit::mArray items;
  reader.Read(items, "Items");
  for (size_t i = 0; i < items.size(); i++) {
    reader.SetArray(items);
    json_spirit::mObject item;
    reader.ReadElement(item, i);
    reader.SetObject(item);
    std::string name, icon;
    reader.Read(name, "Type");
    reader.Read(icon, "Icon");
    bool autoPlace = false;
    reader.TryRead(autoPlace, "AutoPlace");
    unsigned long type = systems->towerFactory->Find(0, name);
    icons[type] = SAgentIcon(autoPlace, icon);
  }
}

void CAbilitiesSelectionScreen_Phone::On(CRoundEndedEvent *event, bool *stop) {}

void CAbilitiesSelectionScreen_Phone::On(CLostGameEvent *event, bool *stop) { SlideOut(); }

void CAbilitiesSelectionScreen_Phone::On(CTowerPurchaseAgentEvent *event, bool *stop) {
  if (!agents) return;
  while ((int)agents->GetItems().size() > 0) agents->Delete(0);
  UpdateAgents(agents);
}

bool CAbilitiesSelectionScreen_Phone::IsAllowed(const unsigned long &type) const {
  if (type == 0) return true;
  unsigned long only = game->rules->discountTowers2;
  unsigned long locked = (only ? ~only : 0) | game->rules->lockedTowers;
  if (!(locked & type)) {
    int ofType = systems->towers->Count(type);
    int all = systems->towers->Count();
    if (game->rules->CanAddTower(ofType, all) && (!game->rules->freeTowersOnly || game->data->CountFreeTowers(type) != 0)) {
      return true;
    }
  }
  return false;
}

void CAbilitiesSelectionScreen_Phone::OnBack() {
  SButtonEvent event;
  OnButton(closeButton, event);
}

CAbilitiesSelectionScreen_Phone::~CAbilitiesSelectionScreen_Phone() {}
