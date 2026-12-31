// CTowerSelectionScreen_Phone: the tower shop of a battle on phones.
// MATCH 0x721944 _GLOBAL__sub_I_TowerSelectionScreen_Phone.cpp
// MATCH 0x72204c _ZN27CTowerSelectionScreen_PhoneC2EP19CGameSystemPointers
// MATCH 0x722158 _ZN27CTowerSelectionScreen_Phone4InitEP11IScreenData
// MATCH 0x7232e8 _ZN27CTowerSelectionScreen_Phone9MakeListsEv
// MATCH 0x7238ec _ZN27CTowerSelectionScreen_Phone11UpdateListsERKf
// MATCH 0x723a80 _ZN27CTowerSelectionScreen_Phone12UpdateStatesEP16CDynamicScroller
// MATCH 0x7240d8 _ZN27CTowerSelectionScreen_Phone6UninitEv
// MATCH 0x724244 _ZN27CTowerSelectionScreen_Phone8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x7244a4 _ZN27CTowerSelectionScreen_Phone8SlideOutEv
// MATCH 0x7244f8 _ZThn440_N27CTowerSelectionScreen_Phone8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x724500 _ZN27CTowerSelectionScreen_Phone4DrawEv
// MATCH 0x7248a8 _ZN27CTowerSelectionScreen_Phone11UpdateInputERKf
// MATCH 0x724cbc _ZN27CTowerSelectionScreen_Phone6UpdateERKf
// MATCH 0x7250e0 _ZN27CTowerSelectionScreen_Phone9OnDragOutEP16CDynamicScrolleri
// MATCH 0x7254e0 _ZThn432_N27CTowerSelectionScreen_Phone9OnDragOutEP16CDynamicScrolleri
// MATCH 0x7254e8 _ZN27CTowerSelectionScreen_Phone7OnTouchEP16CDynamicScrolleri
// MATCH 0x72586c _ZThn432_N27CTowerSelectionScreen_Phone7OnTouchEP16CDynamicScrolleri
// MATCH 0x725874 _ZN27CTowerSelectionScreen_Phone4ShowEv
// MATCH 0x725890 _ZN27CTowerSelectionScreen_Phone7OnPauseEv
// MATCH 0x7258ac _ZNK27CTowerSelectionScreen_Phone8GetStateEPK22CTowerSelectionButtons
// MATCH 0x725ac0 _ZNK27CTowerSelectionScreen_Phone9IsAllowedERKm
// MATCH 0x725b6c _ZN27CTowerSelectionScreen_Phone2OnEP16CRoundEndedEventPb
// MATCH 0x725b70 _ZThn552_N27CTowerSelectionScreen_Phone2OnEP16CRoundEndedEventPb
// MATCH 0x725b74 _ZN27CTowerSelectionScreen_Phone2OnEP14CLostGameEventPb
// MATCH 0x725bc8 _ZThn568_N27CTowerSelectionScreen_Phone2OnEP14CLostGameEventPb
// MATCH 0x725c28 _ZN27CTowerSelectionScreen_Phone6OnBackEv
// MATCH 0x725c60 _ZN27CTowerSelectionScreen_Phone11TryActivateEP7CWeaponP11CGameScreenP19CGameSystemPointersRK4Vec2
// MATCH 0x725c74 _ZN27CTowerSelectionScreen_Phone21GetFirstTowerPositionEv
// MATCH 0x725cc4 _ZN27CTowerSelectionScreen_PhoneD2Ev
// MATCH 0x725dbc _ZN27CTowerSelectionScreen_PhoneD0Ev
// MATCH 0x725dd4 _ZThn440_N27CTowerSelectionScreen_PhoneD1Ev
// MATCH 0x725ddc _ZThn440_N27CTowerSelectionScreen_PhoneD0Ev
// MATCH 0x725df8 _ZThn552_N27CTowerSelectionScreen_PhoneD1Ev
// MATCH 0x725e00 _ZThn552_N27CTowerSelectionScreen_PhoneD0Ev
// MATCH 0x725e1c _ZThn568_N27CTowerSelectionScreen_PhoneD1Ev
// MATCH 0x725e24 _ZThn568_N27CTowerSelectionScreen_PhoneD0Ev
// MATCH 0x363bf4 _ZN24CDynamicScrollerDelegate5OnTapEP16CDynamicScrolleri
// MATCH 0x363bf8 _ZN24CDynamicScrollerDelegate9OnDragOutEP16CDynamicScrolleri
// MATCH 0x6d7a74 _ZN20STowerInfoScreenDataD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/effect_names.h"
#include "tower_selection_screen_phone.h"
#include "game_screen.h"
#include "input.h"
#include "math_helper.h"
#include "network_events.h"
#include "screen.h"
#include "sprite.h"
#include "sprite_button.h"
#include "text_object.h"
#include "tower_placement_screen.h"
#include "tower_selection_buttons.h"

std::string FormatNumber(int number, const std::string &separator);  // 0x83d148, with one between the thousands
bool ActivateAbility(CWeapon *weapon, CGameScreen *screen, CGameSystemPointers *systems, const Vec2 &at);  // 0x5f0d24

static Vec2 Rounded(Vec2 v) { return Vec2(RoundToInteger(v.x), RoundToInteger(v.y)); }
static Vec2 ToVec2(const Vec3 &v) { return Vec2(v.x, v.y); }

CTowerSelectionScreen_Phone::CTowerSelectionScreen_Phone(CGameSystemPointers *s)
    : CTowerSelectionScreen_Base("TowerSelectionScreen", s), unknown248(0), panel(0), closeButton(0), otherCloseButton(0),
      infoButton(0), nameBox(0), nameText(0), priceText(0), leftButton(0), rightButton(0), selected(0), box(0), greyBox(0),
      slide(-1) {
  flags |= STOPS_INPUT;
}

void CTowerSelectionScreen_Phone::Init(IScreenData *d) {
  CBaseScreen::Init(d);
  STowerSelectionData *data = static_cast<STowerSelectionData *>(d);
  CObserver<CRoundEndedEvent>::Observe(systems->events);
  CObserver<CLostGameEvent>::Observe(systems->events);
  priceFont = fonts->GetFont("oetztype_22_black_stroke");
  boost::shared_ptr<CFont> nameFont = fonts->GetFont("oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::TEXTURE, "in_game_hud");
  StartUsingAsset(CAssetBag::FONT, "oetztype_20_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  if (data) {
    game = data->screen;
    unknown248 = data->unknown10;
  }
  float middle = CScreen::Instance()->width / 2;
  panel = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "lower_hud_bg"), false);
  panel->MoveTo(Vec2(middle, CScreen::Instance()->height * 2));

  closeButton = new CSpriteButton(input, "Close", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "close_button"), true);
  closeButton->MoveTo(Vec2(closeButton->halfSize.x - panel->halfSize.x, -5 - panel->halfSize.y));
  closeButton->SetParent(panel);
  closeButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  if (panel->GetScaledWidth() > CScreen::Instance()->width) {
    closeButton->MoveTo(Vec2(-(CScreen::Instance()->width / 2) + closeButton->halfSize.x, -5 - panel->halfSize.y));
  }
  otherCloseButton =
      new CSpriteButton(input, "Close", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "close_button"), true);
  otherCloseButton->MoveTo(Vec2(-panel->halfSize.x + otherCloseButton->GetScaledWidth() / 10,
                                panel->halfSize.y - otherCloseButton->GetScaledHeight() / 10));
  otherCloseButton->SetParent(panel);
  otherCloseButton->visible = false;
  otherCloseButton->SetAnchors(1, 4);
  otherCloseButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));

  infoButton = new CSpriteButton(input, "Info", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "info_button"), true);
  infoButton->MoveTo(closeButton->GetPosition() + Vec2(closeButton->halfSize.x + infoButton->halfSize.x + 5, 0));
  infoButton->SetParent(panel);
  infoButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));

  nameBox = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_name_box"), false);
  nameBox->MoveTo(Vec2(-panel->halfSize.x + (int)(nameBox->GetScaledWidth() * 0.7f), 0));
  nameBox->SetParent(panel);
  nameText = new CTextObject(Vec2(0, 0), nameFont, loc->GetText(228, 0));
  nameText->SetParent(nameBox);
  nameText->SetColour(CColour(255, 234, 0, 255), 0);
  priceText = new CTextObject(Vec2(0, nameBox->halfSize.y - 10), priceFont, "");
  priceText->SetAnchors(0, 4);
  priceText->SetParent(nameBox);
  box = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  greyBox = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");

  MakeLists();
  int top = lists[0]->GetItems().size(), bottom = lists[1]->GetItems().size();
  bool longer = top < bottom, shorter = top >= bottom;
  Vec2 margin(-2, 0);
  lists[longer]->SetLimit(CDynamicScroller::LIMIT_ITEMS, margin);
  lists[shorter]->SetLimit(CDynamicScroller::ENDLESS, margin);
  lists[longer]->ScrollTo(0);
  lists[shorter]->ScrollTo(0);

  leftButton = new CSpriteButton(input, "PageLeft", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "scroll_arrow_left"), true);
  leftButton->MoveTo(Vec2(-lists[1]->halfSize.x - leftButton->halfSize.x, -lists[1]->GetY()));
  leftButton->SetParent(lists[1]);
  leftButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  rightButton =
      new CSpriteButton(input, "PageRight", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "scroll_arrow_right"), true);
  rightButton->MoveTo(Vec2(lists[1]->halfSize.x + rightButton->halfSize.x, -lists[1]->GetY()));
  rightButton->SetParent(lists[1]);
  rightButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));

  for (int i = 0; i < 2; i++) lists[i]->ScrollTo(systems->mode->shopOffset);
  UpdateLists(SNoTime().seconds);
  for (int i = 0; i < 2; i++) {
    UpdateStates(lists[i]);
    UpdateStates(fixedLists[i]);
  }
  slide = transitions->Create(0, 1, 1, 0.2f, TRANSITION_LINEAR, 0, true);
  transitions->Pause(slide);
}

void CTowerSelectionScreen_Phone::MakeLists() {
  float spacing = roundf(box->width * 1.55f);
  for (int i = 0; i < 2; i++) {
    int part = panel->GetScaledHeight() * 0.25f;
    float y = i == 0 ? -part : part;
    lists[i] = new CDynamicScroller(this, Rounded(Vec2((int)(box->width * 0.7f), y)), Vec2(spacing * 5, box->height * 1.1f));
    lists[i]->SetParent(panel);
    lists[i]->SetDirection(Vec2(spacing, 0));
    lists[i]->snaps = true;
    lists[i]->AddDelegate(this);
    lists[i]->canDragOut = true;
    lists[i]->dragOutAngle = 20;
    lists[i]->wheelPicksItem = true;

    fixedLists[i] = new CDynamicScroller(this, Rounded(Vec2(panel->halfSize.x - (int)(box->width * 0.8f), y)),
                                         Vec2(box->width, box->height));
    fixedLists[i]->SetParent(panel);
    fixedLists[i]->snaps = true;
    fixedLists[i]->SetLimit(CDynamicScroller::LIMIT_ITEMS, Vec2(0, 0));
    fixedLists[i]->SetDirection(Vec2(spacing, 0));
    fixedLists[i]->AddDelegate(this);
    fixedLists[i]->canDragOut = true;
    fixedLists[i]->dragOutAngle = 20;
    fixedLists[i]->wheelPicksItem = true;
  }
  LoadTowerOrder(game, lists[0], "Assets/JSON/ScreenDefinitions/TowerSelectionScreen/TowerOrderTop.json");
  LoadTowerOrder(game, lists[1], "Assets/JSON/ScreenDefinitions/TowerSelectionScreen/TowerOrderBottom.json");
  LoadTowerOrder(game, fixedLists[0], "Assets/JSON/ScreenDefinitions/TowerSelectionScreen/FixedTowerTop.json");
  LoadTowerOrder(game, fixedLists[1], "Assets/JSON/ScreenDefinitions/TowerSelectionScreen/FixedTowerBottom.json");
}

void CTowerSelectionScreen_Phone::UpdateLists(const float &dt) {
  if (!lists[0] || !lists[1]) return;
  lists[0]->Update(dt);
  lists[1]->Update(dt);
  bool longer = (int)lists[0]->GetItems().size() < (int)lists[1]->GetItems().size();
  if (lists[!longer]->dragging) {
    float by = lists[!longer]->offset - lists[longer]->offset;
    lists[longer]->ScrollTo(lists[longer]->offset + by);
  }
  lists[!longer]->ScrollTo(lists[longer]->offset);
  int count = lists[longer]->GetItems().size();
  int middle = lists[longer]->middle;
  if (leftButton) leftButton->SetAlpha(1.f, ALL_CORNERS);
  if (rightButton) rightButton->SetAlpha(1.f, ALL_CORNERS);
  if (middle == 2 && leftButton) leftButton->SetAlpha(0.5f, ALL_CORNERS);
  if (middle == count - 3 && rightButton) rightButton->SetAlpha(0.5f, ALL_CORNERS);
  CGameData *mode = systems->mode;
  mode->shopOffset = lists[longer]->offset;
}

void CTowerSelectionScreen_Phone::UpdateStates(CDynamicScroller *list) {
  if (!list) return;
  int count = list->GetItems().size();
  for (int i = 0; i < count; i++) {
    CBaseScrollerItem *item = list->GetItem(i);
    if (!item) continue;
    CTowerSelectionButtons *tower = dynamic_cast<CTowerSelectionButtons *>(item);
    if (!tower) continue;
    tower->state = GetState(tower);
    switch (tower->state) {
    case CTowerSelectionButtons::AVAILABLE:
      if (tower->box) tower->box->SetSprite(box, true);
      if (tower->icon) {
        SSpriteInfo *info = tower->normalIcon;
        if (!info) {
          info = textures->GetSpriteInfoPtr("in_game_hud", tower->name);
          tower->normalIcon = info;
        }
        tower->icon->SetSprite(info, true);
        tower->icon->SetColour(CColour(255, 255, 255, 255), ALL_CORNERS);
      }
      if (tower->cross) tower->cross->visible = false;
      if (tower->lock) tower->lock->visible = false;
      break;
    case CTowerSelectionButtons::NOT_ALLOWED:
      if (tower->box) tower->box->SetSprite(greyBox, true);
      if (tower->icon) {
        SSpriteInfo *info = tower->greyIcon;
        if (!info) {
          info = textures->GetSpriteInfoPtr("in_game_hud", tower->name);
          tower->greyIcon = info;
        }
        tower->icon->SetSprite(info, true);
        if (tower->cross) tower->cross->visible = true;
        if (tower->lock) tower->lock->visible = false;
        tower->icon->SetColour(CColour(255, 255, 255, 255), ALL_CORNERS);
      }
      break;
    case CTowerSelectionButtons::LOCKED:
      if (tower->box) tower->box->SetSprite(greyBox, true);
      if (tower->icon) {
        SSpriteInfo *info = tower->greyIcon;
        if (!info) {
          info = textures->GetSpriteInfoPtr("in_game_hud", tower->name + "_greyed");
          tower->greyIcon = info;
        }
        tower->icon->SetSprite(info, true);
        if (tower->cross) tower->cross->visible = false;
        if (tower->lock) tower->lock->visible = true;
        tower->icon->SetColour(CColour(255, 255, 255, 255), ALL_CORNERS);
      }
      break;
    case CTowerSelectionButtons::TOO_EXPENSIVE:
      if (tower->box) tower->box->SetSprite(greyBox, true);
      if (tower->icon) {
        SSpriteInfo *info = tower->greyIcon;
        if (!info) {
          info = textures->GetSpriteInfoPtr("in_game_hud", tower->name + "_greyed");
          tower->greyIcon = info;
        }
        tower->icon->SetSprite(info, true);
        if (tower->cross) tower->cross->visible = false;
        if (tower->lock) tower->lock->visible = false;
        tower->icon->SetColour(CColour(255, 0, 0, 255), ALL_CORNERS);
      }
      break;
    }
  }
}

void CTowerSelectionScreen_Phone::Uninit() {
  CBaseScreen::Uninit();
#define DELETE(p) \
  if (p) { \
    delete p; \
    p = 0; \
  }
  DELETE(fixedLists[0])
  DELETE(fixedLists[1])
  DELETE(leftButton)
  DELETE(rightButton)
  DELETE(lists[0])
  DELETE(lists[1])
  DELETE(nameText)
  DELETE(priceText)
  DELETE(nameBox)
  if (infoButton) infoButton->DeleteChildren();
  DELETE(infoButton)
  DELETE(closeButton)
  DELETE(otherCloseButton)
  DELETE(panel)
  transitions->DeleteTransition(slide);
}

void CTowerSelectionScreen_Phone::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "Close") {
    SlideOut();
    input->Reset();
  } else if (button == infoButton) {
    STowerInfoScreenData data;
    data.screen = game;
    if (selected) data.type = selected->type;
    screens->Add(CreateScreen("TowerInfoScreen", CScreen::Instance()->device, systems), &data, -1, 0);
  } else if (button == leftButton) {
    int top = lists[0]->GetItems().size(), bottom = lists[1]->GetItems().size();
  bool longer = top < bottom, shorter = top >= bottom;
    lists[longer]->ScrollTo(2 - lists[longer]->middle / 4 * 4);
    lists[shorter]->ScrollTo(lists[longer]->offset);
  } else if (button == rightButton) {
    int top = lists[0]->GetItems().size(), bottom = lists[1]->GetItems().size();
  bool longer = top < bottom, shorter = top >= bottom;
    lists[longer]->ScrollTo(-6 - lists[longer]->middle / 4 * 4);
    lists[shorter]->ScrollTo(lists[longer]->offset);
  }
}

void CTowerSelectionScreen_Phone::SlideOut() {
  transitions->Set(slide, 1, 0, 1, 0.2f, TRANSITION_LINEAR, 0, true);
  transitions->Restart(slide);
  transitions->Resume(slide);
}

void CTowerSelectionScreen_Phone::Draw() {
  if (panel) panel->Draw(false);
  if (otherCloseButton) otherCloseButton->Draw(false);
  if (closeButton) closeButton->Draw(false);
  if (infoButton) infoButton->Draw(true);
  if (nameBox) nameBox->Draw(false);
  if (lists[0] && lists[1] && panel) {
    Vec3 at = lists[0]->GetTotalPosition();
    SetScissor(at.x - lists[0]->halfSize.x, at.y - lists[0]->halfSize.y + -20, lists[0]->GetScaledWidth(),
               panel->GetScaledHeight() + 20);
    lists[0]->Draw(false);
    lists[1]->Draw(false);
    ClearScissor();
  }
  if (leftButton) leftButton->Draw(false);
  if (rightButton) rightButton->Draw(false);
  if (fixedLists[0]) fixedLists[0]->Draw(false);
  if (fixedLists[1]) fixedLists[1]->Draw(false);
  if (nameText && nameText->IsSeen()) nameText->Draw(false);
  if (priceText && priceText->IsSeen()) priceText->Draw(false);
  if (lists[0] && lists[1] && panel) {
    Vec3 at = lists[0]->GetTotalPosition();
    SetScissor(at.x - lists[0]->halfSize.x, at.y - lists[0]->halfSize.y, lists[0]->GetScaledWidth(), lists[0]->GetScaledHeight());
    for (unsigned i = 0; i < (unsigned)lists[0]->GetItems().size(); i++) static_cast<CTowerSelectionButtons *>(lists[0]->GetItem(i))->DrawTexts();
    ClearScissor();
    at = lists[1]->GetTotalPosition();
    SetScissor(at.x - lists[1]->halfSize.x, at.y - lists[1]->halfSize.y, lists[1]->GetScaledWidth(), lists[1]->GetScaledHeight());
    for (unsigned i = 0; i < (unsigned)lists[1]->GetItems().size(); i++) static_cast<CTowerSelectionButtons *>(lists[1]->GetItem(i))->DrawTexts();
    ClearScissor();
  }
  if (fixedLists[0] && fixedLists[1]) {
    for (unsigned i = 0; i < (unsigned)fixedLists[0]->GetItems().size(); i++) static_cast<CTowerSelectionButtons *>(fixedLists[0]->GetItem(i))->DrawTexts();
    for (unsigned i = 0; i < (unsigned)fixedLists[1]->GetItems().size(); i++)
      static_cast<CTowerSelectionButtons *>(fixedLists[1]->GetItem(i))->DrawTexts();
  }
}

void CTowerSelectionScreen_Phone::UpdateInput(const float &dt) {
  if (!transitions->IsPaused(slide)) return;
  if (closeButton) closeButton->UpdateTouches(dt);
  if (otherCloseButton) otherCloseButton->UpdateTouches(dt);
  if (infoButton) infoButton->UpdateTouches(dt);
  if (leftButton) leftButton->UpdateTouches(dt);
  if (rightButton) rightButton->UpdateTouches(dt);
  if (lists[0]) lists[0]->UpdateInput(dt);
  if (lists[1]) lists[1]->UpdateInput(dt);
  if (fixedLists[0]) fixedLists[0]->UpdateInput(dt);
  if (fixedLists[1]) fixedLists[1]->UpdateInput(dt);
  if (input->IsTouch(0, HAS_ENDED)) {
    Vec2 at = input->GetTouchPosition(0, AT_START);
    std::vector<CWeaponTask *> tasks;
    systems->tasks->GetInRange(CWeaponTaskManager::COLLECTABLE, at, tasks, 50);
    bool sent = false;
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
      SlideOut();
      if (input->IsTouch(0, HAS_ENDED)) {
        systems->towers->UpdateInput(dt, this);
        systems->aircraft->UpdateInput(dt);
      }
      input->Reset();
    }
  }
}

void CTowerSelectionScreen_Phone::Update(const float &dt) {
  if (closeButton) closeButton->Update(dt);
  if (otherCloseButton) {
    otherCloseButton->UpdateMatrix(false);
    otherCloseButton->Update(dt);
  }
  if (infoButton) infoButton->Update(dt);
  if (leftButton) leftButton->Update(dt);
  if (rightButton) rightButton->Update(dt);
  for (int i = 0; i < 2; i++) {
    UpdateStates(lists[i]);
    UpdateStates(fixedLists[i]);
  }
  UpdateLists(dt);
  if (fixedLists[0]) fixedLists[0]->Update(dt);
  if (fixedLists[1]) fixedLists[1]->Update(dt);
  if (transitions->IsPaused(slide)) {
    CBaseScreen *info = screens->FindFromSelf("TowerInfoScreen");
    if (info) {
      switch (info->state) {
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
  panel->SetY(Lerp(CScreen::Instance()->height * 2, CScreen::Instance()->height - panel->halfSize.y, transitions->GetValue(slide)));
  if (transitions->IsOver(slide)) {
    transitions->Pause(slide);
    if (!screens->FindFromSelf("TowerInfoScreen") && panel->GetY() > CScreen::Instance()->height) Close(this);
  }
}

void CTowerSelectionScreen_Phone::OnDragOut(CDynamicScroller *list, int item) {
  if (item < 0) return;
  CTowerSelectionButtons *tower = static_cast<CTowerSelectionButtons *>(list->GetItem(item));
  if (!tower || tower->state != CTowerSelectionButtons::AVAILABLE) return;
  STowerPlacementData data;
  data.tower = systems->towerFactory->Name(0, tower->GetType());
  data.at = input->GetTouchPosition(0, AT_MOVE);
  CBaseScreen *screen = screens->Find("GameScreen");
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
  screen->Add(placement, &data, -1, 0);
  SlideOut();
}

void CTowerSelectionScreen_Phone::OnTouch(CDynamicScroller *list, int item) {
  if (item < 0) return;
  CTowerSelectionButtons *tower = dynamic_cast<CTowerSelectionButtons *>(list->GetItem(item));
  if (tower) {
    selected = tower;
    if (tower->state == CTowerSelectionButtons::LOCKED) return;
    if (nameText) {
      nameText->MoveTo(Vec2(0, 15 - nameBox->halfSize.y + 8));
      nameText->SetText(tower->file);
      nameText->SetColour(CColour(255, 234, 0, 255), 0);
      nameText->SetScale(Vec2(1, 1));
      nameText->SetWrapWidth(nameBox->GetScaledWidth() - 8, false);
      nameText->FitWidth(nameBox->GetScaledWidth() - 8, 0);
    }
    if (priceText) {
      STowerInfo *info = systems->towerFactory->GetInfoByType(tower->type);
      int price = info ? game->rules->GetTowerPrice(info->tower, info) : -1;
      std::string text = tower->state == CTowerSelectionButtons::NOT_ALLOWED ? loc->GetText(249, 0)
                                                                             : "$" + FormatNumber(price, loc->GetText(2, 0));
      priceText->MoveTo(Vec2(0, nameBox->halfSize.y - 8));
      priceText->SetText(text);
      priceText->SetColour(CColour(255, 255, 255, 255), 0);
    }
    if (priceText) priceText->visible = true;
  } else {
    if (nameText) {
      nameText->MoveTo(Vec2(0, 15 - nameBox->halfSize.y));
      nameText->SetText(tower->file);              // of no tower
    }
    if (priceText) priceText->visible = false;
  }
}

void CTowerSelectionScreen_Phone::Show() {
  CBloonsBaseScreen::Show();
  transitions->Resume(slide);
}

void CTowerSelectionScreen_Phone::OnPause() {
  CBloonsBaseScreen::OnPause();
  Close(this);
}

int CTowerSelectionScreen_Phone::GetState(const CTowerSelectionButtons *tower) const {
  if (!tower) return CTowerSelectionButtons::LOCKED;
  if (systems->profile->usesLevels) {
    bool ignoresLevel = systems->debug->GetValue("towersIgnoreLevel");
    if (!ignoresLevel && !IsUnlocked(tower->type)) return CTowerSelectionButtons::LOCKED;
    if (!IsAllowed(tower->type)) return CTowerSelectionButtons::NOT_ALLOWED;
    bool ignoresMoney = systems->debug->GetValue("towersIgnoreMoney");
    if (ignoresMoney || game->kind == CGameScreen::SANDBOX ||
        game->data->CountFreeTowers(tower->type) + systems->profile->CountFreeTowers(tower->type) != 0) {
      return CTowerSelectionButtons::AVAILABLE;
    }
    double cash = game->data->cash;
    STowerInfo *info = systems->towerFactory->GetInfoByType(tower->type);
    int price = info ? game->rules->GetTowerPrice(info->tower, info) : -1;
    if (!(cash >= price)) return CTowerSelectionButtons::TOO_EXPENSIVE;
  }
  return CTowerSelectionButtons::AVAILABLE;
}

bool CTowerSelectionScreen_Phone::IsAllowed(const unsigned long &type) const {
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

void CTowerSelectionScreen_Phone::On(CRoundEndedEvent *event, bool *stop) {}

void CTowerSelectionScreen_Phone::On(CLostGameEvent *event, bool *stop) { SlideOut(); }

void CTowerSelectionScreen_Phone::OnBack() {
  SButtonEvent event;
  OnButton(closeButton, event);
}

bool CTowerSelectionScreen_Phone::TryActivate(CWeapon *weapon, CGameScreen *screen, CGameSystemPointers *systems, const Vec2 &at) {
  return ActivateAbility(weapon, screen, systems, at);
}

Vec2 CTowerSelectionScreen_Phone::GetFirstTowerPosition() {
  Vec2 at(0, 0);
  if (lists[0]) {
    CBaseScrollerItem *item = lists[0]->GetItem(0);
    if (item) at = ToVec2(item->GetWorldPosition());
  }
  return at;
}

CTowerSelectionScreen_Phone::~CTowerSelectionScreen_Phone() {}
