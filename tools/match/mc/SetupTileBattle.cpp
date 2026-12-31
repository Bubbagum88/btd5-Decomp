// Fills in everything a tile battle starts with: track, rounds and the JSON rules. Names are ours
// unless battle_setup.h says otherwise. SetupTileBattle has every step of the original; the first half keeps
// some values in other registers.
// NEAR  0xa67370 _Z15SetupTileBattleP10CityScreenR17SGameScreenPacketbPK12CustomBattle
// MATCH 0xa6a418 _ZN10SRoundModsC2ERKS_
#include <time.h>
#include "battle_setup.h"
#include "mvm_tile.h"
#include "round_manager.h"
#include "rules_writer.h"
#include "special_events.h"

namespace CITY_FORMULA {
int DifficultyForLevel(const unsigned long &level, const bool &extra);  // 0x6822dc
}

inline int BaseHealth(int level) { return Clamp(level * 5 + 15, 0, 300); }
inline int BaseMoney(int level) { return level * 100 + 250; }

void SetupTileBattle(CityScreen *screen, SGameScreenPacket &out, bool contested, const CustomBattle *custom) {
  CCityManager *m = screen->systems->cityManager;
  if (custom) {
    m->attack.source = kCustomBattle;
    m->attack.trackDifficulty = custom->difficulty;
    if (custom->track != "") m->SetTrack(custom->track);
  }
  const CTile *tile;
  if (m->attack.source == kBeaconBattle)
    tile = 0;
  else if (custom)
    tile = screen->grid->GetTile(-1, -1);
  else
    tile = screen->grid->GetTile(GridPoint(m->attack.position));

  const SSpecialMissionDefinition *mission = m->attack.mission;
  if (mission)
    m->attack.mission = 0;
  else if (!contested && custom && custom->special != -1)
    mission = screen->systems->cityManager->FindMission(custom->special);
  else if (!contested && tile && tile->HasSpecial())
    mission = screen->systems->cityManager->FindMission(tile->Special());

  out.captureTier = m->attack.captureTier;
  out.modeFiles.push_back("Difficulty/Medium.mode");
  if (contested) {
    out.track = screen->systems->contested->GetTrack();
    m->attack.battleMode = 1;
    m->attack.endless = false;
  } else {
    out.track = "level_" + m->GetTrack();
  }
  out.unknowna1 = false;

  CRulesWriter writer;
  SMonkeyCityRoundsData data;
  SRoundMods mods;
  int rounds = 0;
  if (m->attack.source == kTileBattle && !contested) {
    CAttackData mvm;
    if (screen->systems->mvm->FindTile(GridPoint(tile->Position()), &mvm)) {
      out.modeFiles.push_back("Modes/Apopolypse.mode");
      out.gameMode = 1;
      data.difficulty = CITY_FORMULA::DifficultyForLevel(screen->systems->profile->CurrentCity().level.Get(), mvm.extraStrong);
      rounds = screen->systems->generator->RoundCount(data.difficulty);
      data.seed = tile->RoundSeed();
      data.c = m->attack.battlePick;
      data.maxBloon = mvm.strongestBloon;
      data.theme = (RoundThemeId)mvm.theme;
      if (mvm.researchLevel <= 3) mods.camo = SRoundMods::kNever;
      if (mvm.researchLevel < 3) mods.regen = SRoundMods::kNever;
      out.theme = data.theme;
      out.contested = data.contested;
      screen->systems->profile->CurrentCity().StartMVMBattle(m->attack.position, 0, rounds);
      m->attack.battleMode = 1;
      m->attack.endless = false;
      screen->systems->profile->Save(false);
    }
  } else if (m->IsBossBattle()) {
    out.modeFiles.push_back("Modes/Apopolypse.mode");
    out.gameMode = 1;
    out.boss = true;
    float difficulty = m->attack.trackDifficulty;
    const CSpecialEvents::SpecialEvent *event = SpecialEventManager::Get()->FindActive(kBossEvent, ServerClock::Get()->Now());
    data.difficulty = difficulty;
    data.seed = event ? event->seed : 0;
    rounds = screen->systems->generator->RoundCount(data.difficulty);
    data.c = m->attack.battlePick;
    data.longGame = true;
    mods.startingRound = screen->systems->profile->bossRound.Get() - 1;
    data.maxBloon = 0x4000;
  } else {
    out.gameMode = 0;
    out.modeFiles.push_back("Default/Default.mode");
    if (mission) {
      data.difficulty = mission->difficulty;
    } else if (contested) {
      data.difficulty = screen->systems->generator->ContestedDifficulty(screen->systems->contested->level);
      m->attack.endless = false;
      m->attack.battleMode = 1;
    } else {
      data.difficulty = m->attack.trackDifficulty;
    }
    rounds = screen->systems->generator->RoundCount(data.difficulty);
    if (mission) {
      if (mission->rounds.numberOfRounds > 0) rounds = mission->rounds.numberOfRounds;
      data.maxBloon = mission->strongestBloon;
    } else {
      data.maxBloon = 2;
      if (!(data.difficulty < 2)) data.maxBloon = 4;
      if (!(data.difficulty < 3)) data.maxBloon = 8;
      if (!(data.difficulty < 4)) data.maxBloon = 0x10;
      if (!(data.difficulty < 5)) data.maxBloon = 0x20;
      if (!(data.difficulty < 9)) data.maxBloon = 0x40;
      if (!(data.difficulty < 10)) data.maxBloon = 0x80;
      if (!(data.difficulty < 11)) data.maxBloon = 0x200;
      if (!(data.difficulty < 12)) data.maxBloon = 0x100;
      if (!(data.difficulty < 13)) data.maxBloon = 0x400;
      if (!(data.difficulty < 15)) data.maxBloon = 0x800;
      if (!(data.difficulty < 20)) data.maxBloon = 0x1000;
      if (!(data.difficulty < 25)) data.maxBloon = 0x2000;
      if (!(data.difficulty < 30)) data.maxBloon = 0x4000;
      if (contested) data.maxBloon = 0x8000;
    }
    data.c = m->attack.battlePick;
    int isContested = contested;
    data.contested = contested;
    data.skipEven = m->attack.endless;
    data.skipEven2 = m->attack.endless2;
    if (contested) {
      data.seed = screen->systems->contested->seed;
    } else {
      data.seed = tile ? tile->RoundSeed() : time(0);
      if (custom && custom->theme != 16)
        data.theme = (RoundThemeId)custom->theme;
      else if (mission)
        data.theme = (RoundThemeId)mission->theme;
      else
        data.theme = (RoundThemeId)screen->systems->generator->PickTheme(data.difficulty, data.seed);
    }
    if (m->attack.source == kBeaconBattle && !custom && !contested) {
      data.theme = (RoundThemeId)m->attack.beaconTheme;
      out.theme = data.theme;
      out.contested = isContested;
      out.endless = data.skipEven;
    } else {
      out.theme = data.theme;
      out.contested = isContested;
      out.endless = data.skipEven;
      if (contested) out.contestedRounds = screen->systems->contested->GetRoundsToBeat();
    }
    if (out.theme == 12 && data.maxBloon == 0x4000) data.maxBloon = 0x8000;
  }
  if (mission) mods = mission->rounds;

  json_spirit::mObject waves;
  if (contested && !screen->systems->contested->GetRounds().empty()) {
    waves = screen->systems->contested->GetRounds();
  } else {
    waves = screen->systems->generator->GenerateRounds(data, mods);
    json_spirit::mArray list;
    JSON_PropertyReader reader;
    reader.SetObject(waves);
    reader.TryRead(list, "Rounds");
    if (data.skipEven || data.skipEven2)
      rounds = list.size() - 1;
    else if (data.longGame)
      rounds = list.size();
    if (contested) screen->systems->contested->SetRounds(json_spirit::mObject(waves));
  }
  screen->systems->rounds->SetRounds(waves);

  writer.Begin();
  int level = screen->systems->profile->CurrentCity().level.Get();
  int health = BaseHealth(level);
  int money = BaseMoney(level);
  int crates = screen->systems->rounds->cratesUsed;
  if (mission) {
    int extra = mission->bonusCash.Get();
    if (mission->cashOverride.Get() >= 0)
      money = mission->cashOverride.Get();
    else
      money += extra;
  }
  float extraCash = screen->systems->modifiers->Get("InGameStartingCash", "");
  float extraLives = screen->systems->modifiers->Get("InGameStartingLives", "");
  std::vector<SpecialItem *> items = screen->systems->modifiers->GetItems();
  health = health + extraLives;
  money = money + extraCash;
  if (screen->systems->cityManager->IsBossBattle()) money = money * 2.f;

  writer.BeginObject("Setup");
  writer.Set("Health", health);
  writer.Set("Money", money);
  writer.Set("BonusMoney", 0);
  writer.Set("CratesUsed", crates);
  writer.Set("ExtraTower", screen->systems->rounds->extraTowers);
  for (unsigned i = 0; i < items.size(); ++i)
    if (!items[i]->setup.empty() && (screen->systems->profile->CurrentCity().items & items[i]->bit))
      writer.Append(items[i]->setup);
  writer.EndObject();

  writer.BeginObject("Rules");
  writer.Set("TargetRound", rounds);
  float moabHealth;
  switch (screen->systems->profile->currentCity) {
    case 0: moabHealth = 0.66f; break;
    case 1: moabHealth = 0.8f; break;
    case 2: moabHealth = 0.9f; break;
    default: moabHealth = 1.f; break;
  }
  writer.Set("MOABHealthModifier", moabHealth);
  if (mission) {
    if (mission->rules != "") writer.Append(mission->rules);
  } else {
    const BattleTerrain *terrain;
    if (contested) {
      std::string name = screen->systems->contested->GetTrack().substr(6, screen->systems->contested->GetTrack().size() - 10) + "Terrain";
      int type = TerrainTypeFromString(name);
      terrain = screen->systems->terrains->Get(type);
    } else if (m->attack.source == kBeaconBattle) {
      terrain = screen->systems->terrains->Get(screen->systems->terrains->beacon);
    } else {
      const CTile *tapped = screen->grid->GetTile(screen->TappedTile());
      terrain = screen->systems->terrains->Get(tapped->Terrain());
    }
    if (!terrain->lockedTowers.empty()) {
      writer.BeginArray("LockedTowers");
      for (std::vector<std::string>::const_iterator it = terrain->lockedTowers.begin(); it != terrain->lockedTowers.end(); ++it)
        writer.AddToArray(*it);
      writer.EndArray();
    }
    if (!terrain->costModifiers.empty()) {
      writer.BeginObject("TowerCostModifier");
      for (std::vector<TowerCostModifier>::const_iterator it = terrain->costModifiers.begin(); it != terrain->costModifiers.end(); ++it)
        writer.Set(it->tower, it->factor);
      writer.EndObject();
    }
  }
  screen->systems->rounds->GetUnknown70();
  for (size_t i = 0; i < items.size(); ++i)
    if ((items[i]->bit & screen->systems->profile->CurrentCity().items) && items[i]->rules != "")
      writer.Append(items[i]->rules);
  writer.EndObject();
  writer.End();
  out.rules = writer.Parse();
}
