// The start of a battle: the map, the rules, the player's state and the interface. ResetGame, HandleEvent and the
// events are in the binary, the other names are ours.
// MATCH 0x58a18c _GLOBAL__sub_I_GameScreenStart.cpp
// MATCH 0xad8b54 _ZN11CGameScreen7LoadMapENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibb
// NEAR  0xad8f08 _ZN11CGameScreen14SetupGameRulesERK17SGameScreenPacket
// NEAR  0xad93cc _ZN11CGameScreen11MakeProfileEv
// MATCH 0xad96d8 _ZN11CGameScreen7OpenHudERK17SGameScreenPacket
// MATCH 0xad979c _ZN11CGameScreen10StartMusicEv
// MATCH 0xad80e4 _ZN11CGameScreen9ResetGameEv
// MATCH 0xada138 _Z10ReportPopsP10CAnalyticsPK13CBloonFactoryPKi
// MATCH 0xadcbf4 _Z9MakeRulesR16CGameRuleFactoryRKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEERS8_
// MATCH 0xae34a4 _ZN11CGameScreen11HandleEventEP18CRoundStartedEventRb
// MATCH 0xae3968 _ZN11CGameScreen11HandleEventEP17CBloonPoppedEventRb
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
#include "knowledge.h"
#include "factories.h"
#include "math_helper.h"
#include "particles.h"
#include "report.h"
#include "logger.h"
#include "events.h"

class RoundManager {
public:
  void SetRound(int round);                        // 0x767ac0
  void Begin(bool startListeners);                 // 0x767e3c
  bool HasBloon(int bloon) const;                  // 0x76891c
  bool HasRegen() const;                           // 0x768930
  bool HasCamo() const;                            // 0x768944
  void *unknown0;
  class CRound *spawner;                           // +0x8
  char pad10[0x40];
  ObfuscatedInt round;                             // +0x50
  char pad60[8];
  bool running;                                    // +0x68
};
class CMusic {
public:
  static CMusic *Get();                            // 0x7402f0
  void Play(std::string name);                     // 0x740a14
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
extern bool shownTips;                            // 0x166f528, a guess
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
class CParticles {
public:
  void Start(int effect, bool loops, bool unknown3, float a, float b, bool unknown4, bool unknown5, float speed);  // 0xc9590c
  void Stop(int effect);                           // 0xc9521c
  void Clear(int effect);                          // 0xc95120
};
class CAnalytics {
public:
  void Count(const std::string &what, int count, bool unknown);  // 0x6aabbc
};

class CFastForwardUpdated : public IEvent {
public:
  CFastForwardUpdated(bool a, bool b, bool c) : on(a), wanted(b), allowed(c) {}
  bool on;                                         // +0x8
  bool wanted;                                     // +0x9, starts with the next round
  bool allowed;                                    // +0xa, not in Apopalypse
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

CGameRules *MakeRules(CGameRuleFactory &factory, const json_spirit::mObject &rules, std::string &name) {
  SGameRulesInfo *info = factory.GetInfo(rules, name);
  return info ? factory.Instantiate(info) : 0;
}

void CGameScreen::SetupGameRules(const SGameScreenPacket &packet) {
  CGameRuleFactory factory;
  factory.SetSystems(systems, factory.textures, *reinterpret_cast<void **>(&factory.json));
  for (size_t i = 0; i < packet.modeFiles.size(); ++i) factory.base = factory.GetInfo(packet.modeFiles[i]);
  {
    json_spirit::mObject changes = packet.rules;
    std::string name("ADDITIONAL");
    rules = MakeRules(factory, changes, name);
  }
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
  shownTips = false;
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
  particles->Start(effect, true, false, 0, 1, false, true, Lerp(1.f, 2.f, RandomUnit()));
  particles->Stop(effect);
  particles->Clear(effect);
  popups &= ~1u;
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
  popups &= ~1u;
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
  if (tips) systems->events->Send(new CTipPopupEvent(9, tips));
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
