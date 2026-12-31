// CTowerSelectionScreen_Phone5: the tower shop of a battle beside the map, on phones with a wide screen.
// MATCH 0x726384 _GLOBAL__sub_I_TowerSelectionScreen_Phone5.cpp
// MATCH 0x726a8c _ZN28CTowerSelectionScreen_Phone5C2EP19CGameSystemPointers
// MATCH 0x726b7c _ZN28CTowerSelectionScreen_Phone54InitEP11IScreenData
// MATCH 0x7279d0 _ZN28CTowerSelectionScreen_Phone59MakeListsEv
// MATCH 0x727f68 _ZN28CTowerSelectionScreen_Phone511UpdateListsERKf
// MATCH 0x7280fc _ZN28CTowerSelectionScreen_Phone512UpdateStatesEP16CDynamicScroller
// MATCH 0x728768 _ZN28CTowerSelectionScreen_Phone56UninitEv
// MATCH 0x7288b4 _ZN28CTowerSelectionScreen_Phone58OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x728a94 _ZThn440_N28CTowerSelectionScreen_Phone58OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x728a9c _ZN28CTowerSelectionScreen_Phone54DrawEv
// MATCH 0x728e2c _ZN28CTowerSelectionScreen_Phone511UpdateInputERKf
// MATCH 0x728ef8 _ZN28CTowerSelectionScreen_Phone56UpdateERKf
// MATCH 0x728fdc _ZN28CTowerSelectionScreen_Phone59OnDragOutEP16CDynamicScrolleri
// MATCH 0x72940c _ZThn432_N28CTowerSelectionScreen_Phone59OnDragOutEP16CDynamicScrolleri
// MATCH 0x729414 _ZN28CTowerSelectionScreen_Phone57OnTouchEP16CDynamicScrolleri
// MATCH 0x729770 _ZThn432_N28CTowerSelectionScreen_Phone57OnTouchEP16CDynamicScrolleri
// MATCH 0x729778 _ZN28CTowerSelectionScreen_Phone56OnHoldEP16CDynamicScrolleri
// MATCH 0x7298dc _ZThn432_N28CTowerSelectionScreen_Phone56OnHoldEP16CDynamicScrolleri
// MATCH 0x7298e4 _ZNK28CTowerSelectionScreen_Phone58GetStateEPK22CTowerSelectionButtons
// MATCH 0x729af8 _ZNK28CTowerSelectionScreen_Phone59IsAllowedERKm
// MATCH 0x729ba4 _ZN28CTowerSelectionScreen_Phone52OnEP19CTowerPlacementDonePb
// MATCH 0x729ee8 _ZThn552_N28CTowerSelectionScreen_Phone52OnEP19CTowerPlacementDonePb
// MATCH 0x729ef0 _ZN28CTowerSelectionScreen_Phone52OnEP19CTowerUnlockedEventPb
// MATCH 0x72a154 _ZThn568_N28CTowerSelectionScreen_Phone52OnEP19CTowerUnlockedEventPb
// MATCH 0x72a15c _ZN28CTowerSelectionScreen_Phone521GetFirstTowerPositionEv
// MATCH 0x72a1ac _ZN28CTowerSelectionScreen_Phone5D2Ev
// MATCH 0x72a220 _ZN28CTowerSelectionScreen_Phone5D0Ev
// MATCH 0x72a29c _ZThn440_N28CTowerSelectionScreen_Phone5D1Ev
// MATCH 0x72a310 _ZThn440_N28CTowerSelectionScreen_Phone5D0Ev
// MATCH 0x72a38c _ZThn552_N28CTowerSelectionScreen_Phone5D1Ev
// MATCH 0x72a400 _ZThn552_N28CTowerSelectionScreen_Phone5D0Ev
// MATCH 0x72a47c _ZN9CObserverI19CTowerPlacementDoneE7ReceiveEP6IEventPb
// MATCH 0x72a4bc _ZN9CObserverI19CTowerPlacementDoneE11ManagerGoneEv
// MATCH 0x72a4c4 _ZN9CObserverI19CTowerPlacementDoneE2OnEPS0_
// MATCH 0x72a4c8 _ZThn568_N28CTowerSelectionScreen_Phone5D1Ev
// MATCH 0x72a53c _ZThn568_N28CTowerSelectionScreen_Phone5D0Ev
// MATCH 0x72a5b8 _ZN9CObserverI19CTowerPlacementDoneED2Ev
// MATCH 0x72a5f4 _ZN9CObserverI19CTowerPlacementDoneED0Ev
// MATCH 0x72a630 _ZN9CObserverI19CTowerPlacementDoneE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/effect_names.h"
#include "tower_selection_screen_phone5.h"
#include "game_screen.h"
#include "input.h"
#include "math_helper.h"
#include "renderable.h"
#include "screen.h"
#include "sprite.h"
#include "sprite_button.h"
#include "text_object.h"
#include "tower_placement_screen.h"
#include "tower_selection_buttons.h"

std::string FormatNumber(int number, const std::string &separator);  // 0x83d148, with one between the thousands

static Vec2 ToVec2(const Vec3 &v) { return Vec2(v.x, v.y); }

CTowerSelectionScreen_Phone5::CTowerSelectionScreen_Phone5(CGameSystemPointers *s)
    : CTowerSelectionScreen_Base("TowerSelectionScreen", s), unknown248(0), panel(0), infoButton(0), nameBox(0), priceBox(0),
      nameText(0), priceText(0), leftButton(0), rightButton(0), selected(0), box(0), greyBox(0) {}

void CTowerSelectionScreen_Phone5::Init(IScreenData *d) {
  CBaseScreen::Init(d);
  STowerSelectionData *data = static_cast<STowerSelectionData *>(d);
  StartUsingAsset(CAssetBag::TEXTURE, "in_game_hud");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_20_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_black_stroke");
  boost::shared_ptr<CFont> nameFont = fonts->GetFont("oetztype_24_black_stroke");
  boost::shared_ptr<CFont> priceFont = fonts->GetFont("oetztype_20_black_stroke");
  if (data) {
    game = data->screen;
    unknown248 = data->unknown10;
  }
  panel = new CBasePositionableObject();
  SSpriteInfo *background = textures->GetSpriteInfoPtr("in_game_hud", "side_hud_bg");
  panel->SetSize(Vec2(background->width, background->height));
  panel->MoveTo(Vec2(CScreen::Instance()->width - panel->halfSize.x + CMap::GetBorder(),
                     CScreen::Instance()->height - panel->halfSize.y));
  float width = panel->GetScaledWidth() - CMap::GetBorder();
  float border = CMap::GetBorder();
  float left = CScreen::Instance()->width - width;

  infoButton = new CSpriteButton(input, "Info", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "info_button"), true);
  infoButton->MoveTo(Vec2(left + infoButton->GetScaledWidth() / -10,
                          CScreen::Instance()->height + infoButton->GetScaledHeight() / -10));
  infoButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  infoButton->SetAnchors(2, 4);

  nameBox = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_name_box"), false);
  nameBox->MoveTo(border * -0.5f, nameBox->halfSize.y - panel->halfSize.y);
  nameBox->SetParent(panel);
  nameText = new CTextObject(Vec2(0, 0), nameFont, loc->GetText(228, 0));
  nameText->SetParent(nameBox);
  nameText->SetColour(CColour(255, 234, 0, 255), 0);
  priceText = new CTextObject(Vec2(0, 8), priceFont, "");
  priceText->SetParent(nameBox);
  box = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  greyBox = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");

  MakeLists();
  int top = lists[0]->GetItems().size(), bottom = lists[1]->GetItems().size();
  int longer = top < bottom, shorter = top >= bottom;
  Vec2 margin(-1, 0);
  lists[longer]->SetLimit(CDynamicScroller::LIMIT_EDGES, margin);
  lists[shorter]->SetLimit(CDynamicScroller::ENDLESS, margin);
  lists[longer]->ScrollTo(0);
  lists[shorter]->ScrollTo(0);
  lists[longer]->SetHold(5, 0.4f);
  lists[shorter]->SetHold(5, 0.4f);
  float x = (lists[1]->GetX() - lists[0]->GetX()) * 0.5f;

  leftButton = new CSpriteButton(input, "PageLeft", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "scroll_arrow_left"), true);
  leftButton->TurnBy(90);
  leftButton->MoveTo(Vec2(x, 12 - lists[1]->halfSize.y - leftButton->halfSize.y));
  leftButton->SetParent(lists[0]);
  leftButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  rightButton =
      new CSpriteButton(input, "PageRight", Vec2(0, 0), textures->GetSpriteInfoPtr("in_game_hud", "scroll_arrow_right"), true);
  rightButton->TurnBy(90);
  rightButton->MoveTo(Vec2(x, lists[1]->halfSize.y + rightButton->halfSize.y + -12));
  rightButton->SetParent(lists[0]);
  rightButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));

  for (int i = 0; i < 2; i++) lists[i]->ScrollTo(systems->mode->shopOffset);
  UpdateLists(SNoTime().seconds);
  for (int i = 0; i < 2; i++) {
    UpdateStates(lists[i]);
    UpdateStates(fixedLists[i]);
  }
  CObserver<CTowerPlacementDone>::Observe(systems->events);
  CObserver<CTowerUnlockedEvent>::Observe(systems->events);
}

void CTowerSelectionScreen_Phone5::MakeLists() {
  float inset = CMap::GetBorder() * 0.5f;
  float spacing = roundf(box->width * 1.2f);
  for (int i = 0; i < 2; i++) {
    float middle = (int)(panel->GetScaledWidth() - CMap::GetBorder()) * (i == 0 ? -0.22 : 0.24);
    lists[i] = new CDynamicScroller(this, Vec2(middle - inset, 10), Vec2(box->width * 1.2f, spacing * 4));
    lists[i]->SetParent(panel);
    lists[i]->SetDirection(Vec2(0, spacing));
    lists[i]->snaps = true;
    lists[i]->SetLimit(CDynamicScroller::LIMIT_EDGES, Vec2(0, 0));
    lists[i]->AddDelegate(this);
    lists[i]->canDragOut = true;
    lists[i]->dragOutAngle = 20;
    lists[i]->wheelPicksItem = true;

    fixedLists[i] = new CDynamicScroller(this, Vec2(middle - inset, panel->halfSize.y - (int)(box->height * 0.6f)),
                                         Vec2(box->width * 0.8f, box->height));
    fixedLists[i]->SetParent(panel);
    fixedLists[i]->snaps = true;
    fixedLists[i]->SetLimit(CDynamicScroller::LIMIT_ITEMS, Vec2(0, 0));
    fixedLists[i]->SetDirection(Vec2(0, spacing));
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

void CTowerSelectionScreen_Phone5::UpdateLists(const float &dt) {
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
  if (middle == 1 && leftButton) leftButton->SetAlpha(0.5f, ALL_CORNERS);
  if (middle == count - 3 && rightButton) rightButton->SetAlpha(0.5f, ALL_CORNERS);
  CGameData *mode = systems->mode;
  mode->shopOffset = lists[longer]->offset;
}

void CTowerSelectionScreen_Phone5::UpdateStates(CDynamicScroller *list) {
  if (!list) return;
  int count = list->GetItems().size();
  for (int i = 0; i < count; i++) {
    CBaseScrollerItem *item = list->GetItem(i);
    if (!item) continue;
    CTowerSelectionButtons *tower = dynamic_cast<CTowerSelectionButtons *>(item);
    if (!tower) continue;
    unsigned state = GetState(tower);
    if (tower->state == state) continue;
    tower->state = state;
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

void CTowerSelectionScreen_Phone5::Uninit() {
  CBloonsBaseScreen::Uninit();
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
  DELETE(priceBox)
  DELETE(nameBox)
  if (infoButton) infoButton->DeleteChildren();
  DELETE(infoButton)
  DELETE(panel)
}

void CTowerSelectionScreen_Phone5::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == infoButton) {
    STowerInfoScreenData data;
    data.screen = game;
    if (selected) data.type = selected->type;
    screens->Add(CreateScreen("TowerInfoScreen", CScreen::Instance()->device, systems), &data, -1, 0);
  } else if (button == leftButton) {
    int top = lists[0]->GetItems().size(), bottom = lists[1]->GetItems().size();
    bool longer = top < bottom, shorter = top >= bottom;
    lists[longer]->ScrollTo(-1.5 - (lists[longer]->middle / 3 * 3 - 3));
    lists[shorter]->ScrollTo(lists[longer]->offset);
  } else if (button == rightButton) {
    int top = lists[0]->GetItems().size(), bottom = lists[1]->GetItems().size();
    bool longer = top < bottom, shorter = top >= bottom;
    lists[longer]->ScrollTo(-1.5 - (lists[longer]->middle / 3 * 3 + 3));
    lists[shorter]->ScrollTo(lists[longer]->offset);
  }
}

void CTowerSelectionScreen_Phone5::Draw() {
  if (panel) panel->Draw(false);
  if (infoButton) infoButton->Draw(true);
  if (nameBox) nameBox->Draw(false);
  if (priceBox) priceBox->Draw(false);
  if (lists[0] && lists[1] && panel) {
    Vec3 at = lists[0]->GetTotalPosition();
    float x = at.x - lists[0]->halfSize.x, y = at.y - lists[0]->halfSize.y;
    SetScissor(x + -20, y, panel->GetScaledWidth() + 20,
               lists[0]->GetScaledHeight());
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

void CTowerSelectionScreen_Phone5::UpdateInput(const float &dt) {
  if (infoButton) infoButton->UpdateTouches(dt);
  if (leftButton) leftButton->UpdateTouches(dt);
  if (rightButton) rightButton->UpdateTouches(dt);
  if (lists[0]) lists[0]->UpdateInput(dt);
  if (lists[1]) lists[1]->UpdateInput(dt);
  if (fixedLists[0]) fixedLists[0]->UpdateInput(dt);
  if (fixedLists[1]) fixedLists[1]->UpdateInput(dt);
}

void CTowerSelectionScreen_Phone5::Update(const float &dt) {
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
}

void CTowerSelectionScreen_Phone5::OnDragOut(CDynamicScroller *list, int item) {
  if (item < 0) return;
  CTowerSelectionButtons *tower = static_cast<CTowerSelectionButtons *>(list->GetItem(item));
  if (!tower || tower->state != CTowerSelectionButtons::AVAILABLE) return;
  selected = tower;
  STowerPlacementData data;
  data.tower = systems->towerFactory->Name(0, tower->GetType());
  data.at = input->GetTouchPosition(0, AT_MOVE);
  CBaseScreen *screen = screens->Find("GameScreen");
  CTowerPlacementScreen *placement =
      dynamic_cast<CTowerPlacementScreen *>(CreateScreen("TowerPlacementScreen", CScreen::Instance()->device, systems));
  float right = CScreen::Instance()->width - (panel->GetScaledWidth() - CMap::GetBorder());
  {
    float bottom = CScreen::Instance()->height - 50.f;
    placement->AddBlocked(FloatRect(0, 60, bottom, CScreen::Instance()->height));
  }
  {
    float bottom = CScreen::Instance()->height - 50.f;
    placement->AddBlocked(FloatRect(right - 60, right, bottom, CScreen::Instance()->height));
  }
  {
    float end = right + panel->GetScaledWidth();
    placement->AddBlocked(FloatRect(right, end, 0, CScreen::Instance()->height));
  }
  placement->AddBlocked(FloatRect(right - 55, right, 0, 80));
  placement->AddBlocked(FloatRect(0, 50, 0, 60));
  screen->Add(placement, &data, -1, 0);
  selected->SetHidden(true);
  if (selected->type == 0x100000 || selected->type == 0x80000) infoButton->visible = false;
}

void CTowerSelectionScreen_Phone5::OnTouch(CDynamicScroller *list, int item) {
  if (item < 0) return;
  CTowerSelectionButtons *tower = dynamic_cast<CTowerSelectionButtons *>(list->GetItem(item));
  if (tower) {
    selected = tower;
    if (tower->state == CTowerSelectionButtons::LOCKED) return;
    if (nameText) {
      nameText->MoveTo(Vec2(0, -6));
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
      priceText->MoveTo(Vec2(0, 14));
      priceText->SetText(text);
      priceText->SetColour(CColour(255, 255, 255, 255), 0);
    }
    if (priceBox) priceBox->visible = true;
    if (priceText) priceText->visible = true;
  } else {
    if (nameText) {
      nameText->SetText(tower->file);              // of no tower
    }
    if (priceBox) priceBox->visible = false;
    if (priceText) priceText->visible = false;
  }
}

void CTowerSelectionScreen_Phone5::OnHold(CDynamicScroller *list, int item) {
  if (item < 0) return;
  CTowerSelectionButtons *tower = dynamic_cast<CTowerSelectionButtons *>(list->GetItem(item));
  if (!tower) return;
  if (Find("TowerInfoScreen")) return;
  STowerInfoScreenData data;
  data.screen = game;
  data.unknown9 = true;
  data.type = tower->type;
  screens->Add(CreateScreen("TowerInfoScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

int CTowerSelectionScreen_Phone5::GetState(const CTowerSelectionButtons *tower) const {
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

bool CTowerSelectionScreen_Phone5::IsAllowed(const unsigned long &type) const {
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

void CTowerSelectionScreen_Phone5::On(CTowerPlacementDone *event, bool *stop) {
  if (event->placed && event->again) return;
  // The tower that was taken comes back.
  for (int l = 0; l < 2; l++) {
    CDynamicScroller *list = lists[l];
    for (unsigned i = 0; i < (unsigned)list->GetItems().size(); i++) {
      CTowerSelectionButtons *tower = dynamic_cast<CTowerSelectionButtons *>(list->GetItem(i));
      if (!tower || !tower->icon || tower->icon->visible) continue;
      if (event->placed) tower->icon->SetScale(Vec2(0.4f, 0.4f));
      tower->SetHidden(false);
      selected = 0;
    }
  }
  for (int l = 0; l < 2; l++) {
    CDynamicScroller *list = fixedLists[l];
    for (unsigned i = 0; i < (unsigned)list->GetItems().size(); i++) {
      CTowerSelectionButtons *tower = dynamic_cast<CTowerSelectionButtons *>(list->GetItem(i));
      if (!tower || !tower->icon || tower->icon->visible) continue;
      if (event->placed) tower->icon->SetScale(Vec2(0.4f, 0.4f));
      tower->SetHidden(false);
      selected = 0;
    }
  }
  if (infoButton && !infoButton->visible) infoButton->visible = true;
}

void CTowerSelectionScreen_Phone5::On(CTowerUnlockedEvent *event, bool *stop) {
  STowerInfo *info = systems->towerFactory->GetInfoByType(event->type);
  if (!info || !info->needsUnlock || event->path != 0 || event->tier != 0) return;
  for (int l = 0; l < 2; l++) {
    for (unsigned i = 0; i < (unsigned)lists[l]->GetItems().size(); i++) delete lists[l]->GetItem(i);
    lists[l]->items.clear();
  }
  LoadTowerOrder(game, lists[0], "Assets/JSON/ScreenDefinitions/TowerSelectionScreen/TowerOrderTop.json");
  LoadTowerOrder(game, lists[1], "Assets/JSON/ScreenDefinitions/TowerSelectionScreen/TowerOrderBottom.json");
  for (int i = 0; i < 2; i++) lists[i]->ScrollTo(systems->mode->shopOffset);
  UpdateLists(SNoTime().seconds);
  for (int i = 0; i < 2; i++) UpdateStates(lists[i]);
}

Vec2 CTowerSelectionScreen_Phone5::GetFirstTowerPosition() {
  Vec2 at(0, 0);
  if (lists[0]) {
    CBaseScrollerItem *item = lists[0]->GetItem(0);
    if (item) at = ToVec2(item->GetWorldPosition());
  }
  return at;
}

