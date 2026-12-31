// The boss event's pop-up: the boss, its map, the rewards, the time that is left and the button that starts the fight.
// MATCH 0x60a75c _GLOBAL__sub_I_BossFightPopUp.cpp
// MATCH 0x60b0b4 _ZN19SBossFightPopUpDataC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x60b0e8 _ZN15CBossFightPopUpC2EP19CGameSystemPointers
// MATCH 0x60b1b0 _ZN15CBossFightPopUpD2Ev
// MATCH 0x60b1f8 _ZThn392_N15CBossFightPopUpD1Ev
// MATCH 0x60b244 _ZN15CBossFightPopUpD0Ev
// MATCH 0x60b294 _ZThn392_N15CBossFightPopUpD0Ev
// MATCH 0x60b2e8 _ZN15CBossFightPopUp4DrawEv
// MATCH 0x60b2ec _ZN15CBossFightPopUp10LoadAssetsEv
// MATCH 0x60b2f0 _ZN15CBossFightPopUp4InitEP11IScreenData
// MATCH 0x60cf44 _ZN15CBossFightPopUp14DisplayRewardsEf
// MATCH 0x60d968 _ZN15CBossFightPopUp10UpdateTimeEv
// MATCH 0x60da88 _ZN15CBossFightPopUp11ShowMapNameENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x60e2e0 _ZN15CBossFightPopUp11UpdateInputERKf
// MATCH 0x60e2e4 _ZN15CBossFightPopUp6UpdateERKf
// MATCH 0x60e384 _ZN15CBossFightPopUp4ShowEv
// MATCH 0x60e388 _ZN15CBossFightPopUp6UninitEv
// MATCH 0x60e3a0 _ZN15CBossFightPopUp6OnBackEv
// MATCH 0x60e3f8 _ZN15CBossFightPopUp8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x60e4c4 _ZN15CBossFightPopUp15BuildGamePacketEv
// MATCH 0x60ee74 _ZThn392_N15CBossFightPopUp8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x60ee7c _ZN15CBossFightPopUp9OnCoveredEP11CBaseScreenb
// MATCH 0x60ee88 _ZN15CBossFightPopUp9AddRewardENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_iS6_9SColour4fi
// MATCH 0x60f230 _ZN19SBossFightPopUpDataD2Ev
// MATCH 0x60f250 _ZN19SBossFightPopUpDataD0Ev
// MATCH 0x36397c _ZN12StringHelper6FormatIJPKcEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
// MATCH 0x369520 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEPKcEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x369524 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEPKcEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x39d094 _ZNSt6__ndk16__treeINS_12__value_typeImjEENS_19__map_value_compareImS2_NS_4lessImEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0x4ea8a0 _ZN11SPopupStyleD2Ev
// MATCH 0x36e1a0 _ZN11IScreenDataD2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#define SOURCE "Game/Screens/Generic/Menu/BossFightPopUp.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "../ability/json_wrapper.h"
#include "json_read.h"
#include "popup.h"

std::string ToLower(const std::string &s);                            // 0x83c6a8
std::string DifficultyName(int difficulty);                      // 0x45e948
extern const CRGBA kMoneyColour __attribute__((visibility("default")));   // 0xb851f0
extern const CRGBA kTokenColour __attribute__((visibility("default")));   // 0xb851ec
extern const CRGBA kItemColour __attribute__((visibility("default")));    // 0xb8521c
inline SColour4f ToFloats(const CRGBA &c) {
  SColour4f f = {c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f};
  return f;
}
// Rewards are worth more while some events run.
class CRewardMultipliers {
public:
  static CRewardMultipliers *Get();                // 0x435530
  float Find(int kind) const;                      // 0x43594c
};
// What the game reports about itself.
class CAnalyticsEvent {
public:
  CAnalyticsEvent(std::string name);               // 0x7711e0
  ~CAnalyticsEvent();                              // 0x7712a8
  CAnalyticsEvent &Add(const std::string &key, const std::string &value);    // 0x38ec48
  CAnalyticsEvent &Add(const std::string &key, unsigned long value);         // 0x38eda0
  bool unknown0;
  std::string unknown8, name;
  bool unknown38;
  void *unknown40;
  std::string unknown48;
  std::map<std::string, std::string> values;       // +0x60
};
class CAnalytics {
public:
  static CAnalytics *Get();                        // 0x770200
  void Send(const CAnalyticsEvent &event, bool a, bool b, int c);  // 0x770b28
};
extern const unsigned kDifficultyTexts[] __attribute__((visibility("default")));  // 0x24c5bc

SBossFightPopUpData::SBossFightPopUpData(const std::string &id, bool unknown) : eventId(id), unknown20(unknown) {}

CBossFightPopUp::CBossFightPopUp(CGameSystemPointers *s)
    : CPopupScreenBase("BossFightPopUp", s), fightButton(0), fightText(0), infoText(0), timeText(0), mapName(0),
      stopwatch(0), rewardRoot(0), rewardCount(0), timer(0), canFight(true) {
  flags |= STOPS_INPUT;
  updateEvery = 60;
}
CBossFightPopUp::~CBossFightPopUp() {}
void CBossFightPopUp::Draw() { CPopupScreenBase::Draw(); }
void CBossFightPopUp::LoadAssets() { CPopupScreenBase::LoadAssets(); }

void CBossFightPopUp::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> large = fonts->Get("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> small = fonts->Get("oetztype_20_black_stroke");
  boost::shared_ptr<CFont> plain = fonts->Get("oetztype_20");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select");
  StartUsingAsset(CAssetBag::TEXTURE, "boss_images");
  StartUsingAsset(CAssetBag::TEXTURE, "random_mission_map_thumbs");
  StartUsingAsset(CAssetBag::TEXTURE, "boss_defeat");
  StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut_avatars_icons");
  StartUsingAsset(CAssetBag::TEXTURE, "basic_avatars");

  eventId = static_cast<SBossFightPopUpData *>(data)->eventId;
  CBossManager::BossEvent *event = Bosses()->GetEvent();
  if (!event) {
    Problem(0, "Boss event no longer exists!", SOURCE, __PRETTY_FUNCTION__, 0x63);
    return;
  }
  eventId = event->id;
  if (systems->profile->bossStarted == 0 && !Bosses()->IsWaiting()) {
    unsigned long now = ServerClock::Get()->Now();
    systems->profile->bossStarted = now;
    systems->profile->nextBossTime = now;
    systems->profile->Save(files, true, true);
  }

  std::string boss = ToLower(Bosses()->GetBoss());
  style.colour = Bosses()->GetDefaultTextColour(Bosses()->bossType);
  unknown1fc = true;
  unknown1fd = true;
  SetLayout(true, false, false, -1.0f);
  AddCloseButton(0, "Close");

  std::string image = StringHelper::Format<const char *>("%s_image", boss.c_str());
  CSprite *picture = new CSprite(0, 0, textures->GetSpriteInfoPtr("boss_images", image.c_str()), false);
  picture->MoveTo(Vec2(0, -95));
  picture->SetScale(Vec2(0.5f, 0.5f));
  Add(picture, 0, true, true);

  std::string folder = "Assets/JSON/UILayout/";
  std::string map = Bosses()->GetMap();
  CSprite *thumb = new CSprite(0, 0, textures->GetSpriteInfoPtr("random_mission_map_thumbs", "random_" + map + "_thumb"), false);
  CCompoundSprite *frame = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "map_boss_layout.json", true), 0);
  mapName = new CTextObject(Vec2(0, 0), large, "");
  mapName->SetAnchors(0, 0);
  mapName->MoveTo(0, thumb->GetScaledHeight() + 10);
  mapName->SetScale(Vec2(0.55f, 0.55f));
  CBasePositionableObject *mapRoot = new CBasePositionableObject;
  mapRoot->AddChild(thumb);
  mapRoot->AddChild(frame);
  mapRoot->AddChild(mapName);
  mapRoot->MoveTo(-(thumb->GetScaledWidth() + 40), -95);
  mapRoot->SetScale(Vec2(0.25f, 0.25f));
  Add(mapRoot, 0, true, true);
  float half = picture->size.x * 0.5f;
  picture->SetX(-(half * 0.6f + 30));
  mapRoot->SetX(half * 0.6f + 30);

  infoText = new CTextObject(Vec2(0, 0), small, "");
  infoText->SetAnchors(0, 3);
  infoText->MoveTo(0, -160);
  infoText->SetScale(Vec2(0.8f, 0.8f));
  Add(infoText, 0, true, true);

  std::string key = "LOC_BOSS_INFO";
  std::string infoKey = StringHelper::Format<const char *, const char *>("%s_%s", key.c_str(), boss.c_str());
  CTextObject *info = new CTextObject(Vec2(0, 0), plain, systems->loc->GetText(infoKey));
  info->SetWrap(400, true);
  info->SetAnchors(1, 0);
  info->MoveTo(-200, -5);
  info->SetScale(Vec2(0.5f, 0.5f));
  Add(info, 0, true, true);

  std::string name = systems->loc->GetText(StringHelper::Format<const char *>("LOC_BOSS_NAME_%s", boss.c_str()));
  std::string title = StringHelper::Format<const char *>(systems->loc->GetText(0xbb9), name.c_str());
  CRGBA colour = Bosses()->GetTextColourForBossType(Bosses()->bossType);
  CTextObject *titleText = new CTextObject(Vec2(0, 0), large, title.c_str());
  titleText->SetAnchors(0, 0);
  titleText->MoveTo(0, 35);
  titleText->Layout();
  titleText->SetWordColour(colour, name.c_str());
  DisplayRewards(65);
  Add(titleText, 0, true, true);

  CBasePositionableObject *root = new CBasePositionableObject;
  root->MoveTo(Vec2(0, 110));
  Add(root, 0, true, true);
  fightButton = new CMainButton(touch, this, "Fight", "", textures->GetSpriteInfoPtr("map_select", "difficulty_bar"), 0, style);
  fightButton->UseMatrixOf(root);
  fightButton->SetVisible(false);
  fightText = fightButton->AddText(large, systems->loc->GetText(0xbba), style.colour, Vec2(0, 0));
  fightText->SetWrap(fightButton->size.x, true);
  fightText->Layout();
  float height = fightButton->GetHeight();
  float width = fightButton->size.x;
  if (fightText->GetHeight() > (float)(height * 0.8)) {
    fightText->SetWrap(fightButton->size.x + 20, true);
    fightText->Layout();
    width -= 20;
    if (fightText->GetWidth() > width) {
      CTextObject *text = fightText;
      float scale = width / (text->GetWidth() + 25);
      text->SetScale(Vec2(scale, scale));
    }
  }

  waitingText = new CTextObject(Vec2(0, 0), large, systems->loc->GetText(0xbc9));
  waitingText->SetAnchors(0, 0);
  waitingText->Layout();
  waitingText->SetColour(style.colour, 0);
  waitingText->SetVisible(false);
  waitingText->UseMatrixOf(root);

  Vec2 at(-74, 23);
  stopwatch = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "stopwatch_icon"), false);
  stopwatch->MoveTo(at);
  stopwatch->SetAnchor(1);
  stopwatch->SetScale(Vec2(0.75f, 0.75f));
  stopwatch->UseMatrixOf(root);
  timeText = new CTextObject(Vec2(0, 0), small, "");
  timeText->SetAnchors(0, 0);
  timeText->MoveTo(0, 25);
  timeText->UseMatrixOf(root);
  UpdateTime();
  UpdateFightButton();
  ShowMapName(map);
}

void CBossFightPopUp::DisplayRewards(float y) {
  rewardRoot = new CBasePositionableObject;
  rewardRoot->MoveTo(0, y);
  Add(rewardRoot, 0, true, true);
  CGameRewardData reward = Bosses()->GetRewardDataForCurrentEvent();
  rewardCount = reward.agents.size() + reward.others.size() + (reward.tokens != 0) + (reward.monkeyMoney != 0);
  unsigned money = reward.monkeyMoney;
  if (money != 0) {
    int total = CRewardMultipliers::Get()->Find(0x65) * money;
    AddReward("shared_sheet", "monkey_money_icon_shared", total, "$%d", ToFloats(kMoneyColour), 0);
  }
  if (reward.tokens != 0) AddReward("shared_sheet", "tokens_icon_shared", reward.tokens, "%d", ToFloats(kTokenColour), 0);
  for (std::map<unsigned long, unsigned>::iterator i = reward.agents.begin(); i != reward.agents.end(); ++i) {
    unsigned long agent = CGameRewardData::GetProAgentIfUnlocked(i->first, *systems);
    STowerInfo *info = systems->towerTypes->GetInfoByType(agent);
    if (info) {
      int count = i->second;
      std::string icon = info->avatar;
      if (icon != "")
        AddReward("special_agent_hut_avatars_icons", icon, count, "x%d", ToFloats(kItemColour), 2);
      else
        Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, 0x189, "NO ICON FOUND FOR AGENT %s", icon.c_str());
    }
  }
  for (std::map<unsigned long, unsigned>::iterator i = reward.others.begin(); i != reward.others.end(); ++i) {
    unsigned long tower = i->first;
    STowerInfo *info = systems->towerTypes->GetInfoByType(tower);
    if (info) {
      int count = i->second;
      std::string icon = systems->towerTypes->Name(0, tower) + "_avatar";
      if (icon != "")
        AddReward("basic_avatars", icon, count, "x%d", ToFloats(kItemColour), 2);
      else
        Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, 0x19a, "NO ICON FOUND FOR TOWER %s", icon.c_str());
    }
  }
}

bool CBossFightPopUp::UpdateTime() {
  std::string text = "";
  text = Bosses()->GetTimeText(false);
  if (timeText) {
    timeText->SetText(text);
    timeText->Layout();
    float watch = stopwatch->GetScaledWidth(), half = timeText->GetScaledWidth();
    timeText->SetX((watch + 4) * 0.5f);
    stopwatch->SetX(-(int)half - stopwatch->GetScaledWidth() - 4);
  }
  updateEvery = 60;
  return true;
}

struct Colour {
  Colour() : x(0), y(0), z(0) {}
  float x, y, z;
};
void CBossFightPopUp::ShowMapName(std::string map) {
  std::vector<Colour> colours;
  json_spirit::mArray list;
  CJSONWrapper json(systems->files);
  json_spirit::mObject tracks = json.ReadObject("Assets/JSON/tracklist.json", false);
  JSON_PropertyReader reader;
  reader.SetObject(tracks);
  reader.Read(list, "DifficultyColours");
  reader.SetArray(list);
  for (size_t i = 0; i < list.size(); ++i) {
    reader.SetArray(list);
    json_spirit::mArray one;
    reader.ReadElement(one, i);
    reader.SetArray(one);
    Colour c;
    reader.ReadElement(c.x, 0);
    reader.ReadElement(c.y, 1);
    reader.ReadElement(c.z, 2);
    colours.push_back(c);
  }
  reader.SetObject(tracks);
  json_spirit::mArray maps;
  reader.Read(maps, "Tracks");
  for (size_t i = 0; i < maps.size(); ++i) {
    reader.SetArray(maps);
    json_spirit::mArray one;
    reader.ReadElement(one, i);
    reader.SetArray(one);
    std::string name, unused;
    int difficulty;
    reader.ReadElement(difficulty, 0);
    reader.ReadElement(name, 1);
    reader.ReadElement(unused, 2);
    if (name == map) {
      mapName->SetText(systems->loc->GetText(kDifficultyTexts[difficulty]));
      const Colour &c = colours[difficulty];
      CRGBA colour((int)c.x, (int)c.y, (int)c.z, 0xff);
      mapName->SetColour(colour, 0);
    }
  }
}

void CBossFightPopUp::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }
void CBossFightPopUp::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  timer += dt;
  if (timer > updateEvery) {
    UpdateTime();
    UpdateFightButton();
    timer = 0;
  }
}
void CBossFightPopUp::Show() { CPopupScreenBase::Show(); }
void CBossFightPopUp::Uninit() {
  CPopupScreenBase::Uninit();
  fightButton = 0;
}
void CBossFightPopUp::OnBack() {
  CPopupScreenBase::OnBack();
  if (!unknownf0 && popupState == 2 && !unknown2be) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}
void CBossFightPopUp::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "Close") {
    ClosePopup();
    touch->Clear();
  } else if (button->name == "Fight")
    BuildGamePacket();
}

void CBossFightPopUp::BuildGamePacket() {
  if (!CSpecialEvents::Get()->FindById(eventId)) {
    Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, 0x1c6, "Boss event no longer exists!");
    return;
  }
  std::string map = Bosses()->GetMap();
  std::string difficulty = DifficultyName(Bosses()->attack.difficulty);
  SGameScreenPacket *packet = new SGameScreenPacket;
  packet->modes.push_back("Default/Default.mode");
  packet->modes.push_back("Difficulty/" + difficulty + ".mode");
  packet->modes.push_back("Maps/" + map + ".mode");
  packet->difficulty = Bosses()->attack.difficulty;
  packet->kind = 0;
  packet->mode = 5;
  packet->track = map;
  packet->unknowna1 = false;
  packet->unknowna2 = false;
  packet->unknowna4 = false;
  packet->unknowna8 = 0;
  packet->boss = Bosses()->bossType;
  packet->modes.push_back("Modes/Boss.mode");
  packet->extraRules = Bosses()->GetAdditionalRules();

  STransitionScreenData data;
  data.screen = CreateScreen("GameScreen", CScreen::Instance()->device, systems);
  data.data = packet;
  data.loader = dynamic_cast<ITransitionLoader *>(data.screen);
  systems->screens->Add(new CTransitionScreen(systems), &data, -1.0f, 0);

  {
    unsigned long left = (systems->profile->nextBossTime - ServerClock::Get()->Now()) / 1000;
    CAnalytics *analytics = CAnalytics::Get();
    analytics->Send(CAnalyticsEvent("BossStart")
                                .Add("Rank", StringHelper::Format<unsigned long>("%d", systems->profile->rank))
                                .Add("Event", eventId)
                                .Add("Index", systems->profile->bossAttack)
                                .Add("Attempt", systems->profile->bossTries)
                                .Add("Time", Bosses()->GetTimeIntoCurrentEvent())
                                .Add("Timeleft", left),
                            true, false, 2);
  }
  ResetCount();
}
void CBossFightPopUp::OnCovered(CBaseScreen *other, bool hide) {
  if (!hide) ShowAllButtons();
}

void CBossFightPopUp::AddReward(std::string sheet, std::string sprite, int count, std::string format,
                                SColour4f colour, int place) {
  boost::shared_ptr<CFont> font = fonts->Get("oetztype_30_black_stroke");
  int width = rewardCount * 80;
  int before = rewards.size() * 80;
  int left = -width / 2;
  SSpriteInfo *info = textures->GetSpriteInfoPtr(sheet, sprite);
  CSprite *picture = new CSprite(0, 0, info, false);
  CRewardItem *item = new CRewardItem(systems, picture, font, colour, count, format, 0, place, true);
  Vec2 at((float)(left + 40) + (float)before, 0);
  item->MoveTo(at);
  item->UseMatrixOf(rewardRoot);
  rewards.push_back(item);
}
