// The menu of the random missions: three cards, the one in the middle can be played. PickNext decides which mission comes next,
// so a debug build that offers any mission changes that.
// Init: same calls and landing pads, 76 bytes short. The original keeps the Random button's pointer on the stack, so three
// clean-up tails aren't merged; the source form that does this isn't found.
// On(CMonkeyMoneyUpdated): 4 bytes short, the same unsolved shape as CTrackSelectionScreen 0x6f44b0.
// NEAR 0x68cdb0 _ZN23CMissionSelectionScreen4InitEP11IScreenData
// NEAR 0x69096c _ZN23CMissionSelectionScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x68c8a8 _ZN23CMissionSelectionScreenC2EP19CGameSystemPointers
// MATCH 0x68c9f8 _ZN23CMissionSelectionScreenD2Ev
// MATCH 0x68cc24 _ZThn400_N23CMissionSelectionScreenD1Ev
// MATCH 0x68cc2c _ZThn520_N23CMissionSelectionScreenD1Ev
// MATCH 0x68cc34 _ZThn536_N23CMissionSelectionScreenD1Ev
// MATCH 0x68cc3c _ZN23CMissionSelectionScreenD0Ev
// MATCH 0x68cc54 _ZThn400_N23CMissionSelectionScreenD0Ev
// MATCH 0x68cc70 _ZThn520_N23CMissionSelectionScreenD0Ev
// MATCH 0x68cc8c _ZThn536_N23CMissionSelectionScreenD0Ev
// MATCH 0x68cca8 _ZN23CMissionSelectionScreen4vf19Ev
// MATCH 0x68eb24 _ZN23CMissionSelectionScreen10CreateListEv
// MATCH 0x68ee78 _ZN23CMissionSelectionScreen4vf18ERK9STimeStep
// MATCH 0x68ef78 _ZN23CMissionSelectionScreen15UpdateFixedStepERKf
// MATCH 0x68f20c _ZN23CMissionSelectionScreen10ShowUnlockEv
// MATCH 0x68f4ac _ZN23CMissionSelectionScreen14ScrollToTargetERKf
// MATCH 0x68f58c _ZN23CMissionSelectionScreen6UninitEv
// MATCH 0x68f678 _ZN23CMissionSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x68fd7c _ZN23CMissionSelectionScreen8PickNextEv
// MATCH 0x690208 _ZN23CMissionSelectionScreen5ResetEv
// MATCH 0x6903bc _ZThn400_N23CMissionSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6903c4 _ZN23CMissionSelectionScreen4vf10Ev
// MATCH 0x690484 _ZN20SMapUnlockBundleDataD2Ev
// MATCH 0x690508 _ZNSt6__ndk16vectorI10SMapUnlockNS_9allocatorIS1_EEED2Ev
// MATCH 0x690580 _ZN23CMissionSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x690750 _ZThn392_N23CMissionSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x690758 _ZN23CMissionSelectionScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6908c0 _ZThn392_N23CMissionSelectionScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6908c8 _ZN23CMissionSelectionScreen15OnOverlayPlayedEP17CMissionInfoPanel
// MATCH 0x690914 _ZThn512_N23CMissionSelectionScreen15OnOverlayPlayedEP17CMissionInfoPanel
// MATCH 0x690b9c _ZThn520_N23CMissionSelectionScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x690ba4 _ZN23CMissionSelectionScreen2OnEP14CTokensUpdatedPb
// MATCH 0x690ba8 _ZThn536_N23CMissionSelectionScreen2OnEP14CTokensUpdatedPb
// MATCH 0x690bac _ZN23CMissionSelectionScreen4vf11Ev
// MATCH 0x690bcc _ZN20SMapUnlockBundleDataD0Ev
// MATCH 0x690c40 _ZNSt6__ndk16vectorI10SMapUnlockNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x690dd0 _ZNSt6__ndk114__split_bufferI10SMapUnlockRNS_9allocatorIS1_EEED2Ev
// MATCH 0x690e34 _ZNSt6__ndk16vectorI10SMapUnlockNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0x600694 _ZN18CMissionSelectDataD0Ev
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

class CMissionSelectionScreen : public CBloonsBaseScreen,
                                public CDynamicScrollerDelegate,
                                public IButtonDelegate,
                                public IMissionInfoPanelListener,
                                public CObserver<CMonkeyMoneyUpdated>,
                                public CObserver<CTokensUpdated> {
public:
  CMissionSelectionScreen(CGameSystemPointers *systems);  // 0x68c8a8
  virtual ~CMissionSelectionScreen();              // 0x68c9f8
  virtual void Init(IScreenData *data);            // 0x68cdb0
  virtual void Uninit();                           // 0x68f58c
  virtual void vf10();                             // 0x6903c4, the back key
  virtual void vf11();                             // 0x690bac
  virtual void UpdateFixedStep(const float &dt);   // 0x68ef78
  virtual void vf18(const STimeStep &step);        // 0x68ee78
  virtual void vf19();                             // 0x68cca8, draws
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x68f678
  virtual void OnMiddle(CDynamicScroller *scroller, int item);  // 0x690580
  virtual void OnTap(CDynamicScroller *scroller, int item);     // 0x690758
  virtual void OnOverlayPlayed(CMissionInfoPanel *panel);       // 0x6908c8
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);      // 0x69096c
  virtual void On(CTokensUpdated *event, bool *stop);           // 0x690ba4

  void CreateList();                               // 0x68eb24, the names from here on are ours
  void ShowUnlock();                               // 0x68f20c
  void ScrollToTarget(const float &dt);            // 0x68f4ac
  void PickNext();                                 // 0x68fd7c
  void Reset();                                    // 0x690208

  CMissionSelectData select;                       // +0x228, what the game handed back
  CCompoundSprite *rear, *front, *cogs;            // +0x238
  void *unknown250;
  CDynamicScroller *list;                          // +0x258
  CBuildingName *title;                            // +0x260
  CTextObject *count;                              // +0x268, "n of 250"
  CTextObject *empty;                              // +0x270, shown when no mission is left
  bool moving;                                     // +0x278, the list goes to `target` by itself
  int target;                                      // +0x27c
  bool overlay;                                    // +0x280, the "completed" stamp of the mission just won is playing
  bool loaded;                                     // +0x281, the loading screen is gone
  std::vector<int> pool;                           // +0x288, missions not played yet
  CSpriteButtonExtra *moneyBar;                    // +0x2a0
  CSpriteButton *homeButton;                       // +0x2a8
  CMainButton *randomButton, *resetButton;         // +0x2b0
  boost::shared_ptr<CFont> textFont, rewardFont, smallFont;  // +0x2c0
  void *unknown2f0, *unknown2f8;
  int spin;                                        // +0x300, transition that turns the icon of the Random button
};

static inline Vec2 MovedBy(Vec2 a, float x, float y) { return Vec2(a.x + x, a.y + y); }
static inline Vec2 FromBottom(const int &w, const int &h, int up) { return Vec2((float)(w / 2), (float)(h - up)); }
static inline Vec2 Fraction(const float &w, const float &h, float x, float y) { return Vec2(w * x, h * y); }
static inline Vec2 ScreenSize() { return Vec2(CScreen::Instance()->GetWidth(), CScreen::Instance()->GetHeight()); }
static inline Vec2 Half(const int &w, const int &h) { return Vec2(w * 0.5f, h * 0.5f); }
template <class T> static void Delete(T *&p) {
  if (p) {
    delete p;
    p = 0;
  }
}

CMissionSelectionScreen::CMissionSelectionScreen(CGameSystemPointers *systems)
    : CBloonsBaseScreen("MissionSelectionScreen", systems), rear(0), front(0), cogs(0), unknown250(0), list(0), title(0), count(0),
      empty(0), moving(false), target(0), overlay(false), loaded(false), moneyBar(0), homeButton(0), randomButton(0), resetButton(0),
      unknown2f0(0), unknown2f8(0) {}

CMissionSelectionScreen::~CMissionSelectionScreen() {}

void CMissionSelectionScreen::vf19() {
  if (rear) rear->Draw(1);
  if (cogs) cogs->Draw(1);
  if (list) list->Draw(1);
  if (front) front->Draw(1);
  if (count) count->Draw(1);
  if (empty) empty->Draw(1);
  if (title) title->Draw(1);
  if (moneyBar) moneyBar->Draw(1);
  homeButton->Draw(1);
  randomButton->Draw(1);
  resetButton->Draw(1);
}

void CMissionSelectionScreen::Init(IScreenData *data) {
  CBloonsBaseScreen::Init(data);
  CObserver<CMonkeyMoneyUpdated>::Observe(systems->events);
  CObserver<CTokensUpdated>::Observe(systems->events);
  boost::shared_ptr<CFont> menuFont = fonts->Get("main_menu_font");
  boost::shared_ptr<CFont> font36 = fonts->Get("oetztype_36");
  boost::shared_ptr<CFont> font24 = fonts->Get("oetztype_24_black_stroke");
  boost::shared_ptr<CFont> emptyFont = fonts->Get("oetztype_36");
  textFont = fonts->Get("oetztype_20");
  rewardFont = fonts->Get("oetztype_22_grey_stroke");
  smallFont = fonts->Get("oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "cog_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select_walls");
  StartUsingAsset(CAssetBag::TEXTURE, "mission_select");
  StartUsingAsset(CAssetBag::TEXTURE, "mission_select_panels");
  StartUsingAsset(CAssetBag::TEXTURE, "quest_icons");
  StartUsingAsset(CAssetBag::TEXTURE, "random_mission_map_thumbs");
  StartUsingAsset(CAssetBag::FONT, "main_menu_font");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_20");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_grey_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  select = CMissionSelectData();
  if (data) {
    select = *static_cast<CMissionSelectData *>(data);
    delete data;
  }
  const std::string folder = "Assets/JSON/UILayout/";
  rear = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
                             textures->GetCompoundSprite(folder, "map_select_rear.json", true), 0);
  front = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
                              textures->GetCompoundSprite(folder, "map_select_front.json", true), 0);
  cogs = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
                             textures->GetCompoundSprite(folder, "rotating_cog_layout.json", true), 0);
  int centre = CScreen::Instance()->GetWidth() / 2;
  int bottom = CScreen::Instance()->GetHeight();
  float randomX = CScreen::Instance()->GetWidth() * 0.875f;
  float randomY = CScreen::Instance()->GetHeight() * 0.5f;
  float margin = 35;
  title = new CBuildingName(menuFont, sequencer, 0);
  title->SetPosition(MovedBy(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2), 0.0f, -114.0f));
  title->SetColour(CColour::kGreen, 0);
  title->Hide();
  count = new CTextObject(Vec2(0, 0), font36,
                          StringHelper::Format(std::string(systems->loc->GetText(0xe0, 0).c_str()), systems->profile->CountQuestsSeen(), 250u));
  count->SetColour(CColour::kText, 0);
  count->SetPosition(Vec2((float)centre, (float)(bottom - 30)));
  moneyBar = CreateMoneyBar(this, systems->platform->hasShop, "MonkeyMoney", true);
  CreateList();
  homeButton = AddBackButton(this, "Home", true);
  CMainButton::SStyle style;
  style.sheet = "mission_select";
  style.iconSheet = "newshared";
  style.font = font24;
  style.colour = CColour::kWhite;
  style.textAt = Vec2(0, 35);
  randomButton = new CMainButton(touch, this, "Random", std::string(systems->loc->GetText(0xdc, 0).c_str()),
                                 textures->GetSpriteInfoPtr("newshared", "newshared_button"),
                                 textures->GetSpriteInfoPtr(style.sheet, "new_mission_btn"), style);
  randomButton->SetPosition(Vec2(randomX, randomY));
  spin = sequencer->Create(0, 360, 0.5f, 10, 0, true);
  sequencer->Pause(spin);
  style.sheet = "newshared";
  style.iconSheet = "newshared";
  resetButton = new CMainButton(touch, this, "Reset", "", textures->GetSpriteInfoPtr(style.sheet, "newshared_reset"), 0, style);
  resetButton->SetPosition(Vec2(35, CScreen::Instance()->GetHeight() - margin));
  empty = new CTextObject(Vec2(0, 0), emptyFont, "");
  empty->SetPosition(Vec2(CScreen::Instance()->GetWidth(), CScreen::Instance()->GetHeight()) / 2.0f);
  empty->visible = false;
  if (list->GetCount() == 0) {
    randomButton->SetDisabled(true);
    unsigned seen = systems->profile->CountQuestsSeen();
    empty->SetText(seen >= 250 ? systems->loc->GetText(0xde, 0) : systems->loc->GetText(0xdf, 0));
    empty->visible = true;
  }
}

void CMissionSelectionScreen::CreateList() {
  list = new CDynamicScroller((CGameSystemPointers *)&textures, Vec2(CScreen::Instance()->GetWidth(), CScreen::Instance()->GetHeight()) * 0.5f,
                              Vec2(CScreen::Instance()->GetWidth(), CScreen::Instance()->GetHeight() / 2));
  list->SetLimit(1, Vec2(0.5f, 0));
  list->snaps = true;
  list->AddDelegate(this);
  list->SetSpacing(Vec2(240, 0));
  list->unknown1f8 = true;
  list->SetCanScroll(false);
  int quest = select.quest;
  PickNext();
  if (quest != -1) {
    CMissionInfoPanel *panel = new CMissionInfoPanel(systems, textFont, rewardFont, smallFont);
    panel->SetRandom(select.quest);
    panel->HideOverlay();
    list->Add(panel);
    if (select.won) {
      panel->delegate = this;
      overlay = true;
    }
  } else {
    PickNext();
  }
  PickNext();
  list->ScrollTo(-1);
  list->Update(STimeStep().seconds);
}

void CMissionSelectionScreen::vf18(const STimeStep &step) {
  if (overlay) return;
  CBloonsBaseScreen::vf18(step);
  homeButton->Update(step.seconds);
  homeButton->UpdateTouches(step.seconds);
  randomButton->Update(step.seconds);
  randomButton->UpdateTouches(step.seconds);
  moneyBar->Update(step.seconds);
  moneyBar->UpdateTouches(step.seconds);
  resetButton->Update(step.seconds);
  resetButton->UpdateTouches(step.seconds);
  if (state != 3 && list) list->UpdateInput(step.seconds);
}

void CMissionSelectionScreen::UpdateFixedStep(const float &dt) {
  if (!loaded) {
    if (!screens->Find("LoadingScreen")) {
      loaded = true;
      if (select.won) dynamic_cast<CMissionInfoPanel *>(list->GetItem(list->middle))->PlayOverlay();
    }
  }
  if (loaded && !overlay) ShowUnlock();
  randomButton->icon->SetAngle(sequencer->Value(spin));
  if (sequencer->State(spin) == 2) {
    sequencer->Restart(spin);
    sequencer->Pause(spin);
  }
  title->Update(dt);
  if (rear) rear->Update(dt);
  if (cogs) cogs->Update(dt);
  if (front) front->Update(dt);
  if (list) {
    if (moving)
      ScrollToTarget(dt);
    else if (list->GetCount() > 0)
      list->Update(dt);
    if (cogs) {
      for (unsigned i = 0; i < cogs->sprites.size(); i++) {
        if (cogs->sprites[i]->kind == 2) {
          CSpriteTimeline *timeline = static_cast<CCompoundSprite *>(cogs->sprites[i])->timeline;
          timeline->SetTime(1 - fmodf(list->offset, 1), false);
        }
      }
    }
  }
}

void CMissionSelectionScreen::ShowUnlock() {
  if (screenCount) return;
  if (systems->profile->HasViewedMapUnlock("RandomMission")) return;
  systems->profile->SetViewedMapUnlock("RandomMission", true);
  systems->profile->SaveTo(files, true, true);
  SMapUnlock unlock;
  unlock.kind = 2;
  std::vector<SMapUnlock> maps;
  maps.push_back(unlock);
  SMapUnlockBundleData bundle;
  bundle.maps = maps;
  Add(GetScreenForParadigm("MapUnlockPopupScreen", CScreen::Instance()->device, systems), &bundle, -1, 0);
}

void CMissionSelectionScreen::ScrollToTarget(const float &dt) {
  float at = list->offset;
  float distance = list->GetItem(target)->offset;
  float to = at + (float)Clamp((double)(distance * -5.f * dt), -Abs(distance), Abs(distance));
  list->ScrollTo(to);
  list->snaps = false;
  list->Update(dt);
  list->snaps = true;
  if (list->middle == target) moving = false;
}

void CMissionSelectionScreen::Uninit() {
  CBaseScreen::Uninit();
  Delete(rear);
  Delete(front);
  Delete(cogs);
  Delete(list);
  Delete(title);
  moneyBar->DeleteChildren();
  Delete(moneyBar);
  resetButton->DeleteChildren();
  Delete(resetButton);
  sequencer->DeleteTransition(spin);
}

void CMissionSelectionScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  const std::string &name = button->name;
  if (name == "Home") {
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "Back") {
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "Random") {
    if (list->middle == list->GetCount() - 1 || moving) return;
    list->Delete(0);
    list->ScrollTo(0);
    PickNext();
    moving = true;
    target = list->middle + 1;
    sequencer->Resume(spin);
  } else if (name == "Reset") {
    SConfirmationScreenData data(this, systems->loc->GetText(0x84, 0), systems->loc->GetText(0x85, 0));
    Add(GetScreenForParadigm("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
  } else if (name == "ConfirmYes") {
    Reset();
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
  }
}

void CMissionSelectionScreen::PickNext() {
  unsigned limit = 500 - systems->profile->CountQuestsSeen() * 2;
  unsigned tries = 0;
  CMissionInfoPanel *panel;
  for (;;) {
    if (pool.size() == 0) {
      for (int i = 0; i < 250; i++)
        if (!systems->profile->HasQuestSeen(i)) pool.push_back(i);
    }
    if (pool.size() == 0 || tries > limit) return;
    unsigned at = rand() % pool.size();
    panel = new CMissionInfoPanel(systems, textFont, rewardFont, smallFont);
    panel->SetRandom(pool[at]);
    pool.erase(pool.begin() + at);
    if ((systems->debug->GetValue("missionsIgnoreLevel") || systems->profile->rank >= panel->rank) && !panel->unavailable) break;
    tries++;
    delete panel;
  }
  list->Add(panel);
  panel->delegate = this;
  list->Update(STimeStep().seconds);
}

void CMissionSelectionScreen::Reset() {
  systems->profile->ClearQuestsSeen();
  systems->profile->SaveTo(files, true, true);
  count->SetText(StringHelper::Format(systems->loc->GetText(0xe0, 0), systems->profile->CountQuestsSeen(), 250u));
  count->SetColour(CColour::kText, 0);
  if (list->GetCount() == 0) {
    PickNext();
    PickNext();
    PickNext();
    list->ScrollTo(-1);
    list->Update(STimeStep().seconds);
    empty->visible = false;
    randomButton->SetDisabled(false);
  }
}

void CMissionSelectionScreen::vf10() {
  CBloonsBaseScreen::vf10();
  if (screenCount) return;
  if (screens->FindBelow("LoadingScreen")) return;
  SButtonEvent event;
  OnButton(homeButton, event);
}

void CMissionSelectionScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item < 0 || !list) return;
  CMissionInfoPanel *panel = dynamic_cast<CMissionInfoPanel *>(list->GetItem(item));
  title->SetName(panel->title.c_str());
  float scale = 1;
  title->SetScale(scale, scale);
  title->SetColour(CColour::kGreen, 0);
  title->Layout();
  int room = CScreen::Instance()->GetWidth() - 90;
  float width = title->GetScaledWidth();
  CBuildingName *name = title;  // read once in the game too
  if (width > room) scale = room / name->GetScaledWidth();
  name->SetScale(scale, scale);
  title->Show();
}

void CMissionSelectionScreen::OnTap(CDynamicScroller *scroller, int item) {
  if (item != 1 || moving || !list) return;
  CMissionInfoPanel *panel = dynamic_cast<CMissionInfoPanel *>(list->GetItem(1));
  SGameScreenPacket *packet = panel->CreatePacket();
  STransitionScreenData data;
  data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
  data.data = packet;
  data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
  screens->Add(new CTransitionScreen(systems), &data, -1, 0);
}

void CMissionSelectionScreen::OnOverlayPlayed(CMissionInfoPanel *panel) {
  list->Delete(0);
  list->ScrollTo(0);
  PickNext();
  moving = true;
  target = list->middle + 1;
  overlay = false;
}

void CMissionSelectionScreen::On(CMonkeyMoneyUpdated *event, bool *stop) {
  if (GetShared178() && moneyBar) moneyBar->SetText("$" + FormatNumber(systems->profile->monkeyMoney, loc->GetText(2, 0)));
}
void CMissionSelectionScreen::On(CTokensUpdated *event, bool *stop) {}

void CMissionSelectionScreen::vf11() {
  if (moneyBar) moneyBar->PlaceInCorner();
  CBloonsBaseScreen::vf11();
}
