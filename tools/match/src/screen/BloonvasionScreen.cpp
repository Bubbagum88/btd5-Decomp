// The Bloonvasion event's screen (CBloonvasionScreen, its name is in the binary; member names are ours).
// NEAR 0x605fb4 _ZN18CBloonvasionScreen3vf2Ev
// NEAR 0x608478 _ZN18CBloonvasionScreen13UpdateButtonsEv
// NEAR 0x6093d4 _ZN18CBloonvasionScreen4PlayEv
// NEAR 0x607458 _ZN18CBloonvasionScreen11FillRewardsEP23CBasePositionableObject
// Init (0x6061ac), AddRewardIcons (0x608680) and the functions that fill the screen aren't written yet.
// NEAR  0x605cd0 _ZN18CBloonvasionScreenC2EP19CGameSystemPointers
// MATCH 0x605e6c _ZN18CBloonvasionScreenD2Ev
// MATCH 0x605f30 _ZThn392_N18CBloonvasionScreenD1Ev
// MATCH 0x605f38 _ZThn1024_N18CBloonvasionScreenD1Ev
// MATCH 0x605f40 _ZThn1040_N18CBloonvasionScreenD1Ev
// MATCH 0x605f48 _ZN18CBloonvasionScreenD0Ev
// MATCH 0x605f60 _ZThn392_N18CBloonvasionScreenD0Ev
// MATCH 0x605f7c _ZThn1024_N18CBloonvasionScreenD0Ev
// MATCH 0x605f98 _ZThn1040_N18CBloonvasionScreenD0Ev
// NEAR  0x6061ac _ZN18CBloonvasionScreen4InitEP11IScreenData
// NEAR  0x606d08 _ZN18CBloonvasionScreen7FillDayEP23CBasePositionableObject
// MATCH 0x60805c _ZN18CBloonvasionScreen11UpdateTimesEv
// MATCH 0x608678 _ZN18CBloonvasionScreen6UninitEv
// MATCH 0x60867c _ZN18CBloonvasionScreen3vf5Ev
// NEAR  0x608680 _ZN18CBloonvasionScreen14AddRewardIconsERK15CGameRewardDataP23CBasePositionableObject
// MATCH 0x609018 _ZN5boost15optional_detail13optional_baseINSt6__ndk16vectorINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEENS7_IS9_EEEEED2Ev
// NEAR  0x60908c _ZN18CBloonvasionScreen8MakeItemENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_fi12SFloatColourS6_ib
// MATCH 0x609324 _ZN18CBloonvasionScreen4vf10Ev
// MATCH 0x609338 _ZN18CBloonvasionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x60995c _ZThn392_N18CBloonvasionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x609964 _ZN18CBloonvasionScreen4vf18ERK9STimeStep
// MATCH 0x609968 _ZN18CBloonvasionScreen15UpdateFixedStepERKf
// MATCH 0x609a50 _ZN16SAlertScreenDataD2Ev
// MATCH 0x609f50 _ZN18CBloonvasionScreen2OnEP29CBloonvasionEventChangedEventPb
// MATCH 0x609f80 _ZThn1024_N18CBloonvasionScreen2OnEP29CBloonvasionEventChangedEventPb
// MATCH 0x609fc0 _ZN18CBloonvasionScreen2OnEP27CBloonvasionDayChangedEventPb
// MATCH 0x609ff0 _ZThn1040_N18CBloonvasionScreen2OnEP27CBloonvasionDayChangedEventPb
// MATCH 0x60a030 _ZN9CObserverI29CBloonvasionEventChangedEventE7ReceiveEP6IEventPb
// MATCH 0x60a070 _ZN9CObserverI29CBloonvasionEventChangedEventE11ManagerGoneEv
// MATCH 0x60a078 _ZN9CObserverI29CBloonvasionEventChangedEventE2OnEPS0_
// MATCH 0x60a07c _ZN9CObserverI27CBloonvasionDayChangedEventE7ReceiveEP6IEventPb
// MATCH 0x60a0bc _ZN9CObserverI27CBloonvasionDayChangedEventE11ManagerGoneEv
// MATCH 0x60a0c4 _ZN9CObserverI27CBloonvasionDayChangedEventE2OnEPS0_
// MATCH 0x60a0c8 _ZN16SAlertScreenDataD0Ev
// MATCH 0x60a134 _ZN9CObserverI29CBloonvasionEventChangedEventED2Ev
// MATCH 0x60a170 _ZN9CObserverI29CBloonvasionEventChangedEventED0Ev
// MATCH 0x60a1ac _ZN9CObserverI29CBloonvasionEventChangedEventE2OnEPS0_Pb
// MATCH 0x60a1b8 _ZN9CObserverI27CBloonvasionDayChangedEventED2Ev
// MATCH 0x60a1f4 _ZN9CObserverI27CBloonvasionDayChangedEventED0Ev
// MATCH 0x60a230 _ZN9CObserverI27CBloonvasionDayChangedEventE2OnEPS0_Pb
// MATCH 0x60a23c _ZNSt6__ndk16__treeINS_12__value_typeImNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEENS_19__map_value_compareImS8_NS_4lessImEELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "analytics.h"
#include "track_selection.h"

class GameTime;
enum TRANSITION_TYPE { kTransitionLinear };
class CTransitionHelper {
public:
  CTransitionHelper(CTransitions *transitions, const std::string &name, CEventManager *events);  // 0x85e308
  ~CTransitionHelper();                            // 0x85e3d0
  void Process(const GameTime &time);              // 0x85f128
  void Remove(int group);                          // 0x85ea14
  int AddSpriteAlpha(int group, CSprite *sprite, float seconds, float delay, bool withChildren, TRANSITION_TYPE curve,
                     bool setAtStart);             // 0x85eb88
  void AddScale(int group, CBasePositionableObject *object, float seconds, float delay, Vec2 first, Vec2 last,
                TRANSITION_TYPE curve, bool setAtStart);  // 0x85ec1c
  void AddShow(int group, CBasePositionableObject *object, float delay);  // 0x85ecbc
  void Start(int group, float speed, bool unused);  // 0x85ed44
  int NewGroup() {
    lastGroup = lastGroup < 0 ? 10000 : lastGroup + 1;
    return lastGroup;
  }
  char pad0[0x28];
  int lastGroup;                                   // +0x28
  char pad2c[0x60 - 0x2c];
};
// What of the profile the screen reads and writes.
struct SBloonvasionProgress {
  char pad0[0x5b4];
  int shownPrize;                                  // +0x5b4
  int unused5b8;
  int round;                                       // +0x5bc
};

// Names of the fonts the screen loads.
extern __attribute__((visibility("hidden"))) const std::string kBloonvasionFont1, kBloonvasionFont2, kBloonvasionFont3;  // 0xbc2360, 0xbc2378, 0xbc2390
extern __attribute__((visibility("hidden"))) const std::string kBloonvasionFont4, kBloonvasionFont5, kBloonvasionFont6;  // 0xbc23b0, 0xbc23d0, 0xbc23f0
extern __attribute__((visibility("hidden"))) const std::string kBloonvasionFont0;  // 0xbc2020

CBloonvasionScreen::CBloonvasionScreen(CGameSystemPointers *s)
    : CPopupScreenBase("CBloonvasionScreen", s), manager(s->bloonvasion), profile(s->profile), day(NULL), rewards(NULL),
      clock(NULL), labelPlay(NULL), labelLeft(NULL), labelToday(NULL), clockEnd(0), unknown484(-1), unknown488(-1) {
  flags |= 8;
  unknown1fc = true;
  unknown1fd = true;
  helper = new CTransitionHelper(s->sequencer, "CBloonvasionScreen", NULL);
}

CBloonvasionScreen::~CBloonvasionScreen() {
  if (helper) {
    delete helper;
    helper = NULL;
  }
}

void CBloonvasionScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  CBasePositionableObject *panel = new CBasePositionableObject;
  AddOnTop(panel, 0, true, true);
  AddCloseButton(1, "");
  CCompoundSprite *back = new CCompoundSprite(
      Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "panel_back_gold.json", true), 0);
  back->SetParent(panel);

  boost::shared_ptr<CFont> titleFont = fonts->Get(kBloonvasionFont1);
  CTextObject *title = new CTextObject(Vec2(0, -135), titleFont, loc->GetText(2991, NULL));
  title->SetScale(1.2f, 1.2f);
  title->SetColour(CColour(255, 179, 1, 255), 0);
  title->SetParent(panel);
  CSprite *left = new CSprite(Vec2(-110, title->GetOwnY() - 5),
                              textures->GetSpriteInfoPtr("newshared", "bloonvasion_icon"), false);
  left->SetScale(0.9f, 0.9f);
  left->SetAnchor(2, 0);
  left->SetParent(panel);
  CSprite *right = new CSprite(Vec2(110, title->GetOwnY() - 5),
                               textures->GetSpriteInfoPtr("newshared", "bloonvasion_icon"), false);
  right->SetScale(0.9f, 0.9f);
  right->SetAnchor(1, 0);
  right->SetParent(panel);

  boost::shared_ptr<CFont> smallFont = fonts->Get(kBloonvasionFont4);
  labelLeft = new CTextObject(Vec2(0, -120), smallFont, "");
  labelLeft->SetParent(panel);
  clock = reinterpret_cast<SBloonvasionClock *>(new CCompoundSprite(
      Vec2(-37, 0),
      textures->GetCompoundSprite("Assets/JSON/UILayout/Bloonvasion/", "bloonvasion_progress.json", true), 0));
  reinterpret_cast<CCompoundSprite *>(clock)->SetParent(panel);
  labelToday = new CTextObject(Vec2(reinterpret_cast<CCompoundSprite *>(clock)->GetOwnPosition().x, 98), smallFont, "");
  labelToday->SetParent(panel);

  CSpriteButton *play = new CSpriteButton(touch, "play", Vec2(0, 135),
                                          textures->GetSpriteInfoPtr("map_select", "gold_title_bar"), true);
  play->AddAction(SButtonAction(15, 8, this));
  AddOnTop(play, 0, true, true);

  boost::shared_ptr<CFont> playFont = fonts->Get(kBloonvasionFont2);
  labelPlay = new CTextObject(Vec2(0, -3), playFont, "");
  labelPlay->SetColour(CColour::kText, 0);
  labelPlay->SetParent(play);

  day = new CBasePositionableObject;
  day->SetX(-37);
  day->SetParent(panel);
  rewards = new CBasePositionableObject;
  rewards->SetX(145);
  rewards->SetParent(panel);
  Refresh();

  CObserver<CBloonvasionEventChangedEvent>::Observe(systems->events);
  CObserver<CBloonvasionDayChangedEvent>::Observe(systems->events);
}

class CMultipliers {
public:
  static CMultipliers *Get();                      // 0x435530
  float Find(int kind);                            // 0x43594c
};
class CRewardItem : public CBasePositionableObject {  // a picture with a number
public:
  CRewardItem(CGameSystemPointers *systems, CSprite *picture, boost::shared_ptr<CFont> font, SFloatColour colour,
              int count, const std::string &format, void *unknown, int place, bool unknown2);  // 0x5107d4
  int padc8[(0x120 - 0xc8) / 4];
};
static inline SFloatColour ToFloat(const CColour &c) {
  SFloatColour f = {c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f};
  return f;
}

void CBloonvasionScreen::vf2() {
  CPopupScreenBase::vf2();
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont1);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont2);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont3);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont4);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont5);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont6);
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "prize_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "quest_icons");
}

void CBloonvasionScreen::vf10() {
  if (popupState == 2) ClosePopup();
}

void CBloonvasionScreen::UpdateFixedStep(const float &dt) {
  static float seconds;  // since the times were written
  CPopupScreenBase::UpdateFixedStep(dt);
  helper->Process(reinterpret_cast<const GameTime &>(dt));
  manager->Update(dt);
  seconds += dt;
  if (seconds > 1) {
    seconds = 0;
    UpdateTimes();
  }
  if (popupState == 2) {
    CSpriteTimeline *animation = clock->animation;
    if (clockEnd > animation->time && !animation->IsPlaying()) {
      animation->Play(false);
      clock->animation->LoopChildren(true);
    }
    if (clock->animation->time >= clockEnd) clock->animation->StopAll();
    if (!manager->isRunning) ClosePopup();
  }
}

void CBloonvasionScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) ClosePopup();
  if (button->name == "play" && manager->GetSecondsToNextTry() <= 0) {
    systems->bloonvasion->CacheCurrentPrizes();
    Play();
  }
}

void CBloonvasionScreen::On(CBloonvasionEventChangedEvent *event, bool *stop) { Refresh(); }

void CBloonvasionScreen::On(CBloonvasionDayChangedEvent *event, bool *stop) { Refresh(); }

void CBloonvasionScreen::UpdateTimes() {
  labelLeft->SetText(StringHelper::Format(loc->GetText(3014, 0), manager->GetTimeLeftText().c_str()));
  if (manager->GetSecondsLeft() == manager->GetSecondsLeftToday()) {
    labelToday->visible = false;
  } else {
    labelToday->visible = true;
    labelToday->SetText(StringHelper::Format(loc->GetText(2994, 0), manager->GetTimeLeftTodayText().c_str()));
  }
  if (manager->GetSecondsToNextTry() > 0) {
    labelPlay->SetScale(0.7f, 0.7f);
    labelPlay->SetText(StringHelper::Format(loc->GetText(2997, 0), manager->GetTimeToNextTryText().c_str()));
  } else {
    labelPlay->SetScale(1, 1);
    labelPlay->SetText(loc->GetText(61, 0));
  }
}

void CBloonvasionScreen::UpdateButtons() {
  clock->animation->SetTime(0, true);
  clock->animation->StopAll();
  SBloonvasionProgress *progress = reinterpret_cast<SBloonvasionProgress *>(profile);
  int shown = progress->shownPrize;
  int prize = manager->GetDay(progress->round);
  float step = clock->animation->length / 7;
  float from = std::min(step * (float)(shown + 1), clock->animation->length);
  clockEnd = std::min(step * (float)(prize + 1), clock->animation->length);
  clock->animation->SetTime(from, false);
  if (unknown488 >= 0) helper->Remove(unknown488);
  unknown488 = helper->NewGroup();
  float delay = 0.5f;
  for (unsigned i = 0; i < std::min<size_t>(icons.size(), prize + 1); ++i) {
    if ((unsigned)(shown + 1) <= i) {
      helper->AddShow(unknown488, icons[i], delay);
      helper->AddScale(unknown488, icons[i], 0.25f, delay, Vec2(0, 0), Vec2(1, 1), (TRANSITION_TYPE)5, true);
      helper->AddSpriteAlpha(unknown488, icons[i], 0.25f, delay, true, (TRANSITION_TYPE)0, true);
      delay += 0.4f;
    } else {
      icons[i]->visible = true;
    }
  }
  helper->Start(unknown488, 1, false);
  progress->shownPrize = prize;
}

void CBloonvasionScreen::Play() {
  boost::optional<std::vector<std::string> > allowed = manager->GetAllowedTowersForCurrentEvent(-1);
  bool found = false;
  if (allowed) {
    for (std::string name : *allowed) {
      unsigned long type = systems->towerFactory->names.Find(0, name);
      if (profile->HasSeenTower(type)) {
        found = true;
        break;
      }
    }
  }
  if (found) {
    CTracking::Get()->Send(CTrackingEvent("BloonvasionStart")
                               .Add("EventID", manager->GetRunningId())
                               .Add("DayIndex", manager->dayIndex),
                           true, 0, 2);
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
    data.data = BuildPacket();
    data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
    screens->Add(new CTransitionScreen(systems), &data, -1, 0);
    AfterTransition();
  } else {
    SAlertScreenData data;
    data.title = systems->loc->GetText(2999, NULL);
    data.text = systems->loc->GetText(3000, NULL);
    screens->Add(GetScreenForParadigm("AlertScreen", CScreen::Instance()->device, systems), &data, -2, 0);
    ClosePopup();
  }
}

void CBloonvasionScreen::FillDay(CBasePositionableObject *on) {
  on->DeleteChildren();
  icons.clear();
  boost::shared_ptr<CFont> font = fonts->Get(kBloonvasionFont3);
  std::vector<CGameRewardData> prizes = manager->GetRewardDataForCurrentEvent(-1);
  CBasePositionableObject *row = new CBasePositionableObject;
  row->SetY(-75);
  row->SetParent(on);
  for (unsigned i = 0; i < 7; ++i) {
    unsigned last = i / 4 * 4 == 4 ? 2 : 3;        // of its row
    Vec2 at((float(i % 4) - 0.5f * last) * 70, float(i / 4) * 70);
    CBasePositionableObject *cell = new CBasePositionableObject;
    cell->SetPosition(Vec2(RoundHalfUp(at.x), RoundHalfUp(at.y)));
    cell->SetParent(row);
    CSprite *circle = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("prize_sheet", "reward_circle"), false);
    circle->SetParent(cell);
    CSprite *button = new CSprite(Vec2(0, 35), textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), false);
    button->SetScale(0.45f, 0.5f);
    button->SetParent(cell);
    static const int kDays[] = {5, 10, 15, 20, 25, 30, 35};
    CTextObject *text = new CTextObject(button->GetPosition(), font,
                                        StringHelper::Format(loc->GetText(242, 0), kDays[i]));
    text->SetScale(0.8f, 0.8f);
    text->SetParent(cell);
    text->FitWidth(button->GetScaledWidth() - 10, 0);
    AddRewardIcons(prizes[std::min<size_t>(i, prizes.size() - 1)], cell);
    CSprite *tick = new CSprite(Vec2(20, 10), textures->GetSpriteInfoPtr("shared_sheet", "daily_challenge_complete"), false);
    tick->SetParent(cell);
    tick->visible = false;
    icons.push_back(tick);
  }
  unknown484 = manager->dayIndex;
}

void CBloonvasionScreen::AddRewardIcons(const CGameRewardData &reward, CBasePositionableObject *on) {
  unsigned money = reward.monkeyMoney;
  if (money != 0) {
    float factor = CMultipliers::Get()->Find(0x65);
    CRewardItem *item = MakeItem("prize_sheet", "prize_money", 1.67f, factor * money, ToFloat(CColour::kMoney), "$%d", 0,
                                 false);
    item->SetParent(on);
  }
  if (reward.tokens != 0) {
    CRewardItem *item = MakeItem("prize_sheet", "prize_token", 1.67f, reward.tokens, ToFloat(CColour::kLabel), "%d", 0,
                                 false);
    item->SetParent(on);
  }
  for (CGameRewardData::Counts::const_iterator i = reward.agents.begin(); i != reward.agents.end(); ++i) {
    unsigned long type = CGameRewardData::GetProAgentIfUnlocked(i->first, *systems);
    CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(type);
    if (info) {
      int count = i->second;
      std::string icon = info->avatar;
      if (icon == "") {
        NKAssertReporter::Instance()->Report("Game/Screens/Generic/Menu/BloonvasionScreen.cpp", __PRETTY_FUNCTION__, 456,
                                             "NO ICON FOUND FOR AGENT %s", icon.c_str());
      } else {
        CRewardItem *item = MakeItem("special_agent_hut_avatars_icons", icon, 1, count, ToFloat(CColour::kWhite), "x%d",
                                     0, false);
        item->SetParent(on);
      }
    }
  }
  for (CGameRewardData::Counts::const_iterator i = reward.towers.begin(); i != reward.towers.end(); ++i) {
    unsigned long type = i->first;
    CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(type);
    if (info) {
      int count = i->second;
      std::string icon = systems->towerFactory->names.Name(0, type) + "_avatar";
      if (icon == "") {
        NKAssertReporter::Instance()->Report("Game/Screens/Generic/Menu/BloonvasionScreen.cpp", __PRETTY_FUNCTION__, 476,
                                             "NO ICON FOUND FOR TOWER %s", icon.c_str());
      } else {
        CRewardItem *item = MakeItem("basic_avatars", icon, 1, count, ToFloat(CColour::kWhite), "x%d", 0, false);
        item->SetParent(on);
      }
    }
  }
}

CRewardItem *CBloonvasionScreen::MakeItem(std::string sheet, std::string name, float scale, int count,
                                          SFloatColour colour, std::string format, int place, bool unknown) {
  boost::shared_ptr<CFont> font = fonts->Get("oetztype_30_black_stroke");
  SSpriteInfo *info = textures->GetSpriteInfoPtr(sheet, name);
  CSprite *picture = new CSprite(Vec2(0, 0), info, false);
  CRewardItem *item = new CRewardItem(systems, picture, font, colour, count, format, 0, place, unknown);
  float x = picture->scale.x * scale, y = picture->scale.y * scale;
  picture->SetScale(x, y);
  return item;
}

void CBloonvasionScreen::FillRewards(CBasePositionableObject *on) {
  on->DeleteChildren();
  CBasePositionableObject *panel = new CBasePositionableObject;
  panel->SetY(-63);
  panel->SetParent(on);
  boost::shared_ptr<CFont> font = fonts->Get(kBloonvasionFont5);
  boost::shared_ptr<CFont> countFont = fonts->Get(kBloonvasionFont0);
  CTextObject *header = new CTextObject(Vec2(0, -27), font, std::string());
  header->SetAnchor(0, 0);
  header->SetParent(panel);
  if (loc->current == loc->GetLanguage("en", true))
    header->SetText(loc->GetText(2998, 0));
  else
    header->SetText(loc->GetText(228, 0));
  header->FitWidth(60, 0);

  std::vector<std::string> towers;
  boost::optional<std::vector<std::string> > allowed = manager->GetAllowedTowersForCurrentEvent(-1);
  if (allowed) towers = *allowed;
  std::map<unsigned long, std::string> byType;
  for (const std::string &name : towers) {
    unsigned long type = systems->towerFactory->names.Find(0, name);
    if (type) byType[type] = name;
  }

  for (unsigned i = 0; i < 12; ++i) {
    CSprite *box = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "tower_thumbs_box"), false);
    box->SetPosition(Vec2((float(i % 2) - 0.5f) * 30, float(i / 2) * 30));
    box->SetParent(panel);
    if (i >= towers.size()) continue;
    std::map<unsigned long, std::string>::iterator it = byType.begin();
    std::advance(it, i);
    if (it == byType.end()) continue;
    std::string name = it->second;
    unsigned long type = systems->towerFactory->names.Find(0, name);
    if (!type) continue;
    std::string icon = StringHelper::Format("daily_quests_%s", ToLower(name).c_str());
    CSprite *picture = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("quest_icons", icon), false);
    picture->SetParent(box);
    if (systems->profile->HasSeenTower(type)) {
      int count = systems->profile->GetTowerCount(type);
      if (count > 0) {
        std::string more;
        if (count >= 1000) {
          more = "+";
          count = 999;
        }
        Vec2 at(box->half.x * box->scale.x, box->half.y * box->scale.y);
        at.x += -2;
        at.y += -1;
        CTextObject *number = new CTextObject(at, countFont, StringHelper::Format("%d", count) + more);
        number->SetParent(box);
        number->SetAnchor(2, 4);
      }
    } else {
      CSprite *lock = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "tower_locked"), false);
      lock->SetParent(box);
      lock->SetScale(0.8f, 0.8f);
      lock->SetY(2);
    }
  }
}
