// The menu of the ten special missions: one card per mission, the one in the middle can be played. A mission above the player's
// rank can't be started unless the debug setting "missionsIgnoreLevel" is on or the profile has everything unlocked.
// Left close: the constructor (the last two fields of lastStep are zeroed as one 16-byte store in the game), Init (one landing
// pad isn't merged, 4 bytes), UpdateFixedStep (two registers swapped) and On(CMonkeyMoneyUpdated) (as in the other menus).
// NEAR 0x6c97ac _ZN30CSpecialMissionSelectionScreen2OnEP19CMonkeyMoneyUpdatedPb
// NEAR  0x6c6064 _ZN30CSpecialMissionSelectionScreenC2EP19CGameSystemPointers
// MATCH 0x6c6280 _ZN30CSpecialMissionSelectionScreenD2Ev
// MATCH 0x6c640c _ZThn400_N30CSpecialMissionSelectionScreenD1Ev
// MATCH 0x6c6414 _ZThn520_N30CSpecialMissionSelectionScreenD1Ev
// MATCH 0x6c641c _ZThn536_N30CSpecialMissionSelectionScreenD1Ev
// MATCH 0x6c6424 _ZN30CSpecialMissionSelectionScreenD0Ev
// MATCH 0x6c643c _ZThn400_N30CSpecialMissionSelectionScreenD0Ev
// MATCH 0x6c6458 _ZThn520_N30CSpecialMissionSelectionScreenD0Ev
// MATCH 0x6c6474 _ZThn536_N30CSpecialMissionSelectionScreenD0Ev
// MATCH 0x6c6490 _ZN30CSpecialMissionSelectionScreen4vf19Ev
// NEAR  0x6c6578 _ZN30CSpecialMissionSelectionScreen4InitEP11IScreenData
// MATCH 0x6c7828 _ZN30CSpecialMissionSelectionScreen19CreateMapThumbnailsEv
// MATCH 0x6c7f28 _ZN30CSpecialMissionSelectionScreen4vf18ERK9STimeStep
// MATCH 0x6c8208 _ZN30CSpecialMissionSelectionScreen7ConfirmEv
// NEAR  0x6c83e8 _ZN30CSpecialMissionSelectionScreen15UpdateFixedStepERKf
// MATCH 0x6c881c _ZN30CSpecialMissionSelectionScreen11ShowUnlocksEv
// MATCH 0x6c8b7c _ZN30CSpecialMissionSelectionScreen14ScrollToTargetERKf
// MATCH 0x6c8c5c _ZN30CSpecialMissionSelectionScreen6UninitEv
// MATCH 0x6c8d48 _ZN30CSpecialMissionSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6c92b4 _ZN30CSpecialMissionSelectionScreen4PlayEP16CDynamicScrolleriP17CMissionInfoPanel
// MATCH 0x6c93f8 _ZThn400_N30CSpecialMissionSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6c9400 _ZN30CSpecialMissionSelectionScreen4vf10Ev
// MATCH 0x6c94c0 _ZN30CSpecialMissionSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6c9600 _ZThn392_N30CSpecialMissionSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6c9608 _ZN30CSpecialMissionSelectionScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6c9794 _ZThn392_N30CSpecialMissionSelectionScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6c979c _ZN30CSpecialMissionSelectionScreen15OnOverlayPlayedEP17CMissionInfoPanel
// MATCH 0x6c97a4 _ZThn512_N30CSpecialMissionSelectionScreen15OnOverlayPlayedEP17CMissionInfoPanel
// MATCH 0x6c99dc _ZThn520_N30CSpecialMissionSelectionScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x6c99e4 _ZN30CSpecialMissionSelectionScreen2OnEP14CTokensUpdatedPb
// MATCH 0x6c99e8 _ZThn536_N30CSpecialMissionSelectionScreen2OnEP14CTokensUpdatedPb
// MATCH 0x6c99ec _ZN30CSpecialMissionSelectionScreen4vf11Ev
// MATCH 0x600698 _ZN25CSpecialMissionSelectDataD2Ev
// MATCH 0x6006b8 _ZN25CSpecialMissionSelectDataD0Ev
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "mission_info_panel.h"
#include "menu.h"

class CTokensUpdated : public IEvent {};

class CSpecialMissionSelectionScreen : public CBloonsBaseScreen,
                                       public CDynamicScrollerDelegate,
                                       public IButtonDelegate,
                                       public IMissionInfoPanelListener,
                                       public CObserver<CMonkeyMoneyUpdated>,
                                       public CObserver<CTokensUpdated> {
public:
  CSpecialMissionSelectionScreen(CGameSystemPointers *systems);  // 0x6c6064
  virtual ~CSpecialMissionSelectionScreen();       // 0x6c6280
  virtual void Init(IScreenData *data);            // 0x6c6578
  virtual void Uninit();                           // 0x6c8c5c
  virtual void vf10();                             // 0x6c9400, the back key
  virtual void vf11();                             // 0x6c99ec
  virtual void UpdateFixedStep(const float &dt);   // 0x6c83e8
  virtual void vf18(const STimeStep &step);        // 0x6c7f28
  virtual void vf19();                             // 0x6c6490, draws
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6c8d48
  virtual void OnMiddle(CDynamicScroller *scroller, int item);  // 0x6c94c0
  virtual void OnTap(CDynamicScroller *scroller, int item);     // 0x6c9608
  virtual void OnOverlayPlayed(CMissionInfoPanel *panel);       // 0x6c979c
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);      // 0x6c97ac
  virtual void On(CTokensUpdated *event, bool *stop);           // 0x6c99e4

  void CreateMapThumbnails();                      // 0x6c7828, this name is in the binary; the next ones are ours
  void Confirm();                                  // 0x6c8208
  void ShowUnlocks();                              // 0x6c881c
  void ScrollToTarget(const float &dt);            // 0x6c8b7c
  void Play(CDynamicScroller *scroller, int item, CMissionInfoPanel *panel);  // 0x6c92b4

  CSpecialMissionSelectData select;                // +0x228, what the game handed back
  CCompoundSprite *rear, *front, *cogs;            // +0x250
  void *unknown268;
  CDynamicScroller *list;                          // +0x270
  float pixels;                                    // +0x278, the list's position
  int selected;                                    // +0x27c
  bool moving;                                     // +0x280, the list goes to `target` by itself
  int target;                                      // +0x284
  CBuildingName *title;                            // +0x288
  std::vector<std::string> names;                  // +0x290, the missions in the order of the list
  bool loaded;                                     // +0x2a8, the loading screen is gone
  bool overlay;                                    // +0x2a9, the "completed" stamp of the mission just won is playing
  CSpriteButtonExtra *moneyBar;                    // +0x2b0
  CSpriteButton *homeButton;                       // +0x2b8
  void *unknown2c0;
  CSpriteButton *previousButton, *nextButton;      // +0x2c8
  STimeStep lastPress, lastStep;                   // +0x2d8, +0x308
  void *unknown338;
  bool confirm;                                    // +0x340, a saved game exists: ask before starting a mission
  CDynamicScroller *pendingScroller;               // +0x348, the tap that waits for the answer
  int pendingItem;                                 // +0x350
  CMissionInfoPanel *pendingPanel;                 // +0x358
};

static inline Vec2 MovedBy(Vec2 a, float x, float y) { return Vec2(a.x + x, a.y + y); }
template <class T> static void Delete(T *&p) {
  if (p) {
    delete p;
    p = 0;
  }
}
template <class T> int IndexOf(const std::vector<T> &list, T name);  // 0x37e3b0
static void Enable(CSpriteButton *&button, bool on) {
  if (!button->IsDisabled() && !on) {
    button->SetDisabled(true);
    button->SetAlpha((unsigned char)125, 4);
  } else if (button->IsDisabled() && on) {
    button->SetDisabled(false);
    button->SetAlpha((unsigned char)255, 4);
  }
}

CSpecialMissionSelectionScreen::CSpecialMissionSelectionScreen(CGameSystemPointers *systems)
    : CBloonsBaseScreen("SpecialMissionSelectionScreen", systems), rear(0), front(0), cogs(0), unknown268(0), list(0), moving(false),
      target(0), title(0), loaded(false), overlay(false), moneyBar(0), homeButton(0), unknown2c0(0), confirm(false),
      pendingScroller(0), pendingItem(-1), pendingPanel(0) {
  lastPress.unknown8 = 0;
  lastStep.unknown8 = 0;
  lastStep.unknown20 = 0;
  lastStep.unknown28 = 0;
  previousButton = nextButton = 0;
}

CSpecialMissionSelectionScreen::~CSpecialMissionSelectionScreen() {}

void CSpecialMissionSelectionScreen::vf19() {
  if (rear) rear->Draw(1);
  if (cogs) cogs->Draw(1);
  if (list) list->Draw(1);
  if (front) front->Draw(1);
  if (title) title->Draw(1);
  if (moneyBar) moneyBar->Draw(1);
  homeButton->Draw(1);
  if (previousButton) previousButton->Draw(1);
  if (nextButton) nextButton->Draw(1);
}

void CSpecialMissionSelectionScreen::Init(IScreenData *data) {
  CBloonsBaseScreen::Init(data);
  CObserver<CMonkeyMoneyUpdated>::Observe(systems->events);
  CObserver<CTokensUpdated>::Observe(systems->events);
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "cog_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select_walls");
  StartUsingAsset(CAssetBag::TEXTURE, "mission_select_panels");
  StartUsingAsset(CAssetBag::TEXTURE, "mission_select");
  StartUsingAsset(CAssetBag::TEXTURE, "special_mission_map_thumbs");
  StartUsingAsset(CAssetBag::FONT, "main_menu_font");
  StartUsingAsset(CAssetBag::FONT, "oetztype_20");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_grey_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  names.push_back("full_house");
  names.push_back("moab_madness");
  names.push_back("protect_monkey_town");
  names.push_back("there_can_be_only_one");
  names.push_back("special_agents_only");
  names.push_back("covert_pops");
  names.push_back("wizard_lord");
  names.push_back("fast_upgrades");
  names.push_back("short_lived");
  names.push_back("no_escape");
  select.won = false;
  select.name = "";
  if (data) {
    select.name = static_cast<CSpecialMissionSelectData *>(data)->name;
    select.won = static_cast<CSpecialMissionSelectData *>(data)->won;
    delete data;
  }
  const std::string folder = "Assets/JSON/UILayout/";
  rear = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
                             textures->GetCompoundSprite(folder, "map_select_rear.json", true), 0);
  front = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
                              textures->GetCompoundSprite(folder, "map_select_front.json", true), 0);
  cogs = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
                             textures->GetCompoundSprite(folder, "rotating_cog_layout.json", true), 0);
  boost::shared_ptr<CFont> menuFont = fonts->Get("main_menu_font");
  title = new CBuildingName(menuFont, sequencer, 0);
  title->SetPosition(MovedBy(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2), 0.0f, -114.0f));
  title->SetColour(CColour::kGreen, 0);
  title->HideLetters();
  moneyBar = CreateMoneyBar(this, systems->platform->hasShop, "MonkeyMoney", true);
  CreateMapThumbnails();
  homeButton = AddBackButton(this, "Home", true);
  float margin = 50;  // a local starts here and lives to the end; which one is not known
  selected = 0;
  previousButton = new CSpriteButton(touch, "PrevMission", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_blue_arrow"), false);
  previousButton->SetParent(list);
  previousButton->unknownec = true;
  previousButton->unknowned = true;
  previousButton->SetPosition(RoundHalfUp(Vec2(-CScreen::Instance()->fullWidth * 0.5 + 50, 0)));
  previousButton->AddAction(SButtonAction(15, 4, this));
  nextButton = new CSpriteButton(touch, "NextMission", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_blue_arrow"), false);
  nextButton->SetParent(list);
  nextButton->unknownec = true;
  nextButton->unknowned = true;
  nextButton->SetPosition(RoundHalfUp(Vec2(CScreen::Instance()->fullWidth * 0.5 - 50, 0)));
  nextButton->AddAction(SButtonAction(15, 4, this));
  nextButton->SetScaleX(-1);
  confirm = systems->files->Exists("Game.save", systems->files->policy);
}

void CSpecialMissionSelectionScreen::CreateMapThumbnails() {
  list = new CDynamicScroller((CGameSystemPointers *)&textures, Vec2((float)(CScreen::Instance()->GetWidth() / 2), CScreen::Instance()->GetHeight() / 2), Vec2((float)CScreen::Instance()->fullWidth, CScreen::Instance()->GetHeight() / 2));
  list->SetLimit(1, Vec2(0.5f, 0));
  list->snaps = true;
  list->AddDelegate(this);
  list->SetSpacing(Vec2(240, 0));
  list->unknown1f8 = true;
  boost::shared_ptr<CFont> textFont = fonts->Get("oetztype_20");
  boost::shared_ptr<CFont> rewardFont = fonts->Get("oetztype_22_grey_stroke");
  boost::shared_ptr<CFont> smallFont = fonts->Get("oetztype_24_black_stroke");
  for (unsigned i = 0; i < names.size(); i++) {
    CMissionInfoPanel *panel = new CMissionInfoPanel(systems, textFont, rewardFont, smallFont);
    panel->SetSpecial(names[i]);
    list->Add(panel);
  }
  if (select.name == "") {
    list->ScrollTo(0);
  } else {
    int at = IndexOf(names, select.name);
    if (at == -1) {
      NKAssertReporter::Instance()->Report("Game/Screens/Generic/Menu/SpecialMissionSelectionScreen.cpp", __PRETTY_FUNCTION__, 585,
                                           "Could not find special mission by name '%s' to jump to.", select.name.c_str());
    } else {
      list->ScrollTo(-at);
      if (select.won) {
        CMissionInfoPanel *panel = dynamic_cast<CMissionInfoPanel *>(list->GetItem(at));
        panel->HideOverlay();
        panel->delegate = this;
        overlay = true;
      }
    }
  }
  list->Update(STimeStep().seconds);
  pixels = list->pixels;
}

void CSpecialMissionSelectionScreen::vf18(const STimeStep &step) {
  if (overlay) return;
  if (previousButton) previousButton->UpdateTouches(step.seconds);
  if (nextButton) nextButton->UpdateTouches(step.seconds);
  CBloonsBaseScreen::vf18(step);
  homeButton->Update(step.seconds);
  homeButton->UpdateTouches(step.seconds);
  if (moneyBar) {
    moneyBar->Update(step.seconds);
    moneyBar->UpdateTouches(step.seconds);
  }
  if (state != 3 && list) {
    list->UpdateInput(step.seconds);
    if (touch->IsTouched(0, 8) && list->middle == selected) {
      float seconds = touch->GetTime(0, 3) - touch->GetTime(0, 0);
      float moved = touch->GetPosition(0, 3).x - touch->GetPosition(0, 0).x;
      float speed = moved / seconds;
      if (speed >= 500) {
        if (list->middle > 0) {
          moving = true;
          target = list->middle - 1;
        }
      } else if (speed <= -500) {
        if (list->middle < list->GetCount() - 1) {
          moving = true;
          target = list->middle + 1;
        }
      }
    }
    if (list->dragging)
      moving = false;
    else
      selected = list->middle;
  }
  lastStep = step;
  if (previousButton && touch->IsKey(0x105, 8)) {
    SButtonEvent event;
    OnButton(previousButton, event);
  }
  if (nextButton && touch->IsKey(0x106, 8)) {
    SButtonEvent event;
    OnButton(nextButton, event);
  }
  if (touch->IsKey(0x109, 8) || touch->IsKey(0x10b, 8)) OnTap(list, selected);
}

void CSpecialMissionSelectionScreen::Confirm() {
  SConfirmationScreenData data(this, loc->GetText(0x60, 0), loc->GetText(0x61, 0));
  Add(GetScreenForParadigm("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CSpecialMissionSelectionScreen::UpdateFixedStep(const float &dt) {
  if (!loaded) {
    if (!screens->Find("LoadingScreen")) {
      loaded = true;
      if (select.won) {
        int at = IndexOf(names, select.name);
        if (at != -1 && select.won) dynamic_cast<CMissionInfoPanel *>(list->GetItem(at))->PlayOverlay();
      }
    }
  }
  if (loaded && !overlay) ShowUnlocks();
  if (title->IsHidden()) title->Show();
  title->Update(dt);
  if (rear) rear->Update(dt);
  if (cogs) cogs->Update(dt);
  if (front) front->Update(dt);
  if (list) {
    if (moving) {
      ScrollToTarget(dt);
      pixels = list->pixels;
    } else {
      list->Update(dt);
      pixels = list->pixels;
    }
    if (cogs) {
      for (unsigned i = 0; i < cogs->sprites.size(); i++) {
        if (cogs->sprites[i]->kind == 2) {
          CSpriteTimeline *timeline = static_cast<CCompoundSprite *>(cogs->sprites[i])->timeline;
          timeline->SetTime(1 - fmodf(list->offset, 1), false);
        }
      }
    }
  }
  if (previousButton) previousButton->Update(dt);
  if (nextButton) nextButton->Update(dt);
  bool mouse = systems->touch->HasMouse();
  int count = list->GetCount();
  if (mouse) {
    if (previousButton) {
      previousButton->visible = mouse;
      Enable(previousButton, list->middle != 0);
    }
    if (nextButton) {
      nextButton->visible = mouse;
      int end = count - 1;
      bool last = list->middle == end;
      if (!nextButton->IsDisabled() && last) {
        nextButton->SetDisabled(true);
        nextButton->SetAlpha((unsigned char)125, 4);
      } else if (nextButton->IsDisabled() && !last) {
        nextButton->SetDisabled(false);
        nextButton->SetAlpha((unsigned char)255, 4);
      }
    }
  } else {
    if (previousButton) {
      previousButton->visible = mouse;
      Enable(previousButton, false);
    }
    if (nextButton) {
      nextButton->visible = mouse;
      Enable(nextButton, false);
    }
  }
}

// The "new mission" pop-up for each mission the player's rank has reached and that wasn't announced yet.
void CSpecialMissionSelectionScreen::ShowUnlocks() {
  if (screenCount) return;
  std::vector<SMapUnlock> maps;
  for (unsigned i = 0; i < names.size(); i++) {
    CMissionInfoPanel *panel = static_cast<CMissionInfoPanel *>(list->GetItem(i));
    if (systems->profile->rank >= panel->rank) {
      if (!systems->profile->HasViewedMapUnlock(panel->special)) {
        systems->profile->SetViewedMapUnlock(panel->special, true);
        systems->profile->SaveTo(files, true, true);
        SMapUnlockBundleData unused;
        SMapUnlock unlock;
        unlock.kind = 1;
        unlock.map = panel->special;
        maps.push_back(unlock);
      }
    }
  }
  if (!maps.empty()) {
    systems->profile->SaveTo(files, true, true);
    SMapUnlockBundleData bundle;
    bundle.maps = maps;
    Add(GetScreenForParadigm("MapUnlockPopupScreen", CScreen::Instance()->device, systems), &bundle, -1, 0);
  }
}

void CSpecialMissionSelectionScreen::ScrollToTarget(const float &dt) {
  float at = list->offset;
  float distance = list->GetItem(target)->offset;
  float to = at + (float)Clamp((double)(distance * -5.f * dt), -Abs(distance), Abs(distance));
  list->ScrollTo(to);
  list->snaps = false;
  list->Update(dt);
  list->snaps = true;
  if (list->middle == target) moving = false;
}

void CSpecialMissionSelectionScreen::Uninit() {
  CBaseScreen::Uninit();
  Delete(rear);
  Delete(front);
  Delete(cogs);
  Delete(list);
  Delete(title);
  Delete(previousButton);
  Delete(nextButton);
  if (moneyBar) {
    moneyBar->DeleteChildren();
    Delete(moneyBar);
  }
}

void CSpecialMissionSelectionScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  const std::string &name = button->name;
  if (previousButton == button || nextButton == button) {
    if (lastPress.unknown8 + 0.15f <= lastStep.unknown8) {
      int from = list->middle;
      if (moving) from = target;
      from += previousButton == button ? -1 : 1;
      int count = list->GetCount();
      lastPress = lastStep;
      from = std::max(from, 0);
      target = from < count ? from : count - 1;
      moving = true;
    }
  }
  if (name == "Home") {
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "Back") {
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "Prev") {
    if (list->middle != 0 && !moving) {
      moving = true;
      target = list->middle - 1;
    }
  } else if (name == "Next") {
    if (list->middle != list->GetCount() - 1 && !moving) {
      moving = true;
      target = list->middle + 1;
    }
  } else if (name == "MonkeyMoney" && systems->platform->hasShop) {
    ShowNotEnoughMoney(this, this, 0, true);
  } else if (name == "Tokens" && systems->platform->hasShop) {
    ShowNotEnoughTokens(this, this, 0);
  } else if (name == "ConfirmYes") {
    confirm = false;
    Play(pendingScroller, pendingItem, pendingPanel);
  } else if (name == "ConfirmNo") {
  }
}

void CSpecialMissionSelectionScreen::Play(CDynamicScroller *scroller, int item, CMissionInfoPanel *panel) {
  if (!scroller || item == -1 || !panel) return;
  SGameScreenPacket *packet = panel->CreatePacket();
  STransitionScreenData data;
  data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
  data.data = packet;
  data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
  screens->Add(new CTransitionScreen(systems), &data, -1, 0);
}

void CSpecialMissionSelectionScreen::vf10() {
  CBloonsBaseScreen::vf10();
  if (screenCount) return;
  if (screens->FindBelow("LoadingScreen")) return;
  SButtonEvent event;
  OnButton(homeButton, event);
}

void CSpecialMissionSelectionScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item < 0 || !list) return;
  CMissionInfoPanel *panel = dynamic_cast<CMissionInfoPanel *>(list->GetItem(item));
  title->SetName(panel->title.c_str());
  title->SetColour(CColour::kGreen, 0);
  title->Show();
}

void CSpecialMissionSelectionScreen::OnTap(CDynamicScroller *scroller, int item) {
  if (item < 0 || moving || !list || list->middle != item || list->animating) return;
  CMissionInfoPanel *panel = dynamic_cast<CMissionInfoPanel *>(list->GetItem(item));
  if (!systems->debug->GetValue("missionsIgnoreLevel") && !systems->profile->allUnlocked && panel->rank > systems->profile->rank) return;
  if (confirm) {
    pendingScroller = scroller;
    pendingItem = item;
    pendingPanel = panel;
    Confirm();
    return;
  }
  Play(scroller, item, panel);
}

void CSpecialMissionSelectionScreen::OnOverlayPlayed(CMissionInfoPanel *panel) { overlay = false; }

void CSpecialMissionSelectionScreen::On(CMonkeyMoneyUpdated *event, bool *stop) {
  if (GetShared178() && moneyBar) moneyBar->SetText("$" + FormatNumber(systems->profile->monkeyMoney, loc->GetText(2, 0)));
}
void CSpecialMissionSelectionScreen::On(CTokensUpdated *event, bool *stop) {}

void CSpecialMissionSelectionScreen::vf11() {
  if (previousButton) previousButton->SetPosition(RoundHalfUp(Vec2(-CScreen::Instance()->fullWidth * 0.5 + 50, 0)));
  if (nextButton) nextButton->SetPosition(RoundHalfUp(Vec2(CScreen::Instance()->fullWidth * 0.5 - 50, 0)));
  list->SetWidth(CScreen::Instance()->fullWidth);
  if (moneyBar) moneyBar->PlaceInCorner();
  CBloonsBaseScreen::vf11();
}
