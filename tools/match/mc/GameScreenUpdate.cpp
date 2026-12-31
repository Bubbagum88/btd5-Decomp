// The game screen between the events: pausing, speed, the steps of the simulation and round start.
// MATCH 0xada368 _ZN11CGameScreen8OnOpenedEv
// MATCH 0xada400 _ZN11CGameScreen8ContinueEv
// MATCH 0xadbfe0 _ZN11CGameScreen5PauseEb
// MATCH 0xadc4cc _ZN11CGameScreen8HasPopupEv
// MATCH 0xadc944 _ZNK11CGameScreen7GetAreaERKi
// MATCH 0xadc978 _ZN11CGameScreen7UnpauseEv
// MATCH 0xadc99c _ZN11CGameScreen11ToggleSpeedEv
// MATCH 0xadcadc _ZN11CGameScreen3vf7Ev
// MATCH 0xadd3b8 _ZN11CGameScreen5InputERKf
// MATCH 0xade53c _ZN11CGameScreen3WinEv
// MATCH 0xade614 _ZN11CGameScreen10StartRoundEb
// MATCH 0xade72c _ZN11CGameScreen8SendTickEv
// MATCH 0xae1b80 _ZN11CGameScreen6UpdateERKf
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
  void NextRound();                                // 0x7681a8
  char pad0[0x50];
  ObfuscatedInt round;                             // +0x50
};
class CScreenTicker {
public:
  void Update(const float &dt);                    // 0x772b20
};
class CFontManager {
public:
  void *Find(const std::string &name);
};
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
  } else if (!wasFast && packet.gameMode != 1 && keepsFast) {
    wasFast = true;
    systems->events->Send(new CFastForwardUpdated(true, true, true));
  } else {
    speed = 1;
    fast = false;
    wasFast = systems->profile->autoRoundStart;
    SendSpeed(false);
  }
}

struct TowerSelection : CBaseScreen {
  char pad158[0x168];
  void *tower;                                     // +0x2c0, that the player is dragging
};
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

void CGameScreen::Input(const float &dt) {}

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
    Step();
    timeLeft -= stepTime;
  }
  if (timeLeft < .001f) timeLeft = 0;
  ProcessPopUps();
}
