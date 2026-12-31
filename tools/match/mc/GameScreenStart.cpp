// The start of a battle: the map, the rules, the player's state and the interface. ResetGame, HandleEvent and the
// events are in the binary, the other names are ours.
// MATCH 0xae4008 _ZThn504_N11CGameScreen11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xae3828 _ZThn536_N11CGameScreen11HandleEventEP18CRoundStartedEventRb
// MATCH 0xae349c _ZThn552_N11CGameScreen11HandleEventEP16CRoundEndedEventRb
// MATCH 0x58a18c _GLOBAL__sub_I_GameScreenStart.cpp
// MATCH 0xad7b28 _ZN11CGameScreen9SetupGameERK17SGameScreenPacketb
// MATCH 0xad892c _ZN11CGameScreen12RestartRoundEv
// MATCH 0xad8b54 _ZN11CGameScreen7LoadMapENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibb
// NEAR  0xad8f08 _ZN11CGameScreen14SetupGameRulesERK17SGameScreenPacket
// NEAR  0xad93cc _ZN11CGameScreen11MakeProfileEv
// MATCH 0xad96d8 _ZN11CGameScreen7OpenHudERK17SGameScreenPacket
// MATCH 0xad979c _ZN11CGameScreen10StartMusicEv
// MATCH 0xad80e4 _ZN11CGameScreen9ResetGameEv
// MATCH 0xad98d4 _ZN11CGameScreen6UninitEv
// NEAR  0xae1c4c _ZN11CGameScreen11HandleEventEP16CRoundEndedEventRb
// MATCH 0xae19f4 _ZN11CGameScreen9ShowSmokeEP10CBaseTower
// MATCH 0xada2c8 _Z14StartCityMusicv
// MATCH 0xada138 _Z10ReportPopsP10CAnalyticsPK13CBloonFactoryPKi
// MATCH 0xae34a4 _ZN11CGameScreen11HandleEventEP18CRoundStartedEventRb
// MATCH 0xae3968 _ZN11CGameScreen11HandleEventEP17CBloonPoppedEventRb
// MATCH 0x69cb2c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// MATCH 0xadce28 _ZN12CBaseFactoryI10SGameSetupS0_E4MakeENSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEES9_
// MATCH 0xaed878 _ZNSt6__ndk16vectorIP15CCompoundSpriteNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
#include <boost/none.hpp>
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/pixel_formats.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/link_error.h"
#include "constants/territory_colours.h"
#include "constants/terrain_names.h"
#include "constants/link_names.h"
#include "constants/building_kinds.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "constants/effect_names.h"
#include "constants/sound_names.h"
#include "constants/tutorial_names.h"
#include <float.h>
#include "sprite.h"
#include "json_wrapper.h"
#include "file_system.h"
#include "game_screen.h"
#include "game_rule_factory.h"
#include "game_setup_factory.h"
#include "knowledge.h"
#include "factories.h"
#include "math_helper.h"
#include "particles.h"
#include "report.h"
#include "logger.h"
#include "events.h"

class CRound {
public:
  void Reset();                                    // 0x8439b4
};
class RoundManager {
public:
  void SetRound(int round);                        // 0x767ac0
  void Begin(bool startListeners);                 // 0x767e3c
  void AddName(const std::string &name);           // 0x767c14
  bool HasBloon(int bloon) const;                  // 0x76891c
  bool HasRegen() const;                           // 0x768930
  bool HasCamo() const;                            // 0x768944
  void *unknown0;
  class CRound *spawner;                           // +0x8
  char pad10[0x40];
  ObfuscatedInt round;                             // +0x50
  int spawnCount;                                  // +0x60
  float duration;
  bool running;                                    // +0x68
};
extern const char *const kGameTypeNames[] __attribute__((visibility("hidden")));  // 0x152af98: Standard, Random, Special
void Unknownb88cd0(int a);
extern __attribute__((visibility("default"))) const char *const kMilestoneEvent;  // 0x14ea320: "bmc_ct_milestones"
class CMusic {
public:
  static CMusic *Get();                            // 0x7402f0
  void Play(std::string name);                     // 0x740a14
  char pad0[0x54];
  float volume;                                    // +0x54
};
class CBattleGoals {
public:
  void OnTargetRound();                            // 0x6a7f84
};
void PlaySound(int id);                            // 0x768c0c
// A generator that all clients of a battle share, 0x1695c98.
struct SharedRandom {
  char pad0[0x18];
  unsigned seed;
};
extern SharedRandom sharedRandom __attribute__((visibility("default")));
extern bool leftWithoutTowers;                            // 0x166f528, a guess
unsigned FlagIndex(unsigned flag);                 // 0xca60b0
void ResetBattle(BattleSystems *systems);          // 0x6a1a60

// The player's account.
struct SUserData {
  std::string id, unknown18, name;
  long unknown48;
};
class CUserService {
public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual bool IsSignedIn();                       // slot 12
  virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
  virtual SUserData GetUser();                     // slot 18
};
class CTransitions {
public:
  void Start(int effect, bool loops, bool unknown3, float a, float b, bool unknown4, bool unknown5, float speed);  // 0xc9590c
  void Stop(int effect);                           // 0xc9521c
  void DeleteTransition(int effect);               // 0xc95a84
  void Clear(int effect);                          // 0xc95120
};
class CAnalytics {
public:
  void Count(const std::string &what, int count, bool unknown);  // 0x6aabbc
};

struct SGameHudData : public IScreenData {
  SGameHudData(CGameScreen *s, const SGameScreenPacket &p) : screen(s), packet(p) {}
  CGameScreen *screen;
  const SGameScreenPacket &packet;
};

void ReportPops(CAnalytics *analytics, const CBloonFactory *bloons, const int *counts) {
  for (unsigned i = FlagIndex(2); i < 20; ++i) {
    if (counts[i]) {
      std::string bloon = bloons->Name(0, 1 << i);
      static const std::string kPops = "BLOONSPOPPED:";
      analytics->Count(kPops + bloon, counts[i], true);
    }
  }
}

void CGameScreen::LoadMap(std::string name, int unknown, bool resumed, bool reverse) {
  reversed = reverse;
  if (map) {
    delete map;
    map = 0;
  }
  map = new CMap(systems);
  float width = GameSettings::Get()->width;
  if (GameSettings::Get()->unknown40 == 0 && GameSettings::Get()->unknown40 == 0 &&
      GameSettings::Get()->width / GameSettings::Get()->scale >= GameSettings::Get()->wideWidth) {
    SSpriteInfo *side = textures->GetSpriteInfoPtr("in_game_hud", "side_hud_bg");
    width -= (int)(side->width - CMap::GetGap());
    if (width > 480.f) {
      std::vector<CSprite *> unused;  // something with a destructor and no code; what it is isn't known
      frame = new CBasePositionableObject;
      frame->MoveTo(CVec2(GameSettings::Get()->width, GameSettings::Get()->height) * .5f);
      CSprite *picture = new CSprite(0, 0, side, false);
      picture->MoveTo(-240.f, -GameSettings::Get()->height * .5f);
      picture->SetAnchors(1, 3);
      picture->UseMatrixOf(frame);
      picture->SetScaleX(-1);
      picture->SetScaleY(GameSettings::Get()->height / side->height);
    }
  }
  int mode = resumed;
  if (GameSettings::Get()->unknown40 == 1) {
    mapOffset = CVec2(-18, 0);
  } else {
    mapOffset = CVec2((width - 480.f) * .5f, 0);
    if (GameSettings::Get()->unknown40 == 0 &&
        GameSettings::Get()->width / GameSettings::Get()->scale >= GameSettings::Get()->wideWidth && frame) {
      if (mapOffset.x > 0) mapOffset.x += mapOffset.x;
      frame->SetX(mapOffset.x + 240.f);
    }
  }
  if (map->Load(name, mode, mapOffset, reverse)) systems->SetMap(map);
}

void CGameScreen::SetupGame(const SGameScreenPacket &packet, bool resumed) {
  if (setup) { delete setup; setup = 0; }
  CGameSetupFactory factory;
  factory.SetSystems(systems, factory.textures, *reinterpret_cast<void **>(&factory.json));
  for (size_t i = 0; i < packet.modeFiles.size(); ++i) factory.base = factory.GetInfo(packet.modeFiles[i]);
  setup = factory.Make(packet.rules, "ADDITIONAL");
  for (size_t i = 0; i < setup->roundFiles.size(); ++i) Rounds()->AddName(setup->roundFiles[i]);
  if (!resumed) {
    for (size_t i = 0; i < setup->towers.size(); ++i) {
      const STowerSetup &from = setup->towers[i];
      systems->towerTypes->side = 0;
      CBaseTower *t = systems->towerTypes->Make(from.type + ".tower");
      t->MoveTo(CVec2(from.position[0], from.position[1]) + mapOffset);
      t->unknown125 = false;
      for (int n = 0; n < from.upgrades[0]; ++n) systems->towers->Upgrade(t, 0, false);
      for (int n = 0; n < from.upgrades[1]; ++n) systems->towers->Upgrade(t, 1, false);
      t->SetShadow(CColour(0, 0, 0, 0x40));
      systems->towers->Add(t);
    }
  }
}

void CGameScreen::SetupGameRules(const SGameScreenPacket &packet) {
  CGameRuleFactory factory;
  factory.SetSystems(systems, factory.textures, *reinterpret_cast<void **>(&factory.json));
  for (size_t i = 0; i < packet.modeFiles.size(); ++i) factory.base = factory.GetInfo(packet.modeFiles[i]);
  rules = factory.Make(packet.rules, "ADDITIONAL");
  CMonkeyKnowledgeFactory *knowledge = reinterpret_cast<CMonkeyKnowledgeFactory *>(systems->knowledge);
  for (boost::unordered_map<eMonkeyKnowledgeType, SMonkeyKnowledgeInfo>::iterator i = knowledge->infos.begin(); i != knowledge->infos.end(); ++i) {
    SMonkeyKnowledgeInfo &info = i->second;
    SMonkeyKnowledgeInfo::RulesMod **mods = info.rules;
    unsigned rank = systems->profile->GetKnowledgeRank(info.type);
    for (unsigned r = 0; r < 15 && r < rank; ++r) {
      const SMonkeyKnowledgeInfo::RulesMod *mod = mods[r];
      if (mod) {
        for (size_t t = 0; t < mod->towerCosts.size(); ++t)
          rules->AddTowerCostModifier(mod->towerCosts[t].tower, mod->towerCosts[t].scale);
        for (size_t t = 0; t < mod->upgradeCosts.size(); ++t) {
          rules->AddUpgradeCostModifier(mod->upgradeCosts[t].tower, mod->upgradeCosts[t].change);
        }
        rules->AddRoundEndCashBoost(mod->roundEndCashBoost);
        if (mod->changesSellPrice) rules->sellPriceScale = mod->sellPriceModifier;
        if (mod->abilityBoostChance > 0) {
          rules->abilityBoostChance = mod->abilityBoostChance;
          rules->abilityBoostTier = mod->abilityBoostTier;
        }
        if (mod->extraProjectilePierceDuration > 0) rules->extraPierceDuration = mod->extraProjectilePierceDuration;
        if (mod->towerCooldownModifier != 1) cooldownScale = mod->towerCooldownModifier;
        rules->moabHealthBonus = rules->moabHealthBonus - mod->moabHealthScale;
        rules->moabSpeed = rules->moabSpeed - mod->moabMovementScale;
      }
    }
  }
  systems->rules = rules;
  int seconds = systems->rules->loseLivesGracePeriod + systems->rules->loseLivesTimer;
  if (seconds > 0) {
    losesLives = true;
    livesTimer = seconds;
  }
}

void CGameScreen::MakeProfile() {
  if (profile) ReportPops(Game()->analytics, systems->bloonTypes, profile->counts110);
  profile.reset(new CGameProfile(systems));
  std::string save("Game.save");
  if (Game()->files->Exists(save, Game()->files->userPolicy) && packet.gameMode != 3 && !packet.unknowna8) {
    systems->SetMode(profile.get());
    profile->Load(true);
    systems->towers->SortTowers();
  }
  std::string name;
  if (user->IsSignedIn()) name = user->GetUser().name;
  else name = "PLAYER";
  profile->SetName(name);
  profile->opponent = reinterpret_cast<Opponent &>(packet.extra);
  profile->pool = reinterpret_cast<CTowerPool &>(Game()->cityManager->attack.unknown118);
  profile->side = packet.side;
  systems->SetMode(profile.get());
}

void CGameScreen::OpenHud(const SGameScreenPacket &packet) {
  SGameHudData data(this, packet);
  Open(CreateScreen("GameHudScreen", GameSettings::Get()->unknown40, systems), data, ScreenChange(1), -1);
}

void CGameScreen::StartMusic() {
  CMusic::Get()->Play(map->GetMusic());
  C_GameSFXManager::Get()->SetUnknown(2, true);
  systems->bloons->LoadSounds();
  systems->towers->LoadSounds();
}

void CGameScreen::ResetGame() {
  if (!ready) return;
  CCityManager *city = Game()->cityManager;
  ++city->attack.unknown108;
  bossBattle = city->IsBossBattle();
  if (CBaseScreen *hud = screens->Find("GameHudScreen")) hud->Close(hud);
  flags &= ~0x80u;
  Rounds()->spawner = 0;
  fast = false;
  wasFast = Game()->profile->autoRoundStart && packet.gameMode != 1 && keepsFast;
  speed = 1;
  systems->events->Send(new CFastForwardUpdated(false, wasFast, packet.gameMode != 1));
  std::string save("Game.save");
  if (Game()->files->Exists(save, Game()->files->userPolicy) && packet.gameMode != 3 && !packet.unknowna8)
    Game()->files->FileDelete(save, Game()->files->userPolicy);
  Rounds()->running = false;
  ResetBattle(systems);
  Reporter::Get()->SetFlag("CurrentMap", packet.track);
  LoadMap(packet.track, 0, false, packet.unknowna2);
  SetupGameRules(packet);
  MakeProfile();
  profile->Start(map->GetName(), packet.unknown18, packet.unknown48, packet.unknown10, packet.captureTier, packet.gameMode, *setup,
                 packet.unknowna2);
  crateTower = systems->towerTypes->Make("SupplyCrate.tower");
  crateTower->MoveTo(-200, 0);
  crateTower->unknown125 = false;
  crateTower->unknown138 = false;
  crateTower->Start();
  packet.unknownb0 = crateTower;
  setup->extraTowers = 1;
  profile->startRound.Set(0);
  CMonkeyKnowledgeFactory *knowledge = reinterpret_cast<CMonkeyKnowledgeFactory *>(systems->knowledge);
  for (boost::unordered_map<eMonkeyKnowledgeType, SMonkeyKnowledgeInfo>::iterator i = knowledge->infos.begin(); i != knowledge->infos.end(); ++i) {
    SMonkeyKnowledgeInfo &info = i->second;
    unsigned rank = systems->profile->GetKnowledgeRank(info.type);
    for (unsigned r = 0; r < 15 && r < rank; ++r)
      if (info.bonuses[r]) info.bonuses[r]->Apply();
  }
  Rounds()->Begin(true);
  Rounds()->SetRound(0);
  OpenHud(packet);
  StartMusic();
  leftWithoutTowers = false;
  over = false;
  profile->paused = false;
  for (unsigned i = 0; i < objects.size(); ++i)
    if (objects[i]) delete objects[i];
  objects.clear();
  while (!emitters.empty()) {
    if (emitters.back()) {
      delete emitters.back();
      emitters.back() = 0;
    }
    emitters.pop_back();
  }
  transitions->Start(effect, true, false, 0, 1, false, true, Lerp(1.f, 2.f, RandomUnit()));
  transitions->Stop(effect);
  transitions->Clear(effect);
  unknown75c &= ~1u;
  if (!packet.contested && Game()->cityManager->attack.source != 1 && Game()->cityManager->attack.source != 2) {
    ++Game()->profile->battles;
    Game()->profile->Save(0);
  }
}

void CGameScreen::HandleEvent(CRoundStartedEvent *event, bool &stop) {
  roundRuns = true;
  if (profile->TakeCrate()) {
    unsigned seed = sharedRandom.seed;
    crateTower->SetSeed(seed);
    crateTower->weapons[0]->GetWeapon()->Fire();
  }
  over = false;
  profile->paused = false;
  if (fast && !wasFast) {
    speed = 4;
    systems->events->Send(new CFastForwardUpdated(true, false, packet.gameMode != 1));
  }
  unknown75c &= ~1u;
  profile->startRound.Set(Game()->rounds->round.Get());
  livesTimer = systems->rules->loseLivesGracePeriod + systems->rules->loseLivesTimer;
  if (Game()->rounds->round.Get() == systems->rules->targetRound) Game()->goals->OnTargetRound();
  unsigned tips = 0;
  if (Game()->rounds->HasRegen()) tips |= 8;
  if (Game()->rounds->HasBloon(0x40) || Game()->rounds->HasBloon(0x80) || Game()->rounds->HasBloon(0x100)) tips |= 1;
  if (Game()->rounds->HasCamo()) tips |= 4;
  if (Game()->rounds->HasBloon(0x200)) tips |= 2;
  if (Game()->rounds->HasBloon(0x800)) tips |= 0x10;
  if (Game()->rounds->HasBloon(0x1000)) tips |= 0x20;
  if (Game()->rounds->HasBloon(0x4000)) tips |= 0x40;
  if (tips) systems->events->Send(new CTipPopupEvent(tips));
}

void CGameScreen::HandleEvent(CBloonPoppedEvent *event, bool &stop) {
  if (over) return;
  if (event->bloon == target) {
    if (event->bloon->GetTypeFlag() == 0x10000) PlaySound(0x24);
    PlaySound(0x1f);
    target = 0;
    if (targetMark) {
      targetMark->UseMatrixOf(0);
      targetMark->shown = false;
    }
  }
  unsigned layers = event->whole ? event->bloon->GetRBE() : 1;
  if (packet.gameMode == 3) return;
  if (event->bloon->givesCash && rules->canEarnMoney) {
    float cash = event->bloon->cashWithBonus;
    int round = Game()->rounds->round.Get();
    const RoundTheme *theme = Game()->generator->GetTheme(packet.theme);
    // Easier tiles keep the full cash for up to 6 more rounds.
    int extra = std::max(Game()->cityManager->attack.trackDifficulty * -.15f + 6.f, 0.f);
    int step;
    if (packet.endless) {
      for (step = 4; step > 0; --step)
        if (round > theme->cash[step][2].startsAt + extra) break;
    } else {
      for (step = 4; step > 0; --step)
        if (round > theme->cash[step][0].startsAt + extra) break;
    }
    float multiplier = !packet.endless ? theme->cash[step][0].multiplier : theme->cash[step][2].multiplier;
    cash = layers * cash * multiplier;
    if (bossBattle) {
    if (bossType == 0x80000) {
      int level = Game()->profile->bossRound.Get();
      if (level < 10) cash = 1.5f;
      else {
        cash = (level * -.5f + 20.f) / 10.f;
        if (cash < 1) cash = 1;
      }
    } else {
      cash = 1;
    }
    }
    profile->AddMoney(cash * (packet.unknowna8 ? .5 : 1.));
  }
  Game()->profile->CountPopIn(Game()->rounds->round.Get(), event->bloon);
  systems->mode->Count(FlagIndex(event->bloon->GetTypeFlag()));
  if (event->bloon->boss) {
    Game()->rounds->running = true;
    bossDead = true;
    systems->mode->paused = true;
    if (bossDeathSprite) {
      bossDeathSprite->visible = true;
      bossDeathSprite->timeline->Loop(true);
      bossDeathSprite->MoveTo(event->bloon->GetPosition());
      bossDeathSprite->SetAngle(event->bloon->angle);
    } else {
      Logger::Get().Log("Game/Screens/Generic/Game/GameScreen.cpp", __PRETTY_FUNCTION__, 0xbca, "m_pBossDeathSprite == null");
    }
    if (bossDeath) bossDeath->SetSprite(textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "boss_death.json", true), true, true);
    else bossDeath = new CCompoundSprite(CVec2(0, 0), textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "boss_death.json", true), 0);
    bossDeath->timeline->Play(false);
    bossDeath->timeline->Unknownb61140(true);
    bossDeath->MoveTo(event->bloon->GetPosition());
    speed = 1;
    systems->events->Send(new CFastForwardUpdated(false, wasFast, packet.gameMode != 1));
    CBaseScreen *hud = screens->Find("GameHudScreen");
    hud->flags |= 0x28;
  }
}

// The next round starts one earlier than the one that was reached.
void CGameScreen::RestartRound() {
  CBaseScreen *hud = screens->Find("GameHudScreen");
  if (hud) hud->Close(hud);
  if (Rounds()->spawner) Rounds()->spawner->Reset();
  Rounds()->spawner = 0;
  profile->startRound = MAX(0, profile->startRound.Get() - 1);
  Rounds()->Begin(false);
  Rounds()->SetRound(MAX(0, profile->startRound.Get()));
  OpenHud(packet);
  StartMusic();
  leftWithoutTowers = false;
}

void StartCityMusic();
void CGameScreen::Uninit() {
  Logger::Get().Log("Game/Screens/Generic/Game/GameScreen.cpp", __PRETTY_FUNCTION__, 0x2ae, "TRACING: Uninit Game Screen");
  std::map<std::string, std::string> details;
  // The name and the value are the wrong way round in the original.
  details.insert(std::pair<std::string, std::string>(StringHelper::Format<unsigned>("%d", Game()->profile->CurrentCity().level.Get()), "Rank"));
  details.insert(std::pair<std::string, std::string>(packet.track, "Map"));
  details.insert(std::pair<std::string, std::string>(kGameTypeNames[static_cast<unsigned>(systems->mode->unknown70)], "Game Type"));
  Reporter::Get()->SendDetails("Play", details);
  CBloonsBaseScreen::Uninit();
  ReportPops(Game()->analytics, systems->bloonTypes, profile->counts110);
  ResetBattle(systems);
  systems->profile->Save(0);
  transitions->DeleteTransition(effect);
  if (frame) { delete frame; frame = 0; }
  if (map) { delete map; map = 0; }
  if (rules) { delete rules; rules = 0; }
  if (setup) { delete setup; setup = 0; }
  for (unsigned i = 0; i < emitters.size(); ++i) {
    if (emitters[i]) { delete emitters[i]; emitters[i] = 0; }
  }
  emitters.clear();
  if (unknown730) { delete unknown730; unknown730 = 0; }
  if (unknown738) { delete unknown738; unknown738 = 0; }
  if (unknown768) { delete unknown768; unknown768 = 0; }
  if (bossDeath) { delete bossDeath; bossDeath = 0; }
  if (unknown6c0) { delete unknown6c0; unknown6c0 = 0; }
  if (bossDeathSprite) { delete bossDeathSprite; bossDeathSprite = 0; }
  if (targetMark) { delete targetMark; targetMark = 0; }
  StartCityMusic();
  if (unknown6e8.size() > 0) {
    for (size_t i = 0; i < unknown6e8.size(); ++i) {
      if (unknown6e8[i]) { delete unknown6e8[i]; unknown6e8.at(i) = 0; }
    }
  }
  unknown6e8.clear();
  Unknownb88cd0(1);
  systems->mode = 0;
  systems->track = 0;
}

void StartCityMusic() {
  CMusic::Get()->volume = 1;
  CMusic::Get()->Play("MCity_Map.mp3");
  C_GameSFXManager::Get()->SetUnknown(1, true);
}

void CGameScreen::ShowSmoke(CBaseTower *t) {
  CCompoundSprite *smoke = new CCompoundSprite(t->GetPosition(), textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", "black_smoke.json", true), 0);
  smoke->timeline->GoTo(smoke->timeline->length - .0001f);
  objects.push_back(smoke);
}

void CGameScreen::HandleEvent(CRoundEndedEvent *event, bool &stop) {
  roundRuns = false;
  if (over) return;
  if (packet.gameMode != 1 && !wasFast) {
    speed = 1;
    SendSpeed(false);
  }
  if (packet.contested) {
    if (Rounds()->round.Get() == packet.contestedRounds) systems->events->Send(new CTipPopupEvent(0x80000));
    if (Game()->contested->GetEventName() == kMilestoneEvent) {
      for (int i = 0; i < (int)Game()->contested->milestones.size(); ++i) {
        const ContestedMilestone &m = Game()->contested->milestones[i];
        int round = Rounds()->round.Get();
        unsigned long &last = systems->profile->CurrentCity().territoryMilestone.second;
        if (round >= m.round && m.round > (int)last) {
          last = m.round;
          if (m.bloonstones > 0) systems->profile->AddBloonstones(m.bloonstones);
          if (m.cash > 0) systems->profile->CurrentCity().AddCash(m.cash);
          if (m.bonusSpins > 0) systems->profile->bonusSpins += m.bonusSpins;
          if (m.redHotSpikes > 0) systems->profile->redHotSpikes += m.redHotSpikes;
          if (m.towerBoosts > 0) systems->profile->towerBoosts += m.towerBoosts;
          if (m.crates > 0) systems->profile->crates += m.crates;
          if (systems->profile->CityLevel() >= 12) {
            if (m.packs > 0) systems->profile->AddPacks(0, m.packs);
            if (m.ancientPacks > 0) systems->profile->AddPacks(1, m.ancientPacks);
            if (m.wildCardPacks > 0) systems->profile->AddPacks(2, m.wildCardPacks);
          }
          systems->profile->CurrentCity().territoryReward = i;
          systems->profile->Save(0);
          const ContestedMilestone *next = i + 1 < (int)Game()->contested->milestones.size() ? &Game()->contested->milestones[i + 1] : 0;
          popups.push(new CCTMilestoneRewardPopupEvent(&m, next));
          wasFast = false;
          systems->events->Send(new CFastForwardUpdated(fast, wasFast, packet.gameMode != 1));
        }
      }
    }
  }
  int lifespan = systems->rules->towerLifespan;
  if (lifespan != -1) {
    std::vector<CBaseTower *> towers = systems->towers->objects;
    size_t n = towers.size();
    for (size_t i = 0; i < n; ++i) {
      CBaseTower *t = towers[i];
      if (++t->roundsLived >= lifespan) {
        ShowSmoke(t);
        t->removed = true;
      }
    }
  }
  int every = systems->rules->consumeMostExpensiveTowerRounds;
  if (every != -1 && event->round % every == 0) {
    std::vector<CBaseTower *> towers = systems->towers->objects;
    CBaseTower *most = 0;
    unsigned worth = 0;
    size_t n = towers.size();
    for (size_t i = 0; i < n; ++i) {
      CBaseTower *t = towers[i];
      std::string name = systems->towerTypes->Name(0, t->type);
      if (name != "WizardLord" && t->GetWorth() > worth) {
        worth = t->GetWorth();
        most = t;
      }
    }
    if (most) {
      ShowSmoke(most);
      most->removed = true;
    } else {
      leftWithoutTowers = true;
      systems->events->Send(new CLostGameEvent(1, profile->health.Get(), profile->livesLost.Get(), profile->startRound.Get()));
    }
  }
  {
    std::vector<CBaseTower *> towers = systems->towers->objects;
    size_t n = towers.size();
    for (size_t i = 0; i < n; ++i) {
      CBaseTower *t = towers[i];
      // Broken towers of the map come back in this round.
      unsigned long unlock = t->roundToUnlock;
      if (unlock && Rounds()->round.Get() >= (int)unlock) {
        t->removed = true;
        ShowSmoke(t);
        systems->mode->AddPlaced(t->GetPosition());
        CTowerSelectionScreen *selection;
        if (GameSettings::Get()->unknown40 == 1) {
          selection = static_cast<CTowerSelectionScreen *>(Find("TowerSelectionScreen"));
        } else {
          CGameHudScreen *hud = dynamic_cast<CGameHudScreen *>(screens->Find("GameHudScreen"));
          hud->OpenTowerSelection();
          selection = static_cast<CTowerSelectionScreen *>(Find("TowerSelectionScreen"));
        }
        selection->Place(0x200000, t->GetPosition(), "engineer_icon");
      }
    }
  }
  if (systems->rules->towersAutoUpgrade) {
    std::vector<CBaseTower *> towers = systems->towers->objects;
    size_t n = towers.size();
    for (size_t i = 0; i < n; ++i) {
      CBaseTower *t = towers[i];
      if (t->noUpgrades) continue;
      int levels[2] = {t->GetUpgrades(0), t->GetUpgrades(1)};
      int path;
      if (levels[0] != 4 && levels[1] != 4) path = levels[0] < levels[1];
      else path = levels[0] > levels[1];
      if (levels[path] < 4 && (levels[path] < 2 || levels[1 - path] < 3)) systems->towers->Upgrade(t, path, false);
    }
  }
  profile->health.Set(profile->health.Get());
  int health = profile->health.Get();
  systems->towers->OnRoundEnded(event->round, Rounds()->spawnCount);
  if (Rounds()->round.Get() < systems->rules->targetRound && rules->canEarnMoney)
    profile->AddMoney(event->round + systems->rules->moneyPerRound + 99);
  if (systems->towers->PaysInterest()) {
    double cash = systems->rules->GetRoundEndCash(profile->money.Get());
    if (cash > 0) profile->AddMoney(cash);
  }
}
