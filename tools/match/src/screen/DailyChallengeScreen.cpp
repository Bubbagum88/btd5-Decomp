// The daily challenge: a wheel behind two doors that shows one map a day for each difficulty. A challenge is started from here,
// or a new one is bought with Monkey Money.
// NEAR 0x63c738 _ZN21CDailyChallengeScreen2OnEP19CMonkeyMoneyUpdatedPb
// NEAR 0x6359c4 _ZN21CDailyChallengeScreen4InitEP11IScreenData
// NEAR 0x6380a0 _ZN21CDailyChallengeScreen9LoadWheelEv
// NEAR 0x638fe8 _ZN21CDailyChallengeScreen9FillWheelEv
// MATCH 0x635370 _ZN21CDailyChallengeScreenC2EP19CGameSystemPointers
// MATCH 0x635564 _ZNSt6__ndk16vectorI11SWheelEntryNS_9allocatorIS1_EEED2Ev
// MATCH 0x6355e0 _ZN21CDailyChallengeScreenD2Ev
// MATCH 0x635964 _ZThn392_N21CDailyChallengeScreenD1Ev
// MATCH 0x63596c _ZThn504_N21CDailyChallengeScreenD1Ev
// MATCH 0x635974 _ZN21CDailyChallengeScreenD0Ev
// MATCH 0x63598c _ZThn392_N21CDailyChallengeScreenD0Ev
// MATCH 0x6359a8 _ZThn504_N21CDailyChallengeScreenD0Ev
// NEAR  0x638930 _ZN21CDailyChallengeScreen7PickMapEv
// MATCH 0x639b18 _ZN21CDailyChallengeScreen6UninitEv
// MATCH 0x639d44 _ZN21CDailyChallengeScreen4vf18ERK9STimeStep
// MATCH 0x639df8 _ZN21CDailyChallengeScreen15UpdateFixedStepERKf
// MATCH 0x63a730 _ZN21CDailyChallengeScreen4OpenEv
// MATCH 0x63a998 _ZN21CDailyChallengeScreen5ShakeEv
// MATCH 0x63aa80 _ZN21CDailyChallengeScreen4vf19Ev
// MATCH 0x63ad00 _ZN21CDailyChallengeScreen4vf10Ev
// MATCH 0x63adc8 _ZN21CDailyChallengeScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x63b570 _ZN21CDailyChallengeScreen9CloseMenuEi
// MATCH 0x63bfa0 _ZN21CDailyChallengeScreen4PlayEv
// MATCH 0x63c730 _ZThn392_N21CDailyChallengeScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x63c968 _ZThn504_N21CDailyChallengeScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x63c970 _ZNSt6__ndk16vectorI11SWheelEntryNS_9allocatorIS1_EEE6insertINS_11__wrap_iterIPS1_EEEENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsISA_E9referenceEEE5valueES8_E4typeENS6_IPKS1_EESA_SA_
// MATCH 0x63cd04 _ZN21CDailyChallengeScreen12CreatePacketEv
// MATCH 0x63d344 _ZN21CDailyChallengeScreen7IsCheapEmPKN13CTowerFactory4InfoE
// MATCH 0x63d588 _ZN21CDailyChallengeScreen13BouncePreviewEv
// MATCH 0x63d6e0 _ZN9CObserverI19CMonkeyMoneyUpdatedE7ReceiveEP6IEventPb
// MATCH 0x63d720 _ZN9CObserverI19CMonkeyMoneyUpdatedE11ManagerGoneEv
// MATCH 0x63d728 _ZN9CObserverI19CMonkeyMoneyUpdatedE2OnEPS0_
// MATCH 0x63d72c _ZN9CObserverI19CMonkeyMoneyUpdatedED2Ev
// MATCH 0x63d768 _ZN9CObserverI19CMonkeyMoneyUpdatedED0Ev
// MATCH 0x63d7a4 _ZN9CObserverI19CMonkeyMoneyUpdatedE2OnEPS0_Pb
// MATCH 0x63d7b0 _ZNSt6__ndk16vectorI11SWheelEntryNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x63d904 _ZNSt6__ndk114__split_bufferI11SWheelEntryRNS_9allocatorIS1_EEED2Ev
// MATCH 0x63d968 _ZNSt6__ndk16vectorI11SWheelEntryNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "menu.h"
#include "string_helper.h"
#include "json_wrapper.h"
#include "json_read.h"
#include "analytics.h"
#include <boost/random/linear_congruential.hpp>
#include "main_menu.h"

std::string ToLower(const std::string &s);  // 0x83c6a8
void SetScissor(float x, float y, float width, float height);  // 0x8299ac, names are guesses
void ClearScissor();                                           // 0x829a50

struct SDailyChallengeScreenData : public IScreenData {
  int difficulty;                                  // +0x8
};

// One thing the wheel can stop on. Name and members are guesses.
struct SWheelEntry {
  std::string name;
  bool flag;
};

class CDailyChallengeScreen : public CBloonsBaseScreen, public IButtonDelegate, public CObserver<CMonkeyMoneyUpdated> {
public:
  CDailyChallengeScreen(CGameSystemPointers *systems);  // 0x635370
  virtual ~CDailyChallengeScreen();                // 0x6355e0
  virtual void Init(IScreenData *data);            // 0x6359c4
  virtual void Uninit();                           // 0x639b18
  virtual void vf10();                             // 0x63ad00, the back key
  virtual void UpdateFixedStep(const float &dt);   // 0x639df8
  virtual void vf18(const STimeStep &step);        // 0x639d44
  virtual void vf19();                             // 0x63aa80, draws
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x63adc8
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);      // 0x63c738

  void Open();                                     // 0x63a730, the names from here on are guesses
  void Shake();                                    // 0x63a998, the wheel
  void PickMap();                                  // 0x638930
  void BouncePreview();                            // 0x63d588, its picture
  void CreatePacket();                             // 0x63cd04
  void LoadWheel();                                // 0x6380a0
  void FillWheel();                                // 0x638fe8
  bool IsCheap(unsigned long type, const CTowerFactory::Info *info);  // 0x63d344
  void CloseMenu(int how);                         // 0x63b570
  void Play();                                     // 0x63bfa0

  boost::random::minstd_rand rng;                            // +0x208
  unsigned day;                                    // +0x20c
  bool done;                                       // +0x210
  unsigned difficulty;                             // +0x214
  unsigned long towers[4];                         // +0x218, cheap, camo, lead and other
  std::string map;                                 // +0x238
  bool mapFlag;                                    // +0x250, from the wheel entry
  bool pad251;
  short pad252;
  CColour mapColour;                               // +0x254
  int state;                                       // +0x258
  float timer;                                     // +0x25c
  bool iconShown;                                  // +0x260
  int spins;
  unsigned respinCost;                             // +0x268
  std::vector<SWheelEntry> entries[5];               // +0x270, probably one per difficulty
  Vec2 thumbSize;                                  // +0x2e8
  std::vector<Vec3> colours;                       // +0x2f0, red, green and blue of each difficulty
  CBasePositionableObject *root;                   // +0x308
  CCompoundSprite *wheelBack;                      // +0x310
  CCompoundSpriteButton *door, *question;          // +0x318
  CCompoundSprite *spin, *wheel, *ring;            // +0x328
  CSprite *moneyIcon;                              // +0x340
  CSprite *preview;                                // +0x348, the map's picture
  CSprite *icons[4];                               // +0x350, of the cheap, camo, lead and other tower
  SGameScreenPacket *packet;                        // +0x370
  int transition, transition2;                     // +0x378
  CMainButton::SStyle style;                       // +0x380
  CSpriteButton *homeButton;                       // +0x3e8
  CMainButton *startButton, *buyButton;            // +0x3f0
  CTextObject *text;                               // +0x400
  CSpriteButtonExtra *moneyBar;                    // +0x408
  CSprite *vines[2], *leaves[2];                   // +0x410
  boost::shared_ptr<CFont> font;                   // +0x430
  CTextObject *title;                              // +0x440
};

template <class T> static void Delete(T *&p) {
  if (p) {
    delete p;
    p = 0;
  }
}

CDailyChallengeScreen::CDailyChallengeScreen(CGameSystemPointers *systems)
    : CBloonsBaseScreen("DailyChallengeScreen", systems), day(0), done(false), mapFlag(false), state(0), timer(0),
      iconShown(false), spins(0), respinCost(150), thumbSize(0, 0), root(0), wheelBack(0), door(0), question(0), spin(0), wheel(0), ring(0),
      moneyIcon(0), preview(0), packet(0), transition(-1), transition2(-1) {
  for (int i = 0; i < 4; i++) icons[i] = 0;
  homeButton = 0;
  startButton = buyButton = 0;
  text = 0;
  moneyBar = 0;
  vines[0] = vines[1] = leaves[0] = leaves[1] = 0;
  title = 0;
}

CDailyChallengeScreen::~CDailyChallengeScreen() {}

void CDailyChallengeScreen::Uninit() {
  CBloonsBaseScreen::Uninit();
  systems->sequencer->DeleteTransition(transition);
  systems->sequencer->DeleteTransition(transition2);
  Delete(wheelBack);
  Delete(door);
  Delete(question);
  Delete(startButton);
  Delete(buyButton);
  Delete(spin);
  Delete(wheel);
  Delete(preview);
  Delete(ring);
  Delete(moneyBar);
  Delete(homeButton);
  Delete(title);
  Delete(text);
  Delete(icons[0]);
  Delete(icons[1]);
  Delete(icons[2]);
  Delete(icons[3]);
  Delete(vines[0]);
  Delete(leaves[0]);
  Delete(vines[1]);
  Delete(leaves[1]);
}

void CDailyChallengeScreen::vf18(const STimeStep &step) {
  if (homeButton) homeButton->UpdateTouches(step.seconds);
  if (question) question->UpdateTouches(step.seconds);
  if (door) door->UpdateTouches(step.seconds);
  if (startButton) startButton->UpdateTouches(step.seconds);
  if (buyButton) buyButton->UpdateTouches(step.seconds);
  if (moneyBar) moneyBar->UpdateTouches(step.seconds);
}

void CDailyChallengeScreen::vf19() {
  if (wheelBack) wheelBack->Draw(1);
  if (icons[0]) icons[0]->Draw(1);
  if (icons[1]) icons[1]->Draw(1);
  if (icons[2]) icons[2]->Draw(1);
  if (icons[3]) icons[3]->Draw(1);
  if (door) door->Draw(1);
  if (question) question->Draw(1);
  if (preview) {
    SetScissor(preview->GetOwnPosition().x - preview->half.x, preview->GetOwnY() - preview->GetScaledHeight(), 200,
               preview->GetScaledHeight() * 2);
    preview->Draw(1);
    ClearScissor();
  }
  if (spin) spin->Draw(1);
  if (wheel) wheel->Draw(1);
  if (ring) ring->Draw(1);
  vines[0]->Draw(1);
  leaves[0]->Draw(1);
  vines[1]->Draw(1);
  leaves[1]->Draw(1);
  if (title) title->Draw(1);
  if (homeButton) homeButton->Draw(1);
  if (startButton) startButton->Draw(1);
  if (text) text->Draw(1);
  if (buyButton) buyButton->Draw(1);
  if (moneyBar) moneyBar->Draw(1);
}

void CDailyChallengeScreen::vf10() {
  CBloonsBaseScreen::vf10();
  if (screenCount) return;
  if (screens->FindBelow("LoadingScreen")) return;
  if (!homeButton) return;
  SButtonEvent event;
  OnButton(homeButton, event);
}

void CDailyChallengeScreen::Open() {
  day = time(0);
  spins++;
  rng.seed(day);
  time_t now = time(0);
  tm *local = localtime(&now);
  local->tm_sec = 0;
  local->tm_min = 0;
  local->tm_hour = 0;
  local->tm_mday++;
  CPlayerProfile *profile = systems->profile;
  profile->challengeTime = mktime(local);
  switch (difficulty) {
  case 0:
    systems->profile->challengeSeedEasy = day;
    systems->profile->challengeSpinsEasy = spins;
    break;
  case 1:
    systems->profile->challengeSeedMedium = day;
    systems->profile->challengeSpinsMedium = spins;
    break;
  case 2:
    systems->profile->challengeSeedHard = day;
    systems->profile->challengeSpinsHard = spins;
    break;
  case 3:
    systems->profile->challengeSeedImpoppable = day;
    systems->profile->challengeSpinsImpoppable = spins;
    break;
  }
  systems->profile->SaveTo(files, true, true);
  startButton->SetText(loc->GetText(0x163, 0));
  if (moneyIcon) moneyIcon->visible = false;
  spin->visible = true;
  spin->timeline->Loop(false);
  wheel->timeline->Loop(true);
  C_GameSFXManager::Instance()->Play(C_GameSFXManager::Instance()->Find("CHALLENGE_SPIN"));
  state = 1;
  PickMap();
  FillWheel();
}

void CDailyChallengeScreen::Shake() {
  transition = systems->sequencer->Create(0, 1, 0.05f, 2, 0, true);
  systems->sequencer->AddStep(transition, 1, -1, 0.1f, 3);
  systems->sequencer->AddStep(transition, -1, 0.5f, 0.075f, 3);
  systems->sequencer->AddStep(transition, 0.5f, -0.5f, 0.05f, 3);
  systems->sequencer->AddStep(transition, -0.5f, 0, 0.025f, 1);
  BouncePreview();
}

static const char *const kDifficultyNames[] = {"Easy", "Medium", "Hard", "Impoppable"};  // at 0xb22010

void CDailyChallengeScreen::CloseMenu(int how) {
  if (state != 3) return;
  std::map<std::string, std::string> values;
  bool replay;
  switch (difficulty) {
  case 0: replay = systems->profile->wonNormal; break;
  case 1: replay = systems->profile->wonHard; break;
  case 2: replay = systems->profile->wonExtreme; break;
  case 3: replay = systems->profile->wonWeekly; break;
  default: replay = false; break;
  }
  std::string result = "unknown";
  switch (how) {
  case 0: result = "Play"; break;
  case 1: result = "ReSpin"; break;
  case 2: result = "Cancel"; break;
  }
  CTracking::Get()->Send(CTrackingEvent("Challenge Spin")
                             .Add("Difficulty", std::string(kDifficultyNames[difficulty]))
                             .Add("Map", map)
                             .Add("Cheap Tower", systems->towerFactory->GetName(towers[0]))
                             .Add("Camo Tower", systems->towerFactory->GetName(towers[1]))
                             .Add("Lead Tower", systems->towerFactory->GetName(towers[2]))
                             .Add("Other Tower", systems->towerFactory->GetName(towers[3]))
                             .Add("IsReplay", std::string(replay ? "True" : "False"))
                             .Add("NoOfRespins", StringHelper::Format("%u", spins))
                             .Add("Result", std::string(result.c_str())),
                         true, 0, 2);
}

void CDailyChallengeScreen::CreatePacket() {
  packet = new SGameScreenPacket;
  packet->modes.push_back("Default/Default.mode");
  packet->modes.push_back("Maps/" + map + ".mode");
  switch (difficulty) {
  case 0:
    packet->modes.push_back("Difficulty/Easy.mode");
    packet->modes.push_back("Modes/ChallengeEasy.mode");
    break;
  case 1:
    packet->modes.push_back("Difficulty/Medium.mode");
    packet->modes.push_back("Modes/ChallengeMedium.mode");
    break;
  case 2:
    packet->modes.push_back("Difficulty/Hard.mode");
    packet->modes.push_back("Modes/ChallengeHard.mode");
    break;
  case 3:
    packet->modes.push_back("Difficulty/Impoppable.mode");
    packet->modes.push_back("Modes/ChallengeImpoppable.mode");
    break;
  default:
    packet->modes.push_back("Difficulty/Medium.mode");
    packet->modes.push_back("Modes/ChallengeMedium.mode");
    break;
  }
  packet->unknown8 = difficulty;
  packet->kind = 0;
  packet->track = map;
  packet->mode = 3;
  packet->reverse = false;
  packet->fastTrack = false;
  packet->mastery = false;
}

bool CDailyChallengeScreen::IsCheap(unsigned long type, const CTowerFactory::Info *info) {
  if (type == 0x80 || type == 0x100) return false;
  CGameRuleFactory factory;
  factory.SetSystems(systems);
  for (size_t i = 0; packet->modes.size() > i; i++) factory.base = factory.GetInfo(packet->modes[i]);
  CGameRules *rules = factory.Make(packet->modes.back(), 0);
  float price = rules->priceModifier * info->cost;
  delete rules;
  return price <= 650;
}


static const unsigned long kSpecialTower = 0x800000;  // at 0x251280, only offered once it has been seen

// Not exact: the same steps; the game calls one array destructor that is inlined here (116 bytes longer).
void CDailyChallengeScreen::LoadWheel() {
  json_spirit::mObject root = CJSONWrapper(files).ReadObject("Assets/JSON/tracklist.json");
  JSON_PropertyReader reader;
  reader.SetObject(root);
  json_spirit::mArray size;
  reader.Read(size, "Size");
  reader.SetArray(size);
  int width, height;
  reader.ReadElement(width, 0);
  reader.ReadElement(height, 1);
  thumbSize.x = width;
  thumbSize.y = height;
  reader.SetObject(root);
  json_spirit::mArray all;
  reader.Read(all, "DifficultyColours");
  reader.SetArray(all);
  for (size_t i = 0; i < all.size(); i++) {
    reader.SetArray(all);
    json_spirit::mArray colour;
    reader.ReadElement(colour, i);
    reader.SetArray(colour);
    Vec3 rgb(0, 0, 0);
    reader.ReadElement(rgb.x, 0);
    reader.ReadElement(rgb.y, 1);
    reader.ReadElement(rgb.z, 2);
    colours.push_back(rgb);
  }
  reader.SetObject(root);
  json_spirit::mArray tracks;
  reader.Read(tracks, "Tracks");
  for (size_t i = 0; i < tracks.size(); i++) {
    reader.SetArray(tracks);
    json_spirit::mArray track;
    reader.ReadElement(track, i);
    reader.SetArray(track);
    int difficulty;
    std::string name;
    bool flag;
    reader.ReadElement(difficulty, 0);
    reader.ReadElement(name, 1);
    reader.ReadElement(flag, 5);
    if (difficulty < 5) {
      if ((name == "ice_flow" || name == "challenger_deep") && !systems->profile->HasSeenTower(kSpecialTower)) continue;
      entries[difficulty].push_back(SWheelEntry{name, flag});
    }
  }
}

// Not exact: the same steps; the game lays out the category branches and registers differently (92 bytes shorter).
void CDailyChallengeScreen::FillWheel() {
  CreatePacket();
  std::vector<unsigned long> cheap, camo, lead, other;
  for (int i = 1; i < 24; i++) {
    unsigned long type = 1 << i;
    const CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(type);
    if (type == 0x80000 || type == 0x100000) continue;
    if (type == kSpecialTower && !systems->profile->HasSeenTower(kSpecialTower)) continue;
    if (!mapFlag && (type == 0x200 || type == 0x800000)) continue;
    if (IsCheap(type, info)) cheap.push_back(type);
    if (type == 2 || type == 8 || type == 0x20 || type == 0x200 || type == 0x400 || type == 0x1000 || type == 0x2000 ||
        type == 0x8000 || type == 0x10000 || type == 0x20000 || type == 0x40000 || type == 0x200000 || type == 0x800000)
      camo.push_back(type);
    if (type == 8 || type == 0x10 || type == 0x40 || type == 0x80 || type == 0x100 || type == 0x200 || type == 0x400 ||
        type == 0x800 || type == 0x1000 || type == 0x2000 || type == 0x8000 || type == 0x10000 || type == 0x20000 ||
        type == 0x40000 || type == 0x200000 || type == 0x400000 || type == 0x800000)
      lead.push_back(type);
    other.push_back(type);
  }
  towers[0] = cheap[rng() % cheap.size()];
  do towers[1] = camo[rng() % camo.size()];
  while (towers[1] == towers[0]);
  do towers[2] = lead[rng() % lead.size()];
  while (towers[2] == towers[0] || towers[2] == towers[1]);
  do towers[3] = other[rng() % other.size()];
  while (((towers[3] == 0x4000 || towers[3] == 0x2000) &&
          (towers[1] == 0x2000 || towers[1] == 0x4000 || towers[2] == 0x2000 || towers[2] == 0x4000)) ||
         towers[3] == towers[0] || towers[3] == towers[1] || towers[3] == towers[2]);
  for (int i = 0; i < 4; i++) {
    std::string name = systems->towerFactory->names.Name(0, towers[i]);
    Vec2 at(CScreen::Instance()->GetWidth() / 2 + 110, CScreen::Instance()->GetHeight() / 2);
    float x = i & 1 ? 25 : -25, y = i > 1 ? 25 : -25;
    std::string quest = StringHelper::Format("daily_quests_%s", ToLower(name).c_str());
    icons[i] = new CSprite(Vec2(x + at.x, y + at.y), systems->textures->GetSpriteInfoPtr("quest_icons", quest), false);
    icons[i]->SetScale(Vec2(2, 2));
    icons[i]->SetParent(root);
  }
}

void CDailyChallengeScreen::Play() {
  if (!packet) CreatePacket();
  unsigned long allowed = 0;
  for (int i = 0; i < 4; i++) allowed |= towers[i];
  packet->allowedTowers = allowed | 0xffffff180000UL;
  std::string fast = "No";
  if (packet->fastTrack) fast = "Yes";
  std::string reverse = "No";
  if (packet->reverse) reverse = "Yes";
  CTracking::Get()->Send(CTrackingEvent("Play")
                             .Add("Rank", StringHelper::Format("%d", systems->profile->rank))
                             .Add("Map", map)
                             .Add("Game Type", std::string("Challenge"))
                             .Add("Difficulty", std::string(kDifficultyNames[difficulty]))
                             .Add("FastTrackEnabled", fast)
                             .Add("ReverseTrackEnabled", reverse),
                         true, 0, 2);
  CloseMenu(0);
  switch (difficulty) {
  case 0: systems->profile->challengeLockedEasy = true; break;
  case 1: systems->profile->challengeLockedMedium = true; break;
  case 2: systems->profile->challengeLockedHard = true; break;
  case 3: systems->profile->challengeLockedImpoppable = true; break;
  }
  STransitionScreenData data;
  data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
  data.data = packet;
  data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
  screens->Add(new CTransitionScreen(systems), &data, -1, 0);
}

// Not exact: all instructions but the order of two clean-up blocks.
void CDailyChallengeScreen::PickMap() {
  std::vector<SWheelEntry> list;
  switch (difficulty) {
  case 0: list = entries[0]; break;
  case 1: list = entries[1]; break;
  case 2:
    list.reserve(entries[1].size() + entries[2].size());
    list.insert(list.end(), entries[1].begin(), entries[1].end());
    list.insert(list.end(), entries[2].begin(), entries[2].end());
    break;
  case 3:
    list.reserve(entries[2].size() + entries[3].size());
    list.insert(list.end(), entries[2].begin(), entries[2].end());
    list.insert(list.end(), entries[3].begin(), entries[3].end());
    break;
  default: list = entries[0]; break;
  }
  size_t index = rng() % list.size();
  if (map == list[index].name) return;
  map = list[index].name;
  mapFlag = list[index].flag;
  if (preview) {
    STextureSheet::Unload(preview->sheet->name);
    if (preview) {
      delete preview;
      preview = 0;
    }
    preview = 0;
  }
  float r, g, b;
  switch (difficulty) {
  case 0: r = colours[0].x, g = colours[0].y, b = colours[0].z; break;
  case 1: r = colours[1].x, g = colours[1].y, b = colours[1].z; break;
  case 2:
    if (index < entries[1].size())
      r = colours[1].x, g = colours[1].y, b = colours[1].z;
    else
      r = colours[2].x, g = colours[2].y, b = colours[2].z;
    break;
  case 3:
    if (index < entries[2].size())
      r = colours[2].x, g = colours[2].y, b = colours[2].z;
    else
      r = colours[3].x, g = colours[3].y, b = colours[3].z;
    break;
  default:
    r = 0, g = 0, b = 0;
    list = entries[0];
    break;
  }
  mapColour = CColour(r, g, b, 255);
  std::string folder = "Assets/Textures/";
  std::string thumb = "track_thumbs/" + map + "_thumb";
  STextureSheet *texture = textures->GetTexture(thumb);
  if (!texture) texture = textures->AddTexture(folder, thumb, kTextureTypePng, false);
  if (texture) {
    if (texture->state == 5 || texture->state == 0) STextureSheet::Load(texture->name);
    SSpriteInfo *info = new SSpriteInfo(MakeSpriteInfo(thumbSize.x, thumbSize.y, Vec2(0, 0), Vec2(thumbSize.x, thumbSize.y),
                                                       Vec2(1, 1), Vec2(0, 0), Vec2(0, 0)));
    info->texture = texture;
    preview = new CSprite(Vec2(CScreen::Instance()->GetWidth() / 2 - 54, CScreen::Instance()->GetHeight() / 2), info, false);
    preview->SetScale(Vec2(1.2f, 1.2f));
    preview->visible = false;
    preview->SetParent(root);
  }
}

void CDailyChallengeScreen::BouncePreview() {
  transition2 = systems->sequencer->Create(0, 0, 0.2f, 0, 0, true);
  systems->sequencer->AddStep(transition2, 0, 1, 0.05f, 2);
  systems->sequencer->AddStep(transition2, 1, -1, 0.1f, 3);
  systems->sequencer->AddStep(transition2, -1, 0.5f, 0.075f, 3);
  systems->sequencer->AddStep(transition2, 0.5f, -0.5f, 0.05f, 3);
  systems->sequencer->AddStep(transition2, -0.5f, 0.25f, 0.0375f, 3);
  systems->sequencer->AddStep(transition2, 0.25f, -0.25f, 0.025f, 3);
  systems->sequencer->AddStep(transition2, -0.25f, 0, 0.0125f, 1);
}

void CDailyChallengeScreen::UpdateFixedStep(const float &dt) {
  CBloonsBaseScreen::UpdateFixedStep(dt);
  if (homeButton) homeButton->Update(dt);
  if (moneyBar) moneyBar->Update(dt);
  if (transition != -1) {
    root->SetY(systems->sequencer->Value(transition) * 10);
    if (systems->sequencer->IsDone(transition)) {
      systems->sequencer->DeleteTransition(transition);
      transition = -1;
      root->SetY(0);
    }
  }
  if (transition2 != -1) {
    preview->SetY(CScreen::Instance()->GetHeight() / 2 + systems->sequencer->Value(transition2) * 5);
    if (systems->sequencer->IsDone(transition2)) {
      systems->sequencer->DeleteTransition(transition2);
      transition2 = -1;
      preview->SetY(CScreen::Instance()->GetHeight() / 2);
    }
  }
  switch (state) {
  case 4:  // first in the game too: its sound name has the topmost stack slot
    door->Update(dt);
    if (timer >= 0.5f) {
      C_GameSFXManager::Instance()->Play(C_GameSFXManager::Instance()->Find("CHALLENGE_SHUT"));
      Open();
      timer = 0;
    } else {
      timer += dt;
    }
    break;
  case 0:
    startButton->Update(dt);
    door->Update(dt);
    question->Update(dt);
    break;
  case 1:
    spin->Update(dt);
    wheel->Update(dt);
    if (timer >= 2) {
      spin->visible = false;
      preview->visible = true;
      title->SetPosition(Vec2(CScreen::Instance()->GetWidth() / 2, 10));
      title->SetText(loc->GetText(StringHelper::Format("LOC_MAP_%s", map.c_str()), 0));
      title->SetColour(mapColour, 0);
      C_GameSFXManager::Instance()->Play(C_GameSFXManager::Instance()->Find("CHALLENGE_STOP"));
      C_GameSFXManager::Instance()->Play(C_GameSFXManager::Instance()->Find("CHALLENGE_OPEN"));
      Shake();
      door->timeline->Play(true);
      state = 2;
      timer = 0;
    } else {
      timer += dt;
    }
    break;
  case 2:
    door->Update(dt);
    if (timer >= 1.5f) {
      state = 3;
      timer = 0;
      buyButton->SetLooksEnabled(true);
      buyButton->SetDisabled(false);
      startButton->SetDisabled(done);
      if (!done) startButton->SetText(loc->GetText(0x160, 0));
    } else {
      timer += dt;
    }
    break;
  case 3:
    if (!done) startButton->Update(dt);
    buyButton->Update(dt);
    if (!iconShown) {
      iconShown = true;
      moneyIcon = startButton->AddSprite(systems->textures->GetSpriteInfoPtr("shared_sheet", "monkey_money_icon_shared"), 0, 0,
                                         Vec2(-113, 0));
      CTextObject *cost = new CTextObject(Vec2(10, 0), font, StringHelper::Format("$%i", respinCost));
      cost->SetAnchor(1, 0);
      cost->SetColour(CColour::kMoney, 0);
      moneyIcon->AddChild(cost);
    } else if (moneyIcon) {
      moneyIcon->visible = true;
    }
    break;
  }
}

void CDailyChallengeScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  const std::string &name = button->name;
  if (name == "Close") {
    CloseMenu(2);
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "MonkeyMoney" && systems->platform->hasShop) {
    ShowNotEnoughMoney(this, this, 0, true);
  } else if (name == "Spin") {
    if (state == 0) {
      startButton->SetDisabled(true);
      buyButton->SetLooksEnabled(false);
      buyButton->SetDisabled(true);
      Open();
    } else if (state == 3) {
      if (done) return;
      if (systems->profile->SpendMonkeyMoney(respinCost, "Buying respin", "in_frontend")) {
        startButton->SetDisabled(true);
        CloseMenu(1);
        buyButton->SetLooksEnabled(false);
        buyButton->SetDisabled(true);
        door->timeline->PlayToStart(-4, true);
        state = 4;
        systems->events->Dispatch(new CMonkeyMoneyUpdated(systems->profile->monkeyMoney));
      } else {
        ShowNotEnoughMoney(this, this, this, false);
      }
    }
  } else if ((name == "Door" || name == "QuestionMark") && state == 0) {
      startButton->SetDisabled(true);
      buyButton->SetLooksEnabled(false);
      buyButton->SetDisabled(true);
      Open();
  } else if (name == "Play") {
    std::string save = "Game.save";
    if (systems->files->Exists(save, systems->files->policy)) {
      SConfirmationScreenData data(this, systems->loc->GetText(0x60, 0), systems->loc->GetText(0x61, 0));
      Add(GetScreenForParadigm("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
    } else {
      Play();
    }
  } else if (name == "ConfirmYes") {
    Play();
  }
}

void CDailyChallengeScreen::On(CMonkeyMoneyUpdated *event, bool *stop) {
  if (GetShared178() && moneyBar) moneyBar->SetText("$" + FormatNumber(systems->profile->monkeyMoney, loc->GetText(2, 0)));
}
