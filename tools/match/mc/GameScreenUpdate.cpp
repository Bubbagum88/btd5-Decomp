// The game screen between the events: pausing, speed, the steps of the simulation and round start.
// MATCH 0xada368 _ZN11CGameScreen8OnOpenedEv
// MATCH 0xada400 _ZN11CGameScreen8ContinueEv
// MATCH 0xadbfe0 _ZN11CGameScreen5PauseEb
// MATCH 0xadc0cc _ZN11CGameScreen4vf10Ev
// MATCH 0xadc4cc _ZN11CGameScreen8HasPopupEv
// MATCH 0xadc944 _ZNK11CGameScreen7GetAreaERKi
// MATCH 0xadc978 _ZN11CGameScreen7UnpauseEv
// MATCH 0xadc99c _ZN11CGameScreen11ToggleSpeedEv
// MATCH 0xadcadc _ZN11CGameScreen3vf7Ev
// MATCH 0xadd05c _ZN11CGameScreen4DrawEv
// MATCH 0xadd3b8 _ZN11CGameScreen5InputERKf
// MATCH 0xadd3bc _ZN11CGameScreen11ProcessGameEv
// MATCH 0xaddfd8 _ZN11CGameScreen9SpawnBossEv
// MATCH 0xade53c _ZN11CGameScreen3WinEv
// MATCH 0xade614 _ZN11CGameScreen10StartRoundEb
// MATCH 0xade72c _ZN11CGameScreen8SendTickEv
// MATCH 0xae1b80 _ZN11CGameScreen6UpdateERKf
// MATCH 0x7b319c _ZN14CDeselectTowerD0Ev
// MATCH 0xaeb340 _ZN16CRoundEndedEventD0Ev
// MATCH 0xaeb344 _ZN14CBeatBossEventD0Ev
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
#include "game_screen.h"
#include "network_data.h"
#include "tower_manager.h"
#include "weapon_task.h"
#include "round_factory.h"
#include "game_event.h"
#include "events.h"
#include "profile.h"
#include "particles.h"
#include "transitions.h"
#include "boss_stun.h"
#include <time.h>
#include <stdlib.h>

struct SharedRandom {
  char pad0[0x18];
  unsigned seed;
};
extern SharedRandom sharedRandom __attribute__((visibility("default")));

class CMusic {
public:
  static CMusic *Get();                            // 0x7402f0
  char pad0[0x54];
  float volume;                                    // +0x54
};
class RoundManager {
public:
  bool IsDone() const;                             // 0x767aac
  void NextRound();                                // 0x7681a8
  char pad0[0x50];
  ObfuscatedInt round;                             // +0x50
  char pad60[4];
  float duration;                                  // +0x64
  bool running;                                    // +0x68
};
class CScreenTicker {
public:
  void Update(const float &dt);                    // 0x772b20
};
class CFontManager {
public:
  void *Find(const std::string &name);
};
class CDebugXml {
public:
  bool GetValue(const std::string &name) const;    // 0xb86ac4
};
struct CBeatBossEvent : public IEvent {};
void PlaySound(int id);                            // 0x768c0c
float Lerp(const float &from, const float &to, const float &t);  // 0xc4c4e8
// What every Update really gets: the sources take its first member.
struct GameTime {
  GameTime() : dt(0), total(0), unknown10(false), now(time(0)), unknown20(0), unknown28(0) {}
  float dt;
  double total;
  bool unknown10;
  time_t now;                                      // +0x18
  long unknown20, unknown28;
};
#define SAFE_DELETE(x) if (x) { delete x; x = 0; }
#define MIN(a, b) ((a) < (b) ? (a) : (b))
extern bool gamePaused;                            // 0x166f528

void CGameScreen::OnOpened() {
  CBaseScreen::OnOpened();
  font6a8 = reinterpret_cast<CFontManager *>(textures)->Find("InGame");
  CMusic::Get()->volume = 1;
}

// The money of a second try: 1000, and 100 for every round so far.
void CGameScreen::Continue() {
  systems->bloons->RemoveAll();
  int round = profile->startRound.Get();
  packet.unknowna0 = false;
  RestartRound();
  profile->AddMoney(kContinueMoney.Get() + kContinueMoneyPerRound.Get() * round);
  profile->livesLost = 0;
  profile->health = setup->health;
  over = false;
  profile->paused = false;
}

void CGameScreen::Pause(bool menu) {
  if (gamePaused) return;
  gamePaused = true;
  CMusic::Get()->volume = .25f;
  if (menu) {
    CGameHudScreen *hud = dynamic_cast<CGameHudScreen *>(screens->Find("GameHudScreen"));
    if (hud) hud->OpenPauseMenu();
  }
}

struct TowerSelection : CBaseScreen {
  char pad158[0x168];
  void *tower;                                     // +0x2c0, that the player is dragging
  bool unknown2c8;
};
class CTowerUpgradeScreen : public CBloonsBaseScreen {
public:
  virtual ~CTowerUpgradeScreen() {}
  char pad188[0x30];
  void *unknown1b8;
};
class CHudMenu {
public:
  void Open(bool open);                            // 0x894724, a guess
  char pad0[0x211];
  bool isOpen;                                     // +0x211
};
class CDeselectTower : public IEvent {};

// The back button of the phone.
void CGameScreen::vf10() {
  CBaseScreen::vf10();
  CGameHudScreen *hud = dynamic_cast<CGameHudScreen *>(screens->Find("GameHudScreen"));
  CTowerUpgradeScreen *upgrades = dynamic_cast<CTowerUpgradeScreen *>(screens->Find("TowerUpgradeScreen"));
  if (upgrades) {
    if (!upgrades->unknown1b8) systems->events->Send(new CDeselectTower());
    return;
  }
  if (hud->GetMenu() && hud->GetMenu()->isOpen) {
    hud->GetMenu()->Open(false);
    return;
  }
  if (!screens->Find("TowerPlacementScreen") && !hud->unknown1a8 && !HasPopup() && !screens->Find("MapTutorialPopup")) {
    TowerSelection *s = static_cast<TowerSelection *>(screens->Find("TowerSelectionScreen"));
    if (GameSettings::Get()->unknown40 != 1 &&
        !(GameSettings::Get()->unknown40 == 0 &&
          GameSettings::Get()->width / GameSettings::Get()->scale >= GameSettings::Get()->wideWidth)) {
      if (s && !s->unknown2c8) return;
      if (screens->Find("AbilitiesSelectionScreen")) return;
    }
    Pause(true);
  }
}

bool CGameScreen::HasPopup() {
  CBaseScreen *hud = screens->Find("GameHudScreen");
  return hud->FindBelow("TowerUnlockScreen") || hud->FindBelow("TowerLevelUpScreen") ||
         hud->FindBelow("GenericConfirmationScreen") || hud->FindBelow("TipsPopup") || hud->FindBelow("RetryPopup") ||
         hud->FindBelow("RestartPopup") || hud->FindBelow("RestartLoadoutPopup") || hud->FindBelow("LoadPanelScreen") ||
         hud->FindBelow("BossEndScreen");
}

FloatRect CGameScreen::GetArea(const int &side) const {
  FloatRect r = map->GetRect();
  if (packet.unknowna8) {
    float middle = (r.left + r.right) * .5f;
    if (side == 0) r.right = middle;
    else r.left = middle;
  }
  return r;
}

void CGameScreen::Unpause() {
  gamePaused = false;
  CMusic::Get()->volume = 1;
}

void CGameScreen::ToggleSpeed() {
  if (speed == 1) {
    speed = 4;
    fast = true;
    systems->events->Send(new CFastForwardUpdated(true, false, packet.gameMode != 1));
  } else if (!autoStarts && packet.gameMode != 1 && canAutoStart) {
    autoStarts = true;
    systems->events->Send(new CFastForwardUpdated(true, true, true));
  } else {
    speed = 1;
    fast = false;
    autoStarts = systems->profile->autoRoundStart;
    SendSpeed(false);
  }
}

void CGameScreen::vf7() {
  CBaseScreen::vf7();
  TowerSelection *s = static_cast<TowerSelection *>(Find("TowerSelectionScreen"));
  bool dragging = s ? s->tower != 0 : false;
  bool popup = HasPopup();
  if (!dragging && !popup) Pause(true);
  CCityProfile &city = Game()->profile->CurrentCity();
  if (city.mvmStarted) {
    city.defense.roundReached = profile->startRound.Get();
    Game()->profile->SaveNow();
  }
}

void SetClip(float x, float y, float width, float height);  // 0xc6d430
void ResetClip();                                          // 0xc6d4d0
void CGameScreen::Draw() {
  textures->BeginDraw();
  FloatRect area = map->GetRect();
  float x = area.left;
  if (frame) frame->Draw(1);
  map->DrawLayer1();
  if (bossTrail && !trailAbove) bossTrail->Draw(1);
  float width = area.right - area.left;
  SetClip(x, 0, width, GameSettings::Get()->height);
  systems->bloons->Draw(8);
  map->DrawLayer2();
  systems->towers->Draw(1);
  systems->bloons->Draw(1);
  ResetClip();
  map->DrawLayer4();
  SetClip(x, 0, width, GameSettings::Get()->height);
  systems->bloons->Draw(2);
  systems->tasks->DrawLayers(1);
  if (unknown768) unknown768->Draw(1);
  systems->towers->Draw(2);
  systems->tasks->DrawLayers(2);
  ResetClip();
  systems->tasks->DrawLayers(0x10);
  map->DrawLayer8();
  if (unknown6c0) unknown6c0->Draw(1);
  SetClip(x, 0, width, GameSettings::Get()->height);
  systems->bloons->Draw(4);
  systems->bloons->DrawEffects();
  systems->abilities->DrawBelow();
  systems->aircraft->CTowerManager::Draw(-1);
  systems->abilities->DrawAbove();
  systems->tasks->DrawLayers(4);
  systems->tasks->DrawLayers(8);
  if (unknown670) unknown670->Draw(1);
  for (unsigned i = 0; i < objects.size(); ++i) objects[i]->Draw(1);
  for (unsigned i = 0; i < emitters.size(); ++i) emitters[i]->Draw();
  ResetClip();
  if (bossDeathSprite) bossDeathSprite->Draw(1);
  if (bossDeath) bossDeath->Draw(1);
  if (bossEffect) bossEffect->Draw(1);
  if (bossTrail && trailAbove) bossTrail->Draw(1);
  for (size_t i = 0; i < stunShots.size(); ++i) stunShots[i]->Draw(1);
  textures->EndDraw();
}

void CGameScreen::Input(const float &dt) {}

void CGameScreen::ProcessGame() {
  GameTime tick;
  const float &dt = tick.dt;
  tick.dt = stepTime;
  systems->Update(dt);
  map->Update(dt);
  profile->AddTime(dt);
  crateTower->Update(dt);
  RoundManager *rounds = Rounds();
  if (rounds->running) {
    bossTimer -= dt;
    if (pierceTimer >= 0) {
      pierceTimer -= dt;
      if (pierceTimer <= 0) {
        pierceTimer = -1;
        rules->extraPierce = 0;
      }
    }
    if (cooldownTimer >= 0) {
      cooldownTimer -= dt;
      if (cooldownTimer <= 0) {
        cooldownTimer = -1;
        rules->cooldownScale = 1;
      }
    }
    if (bossBattle) {
      for (std::vector<CBossStunProjectile *>::iterator i = stunShots.begin(); i != stunShots.end();) {
        if ((*i)->IsDone()) {
          SAFE_DELETE(*i);
          i = stunShots.erase(i);
        } else {
          (*i)->Update(dt);
          ++i;
        }
      }
      switch (bossType) {
      case 0x10000:
        if (!bossAnnounced && bossTimer <= .3) {
          bossAnnounced = true;
          bossDeath->timeline->Play(true);
          bossDeath->visible = true;
          PlaySound(0x25);
        }
        break;
      case 0x40000:
        if (bossTimer <= 3 && !bossAnnounced && !bossDead && !bossEffect->timeline->IsPlaying() &&
            !(bossEffect->timeline->time >= bossEffect->timeline->length)) {
          bossEffect->visible = true;
          bossEffect->timeline->Play(true);
        }
        if (bossTimer <= 2.85 && !bossAnnounced) {
          bossAnnounced = true;
          bossDeath->timeline->Loop(true);
          bossDeath->visible = true;
          unknown6c0->timeline->Loop(true);
          unknown6c0->visible = true;
          PlaySound(0x26);
        }
        if (bossTimer <= -3 && !bossEffect->timeline->IsPlaying() && bossDeath->visible && !bossDead) {
          bossEffect->timeline->SetTime(0, false);
          bossEffect->timeline->Play(true);
        }
        if (bossTimer <= -3.15 && !bossDead && bossDeath->visible) {
          bossDeath->timeline->state = 0;
          bossDeath->visible = false;
          unknown6c0->timeline->state = 0;
          bossDeath->timeline->state = 0;
        }
      case 0x20000:
        if (!bossAnnounced && bossTimer <= .3) {
          bossAnnounced = true;
          PlaySound(0x2c);
          PlaySound(0x32);
        }
        if (bossTrail && bossTimer <= -6) bossTrail->shown = false;
        break;
      case 0x80000:
        if (!bossAnnounced && bossTimer <= .3) {
          bossAnnounced = true;
          bossDeath->timeline->Play(true);
          bossDeath->visible = true;
          PlaySound(0x2c);
        }
        break;
      }
      if (bossTimer <= 0 && !bossSpawned) SpawnBoss();
    }
  }
  for (unsigned i = 0; i < objects.size();) {
    objects[i]->Update(dt);
    if (objects[i]->timeline->state == 0) {
      delete objects[i];
      objects.erase(objects.begin() + i);
    } else {
      ++i;
    }
  }
  // The macro counts three times: it deletes the emitter before the one that is done.
  for (unsigned i = 0; i < emitters.size(); ++i) {
    if (emitters[i]->IsDone()) {
      SAFE_DELETE(emitters[i--]);
    } else {
      emitters[i]->Update(dt);
    }
  }
  if (transitions->IsPlaying(effect)) {
    if (unknown75c & 1) transitions->Pause(effect);
  } else if (transitions->IsStopped(effect)) {
    if (unknown75c & 1) {
      transitions->Start(effect, true, false, 0, 1, false, true, Lerp(.125f, .345f, rand() / (float)RAND_MAX));
      transitions->Stop(effect);
      transitions->Pause(effect);
    } else {
      transitions->Start(effect, true, false, 0, 1, false, true, Lerp(1, 2, rand() / (float)RAND_MAX));
      transitions->Stop(effect);
      transitions->Resume(effect);
    }
  }
  if (packet.gameMode == 3) {
    rounds->running = true;
    return;
  }
  if (rounds->round.Get() >= 0 && rounds->IsDone() && rounds->running && !profile->paused && !bossDead) {
    bool empty = systems->bloons->objects.empty();
    bool waits = rules->pauseBetweenRounds;
    if (!waits || empty) {
      CRoundEndedEvent *ended = new CRoundEndedEvent(rounds->round.Get(), rounds->duration);
      systems->events->Send(ended);
      bool last = systems->mode->unknown70 == 1 && Rounds()->round.Get() == rules->targetRound;
      if (!empty && !waits && !last) {
        if (!over && Rounds()->round.Get() != rules->targetRound) rounds->NextRound();
      } else if (empty || last) {
        rounds->running = false;
        if (!packet.contested && !packet.boss &&
            (Rounds()->round.Get() == rules->targetRound || systems->debug->GetValue("ForceWinAfterRound")))
          Win();
      }
      if (autoStarts && !bossBattle) StartRound(false);
    }
  }
  if (bossBattle) {
    if (bossDeath) {
      bossDeath->Update(dt);
      if (bossDeath->timeline->IsPlaying()) {
        bossDeath->visible = true;
      } else {
        bossDeath->visible = false;
        if (bossType == 0x80000 && !bossSpawned) bossDeath->visible = true;
      }
    }
    if (unknown6c0) {
      unknown6c0->Update(dt);
      if (unknown6c0->timeline->IsPlaying()) unknown6c0->visible = true;
      else unknown6c0->visible = false;
    }
    if (bossTrail) bossTrail->Update(dt);
    if (bossEffect) bossEffect->Update(dt);
    if (bossDead) {
      if (bossDeath->timeline->time >= 2.16) bossDeathSprite->visible = false;
      if (bossDeathTimer == 3) systems->bloons->PopWholes();
      if (bossDeathTimer >= 0) {
        bossDeathTimer -= dt;
        if (bossDeathTimer <= 0) {
          bossDeathTimer = -1;
          CBaseScreen *hud = screens->Find("GameHudScreen");
          hud->Open(CreateScreen("BossEnd", GameSettings::Get()->unknown40, systems), 0, ScreenChange(0), -3);
          events->Send(new CBeatBossEvent());
        }
      }
    }
  }
  if (packet.unknowna8) {
    tickTimer -= dt;
    if (tickTimer <= 0) {
      tickTimer = .1f;
      SendTick();
    }
  }
}

void CGameScreen::SpawnBoss() {
  CBloonManager *bloons = systems->bloons;
  CBloonFactory *types = systems->bloonTypes;
  target = types->Make(types->Name(0, (unsigned)Game()->cityManager->attack.battleMode) + ".bloon");
  if (!target) return;
  bloons->Add(target);
  bossSpawned = true;
  CGameHudScreen *hud = dynamic_cast<CGameHudScreen *>(screens->Find("GameHudScreen"));
  if (hud) hud->ShowBossHealth();
  switch (target->GetTypeFlag()) {
  case 0x40000:
    bossTrail = new CBossTrailEmitter(systems, .05f, 0, 25, 3, 50, 1);
    bossTrail->AddSprite(systems->textures->GetSpriteInfoPtr("vortex_sheet", "vortex_smoke"));
    bossTrail->SetX(-70);
    bossTrail->UseMatrixOf(target);
    trailAbove = false;
    break;
  case 0x20000:
    bossTrail = new CBossIntroEmitter(systems, 3, .05f, 20, 20, 3, 80, 2);
    bossTrail->AddSprite(systems->textures->GetSpriteInfoPtr("blastapopoulos_sheet", "blastapopoulos_lava_particle_01"));
    bossTrail->AddSprite(systems->textures->GetSpriteInfoPtr("blastapopoulos_sheet", "blastapopoulos_lava_particle_02"));
    bossTrail->MoveTo(40, 0);
    trailAbove = true;
    break;
  }
}

void CGameScreen::Win() {
  systems->events->Send(new CCloseGameScreensEvent());
  systems->events->Send(new CWonGameEvent(profile->health.Get(), profile->livesLost.Get(), profile->startRound.Get()));
}

static inline void SetSeeds(CBaseTower *t, const unsigned &seed) {
  t->SetSeed(seed);
  for (unsigned i = 0; i < t->made.size(); ++i) t->made[i]->SetSeed(seed);
}

void CGameScreen::StartRound(bool ahead) {
  if (packet.unknowna8 && packet.side != 0) {
    Rounds()->round.Get();
    return;
  }
  if (!ahead) Rounds()->NextRound();
  if (packet.unknowna8) {
    unsigned seed = sharedRandom.seed;
    for (unsigned i = 0; i < systems->towers->objects.size(); ++i) {
      CBaseTower *t = systems->towers->objects[i];
      if (t) SetSeeds(t, seed);
    }
  }
}

void CGameScreen::SendTick() {
  SGameNetTick tick;
  tick.money = profile->money.Get();
  systems->towers->WriteTick(tick);
  systems->aircraft->WriteTick(tick);
  unknown754 = false;
}

void CGameScreen::Update(const float &dt) {
  UpdatePing(systems->events, dt);
  float t = timeLeft + dt * speed, most = stepTime * 6;
  timeLeft = MIN(most, t);
  systems->unknown128->Update(dt);
  while (timeLeft >= stepTime) {
    if (!packet.unknowna8 && gamePaused) break;
    ProcessGame();
    timeLeft -= stepTime;
  }
  if (timeLeft < .001f) timeLeft = 0;
  ProcessPopUps();
}
