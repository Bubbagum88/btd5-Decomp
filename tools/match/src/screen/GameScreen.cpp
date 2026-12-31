// CGameScreen's handlers (Game/Screens/Generic/Game/GameScreen.cpp). Clang puts the whole body of
// a small handler in its thunk too, so most of them stand twice in the library.
#include "game_screen.h"
#include <algorithm>
#include <ctime>
//@LIST
// MATCH 0x5c034c _ZN11CGameScreen6Popups4PushERKP11CPopupEvent
// MATCH 0x5ced90 _ZN11CGameScreen2OnEP18CBloonDamagedEventPb
// MATCH 0x5cee20 _ZN11CGameScreen16OnSuperMonkeyHitEf
// MATCH 0x5cef24 _ZThn752_N11CGameScreen2OnEP18CBloonDamagedEventPb
// MATCH 0x5d0494 _ZN11CGameScreen2OnEP15CGiveMoneyEventPb
// MATCH 0x5d0624 _ZThn568_N11CGameScreen2OnEP15CGiveMoneyEventPb
// MATCH 0x5d062c _ZN11CGameScreen2OnEP15CGiveLivesEventPb
// MATCH 0x5d06a4 _ZThn584_N11CGameScreen2OnEP15CGiveLivesEventPb
// MATCH 0x5d071c _ZN11CGameScreen2OnEP21CGiveMonkeyMoneyEventPb
// MATCH 0x5d0744 _ZThn600_N11CGameScreen2OnEP21CGiveMonkeyMoneyEventPb
// MATCH 0x5d0b18 _ZN11CGameScreen2OnEP18CTowerSpawnedEventPb
// MATCH 0x5d0b8c _ZThn784_N11CGameScreen2OnEP18CTowerSpawnedEventPb
// MATCH 0x5d1644 _ZN11CGameScreen2OnEP19CTowerUnlockedEventPb
// MATCH 0x5d16cc _ZThn632_N11CGameScreen2OnEP19CTowerUnlockedEventPb
// MATCH 0x5d175c _ZN11CGameScreen2OnEP20CTowerLeveledUpEventPb
// MATCH 0x5d17b8 _ZThn648_N11CGameScreen2OnEP20CTowerLeveledUpEventPb
// MATCH 0x5d1814 _ZN11CGameScreen2OnEP14CTipPopupEventPb
// MATCH 0x5d1864 _ZThn664_N11CGameScreen2OnEP14CTipPopupEventPb
// MATCH 0x5d3820 _ZN11CGameScreen2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x5d3888 _ZThn712_N11CGameScreen2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x5d3918 _ZN11CGameScreen8IsLoadedEv
// MATCH 0x5d3974 _ZThn744_N11CGameScreen8IsLoadedEv
// MATCH 0x5d39d4 _ZN11CGameScreen7IsReadyEv
// MATCH 0x5d3a48 _ZThn744_N11CGameScreen7IsReadyEv
// MATCH 0x5d3abc _ZN11CGameScreen16OnTransitionDoneEv
// MATCH 0x5d3b1c _ZThn744_N11CGameScreen16OnTransitionDoneEv
// MATCH 0x5d3b88 _ZN11CGameScreen11WhenToStartEv
// MATCH 0x5d3bcc _ZN11CGameScreen8OnButtonEP11CBaseButton
// MATCH 0x5d3d98 _ZN11CGameScreen13ContinueAloneEv
// MATCH 0x5d419c _ZThn392_N11CGameScreen8OnButtonEP11CBaseButton
// MATCH 0x5d41a4 _ZN11CGameScreen2OnEP20CDisconnectGameEventPb
// MATCH 0x5d4228 _ZThn816_N11CGameScreen2OnEP20CDisconnectGameEventPb
// MATCH 0x5d42b0 _ZN11CGameScreen2OnEP18CMoneyUpdatedEventPb
// MATCH 0x5d42c4 _ZThn728_N11CGameScreen2OnEP18CMoneyUpdatedEventPb
// MATCH 0x5d42d8 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType13EEPb
// MATCH 0x5d4348 _ZThn864_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType13EEPb
// MATCH 0x5d43bc _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType15EEPb
// MATCH 0x5d4424 _ZThn832_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType15EEPb
// MATCH 0x5d448c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType16EEPb
// MATCH 0x5d4524 _ZThn848_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType16EEPb
// MATCH 0x5d45c8 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType14EEPb
// MATCH 0x5d47a0 _ZThn880_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType14EEPb
// MATCH 0x5d4ddc _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType35EEPb
// MATCH 0x5d4f08 _ZThn912_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType35EEPb
// MATCH 0x5d4f10 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType19EEPb
// MATCH 0x5d5030 _ZThn928_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType19EEPb
// MATCH 0x5d5038 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType28EEPb
// MATCH 0x5d5148 _ZThn944_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType28EEPb
// MATCH 0x5d5150 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType8EEPb
// MATCH 0x5d5160 _ZThn960_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType8EEPb
// MATCH 0x5d5170 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType31EEPb
// MATCH 0x5d5264 _ZThn976_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType31EEPb
// MATCH 0x5d54ac _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType34EEPb
// MATCH 0x5d558c _ZThn992_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType34EEPb
// MATCH 0x5d5594 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType32EEPb
// MATCH 0x5d5680 _ZThn1008_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType32EEPb
// MATCH 0x5d5688 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType33EEPb
// MATCH 0x5d5774 _ZThn1024_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType33EEPb
// MATCH 0x5d577c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType20EEPb
// MATCH 0x5d57e0 _ZThn1040_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType20EEPb
// MATCH 0x5d5848 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType9EEPb
// MATCH 0x5d5920 _ZThn1056_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType9EEPb
// MATCH 0x5d5928 _ZN11CGameScreen17SendTowerUpgradedEP19CGameSystemPointersP10CBaseTower
// MATCH 0x5d59ec _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType21EEPb
// MATCH 0x5d5b54 _ZThn1104_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType21EEPb
// MATCH 0x5d5b5c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType27EEPb
// MATCH 0x5d5bdc _ZThn1072_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType27EEPb
// MATCH 0x5d5c64 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType30EEPb
// MATCH 0x5d5d24 _ZThn1088_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType30EEPb
// MATCH 0x5d5d2c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType17EEPb
// MATCH 0x5d5e38 _ZThn1184_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType17EEPb
// MATCH 0x5d5e40 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType29EEPb
// MATCH 0x5d5ee8 _ZThn1120_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType29EEPb
// MATCH 0x5d5f94 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType38EEPb
// MATCH 0x5d5fdc _ZThn1136_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType38EEPb
// MATCH 0x5d6024 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType40EEPb
// MATCH 0x5d605c _ZThn1152_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType40EEPb
// MATCH 0x5d6094 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType39EEPb
// MATCH 0x5d60d0 _ZThn1168_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType39EEPb
// MATCH 0x5d610c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType42EEPb
// MATCH 0x5d6368 _ZThn1200_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType42EEPb
//@END

#define ON(n) void CGameScreen::On(CGameNetworkEvent<(eNetworkEventType)n> *event, bool *stop)
template <class T, class E> inline T *As(E *event) { return dynamic_cast<T *>(event->data); }
#define AS(T) As<T>(event)

struct LaterPopup {
  bool operator()(const CPopupEvent *a, const CPopupEvent *b) const { return a->kind > b->kind; }
};
void CGameScreen::Popups::Push(CPopupEvent *const &event) {
  heap.push_back(event);
  std::push_heap(heap.begin(), heap.end(), LaterPopup());
}

void CGameScreen::On(CGiveMoneyEvent *event, bool *stop) {
  if (over || !mode->canEarn) return;
  float money = event->money;
  if (profile->HasPremium("btd5doublecashmode") || profile->HasPremium("btd5doublecash_sub")) money *= 2;
  data->AddCash(money);
  systems->events->Dispatch(new SCollectedCashEvent(money, event->tower, event->unknown18));
}

void CGameScreen::On(CGiveLivesEvent *event, bool *stop) {
  if (over || setup.kind == 3 || setup.unknown8 == 3) return;
  data->lives += event->lives;
  Send(SOpponentSyncRetrieved(data->lives));
}

void CGameScreen::On(CGiveMonkeyMoneyEvent *event, bool *stop) {
  if (over || setup.kind == 3) return;
  profile->GiveMonkeyMoney(event->money, true);
}

void CGameScreen::On(CTowerSpawnedEvent *event, bool *stop) {
  if (!systems->rules->plinth || !systems->plinthTowers) return;
  void *which = 0;
  CBaseTower *tower = event->tower;
  if (systems->map->OnPlinth(tower, &which) && !tower->unknown2ee) systems->plinthTowers->ApplyPlinthBoost(tower, hero);
}

void CGameScreen::On(CTowerUnlockedEvent *event, bool *stop) {
  CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(event->type);
  if (info && info->hidden && event->path == 0 && event->level == 0) return;
  AddPopup(new CTowerUnlockedEvent(event->type, event->path, event->level));
}

void CGameScreen::On(CTowerLeveledUpEvent *event, bool *stop) { AddPopup(new CTowerLeveledUpEvent(event->type, event->from, event->to)); }

void CGameScreen::On(CTipPopupEvent *event, bool *stop) { AddPopup(new CTipPopupEvent(event->tip)); }

void CGameScreen::On(CTowerPurchaseAgentEvent *event, bool *stop) {
  if ((data->HasAgents() || profile->HasAgents()) && !paused) systems->events->Dispatch(new CTipPopupEvent(128));
}

void CGameScreen::On(CBloonDamagedEvent *event, bool *stop) {
  if (event->bloon->paysWhenHit) data->AddCash((setup.coop ? 0.5 : 1.0) * systems->rules->moneyPerPop * systems->rules->multiplier);
  if (countHits && event->bloon == hitBloon) OnSuperMonkeyHit(event->damage);
}

void CGameScreen::OnSuperMonkeyHit(float damage) {
  hitDamage += damage;
  systems->bloons->hits->Show(hitBloon->GetPosition());
  while (hitDamage >= hitLimit) {
    for (size_t i = 0; i < hero->weapons.size(); i++) {
      if (!hero->weapons[i]) continue;
      CWeapon *weapon = hero->weapons[i]->GetWeapon();
      if (!weapon || weapon->kind != 198) continue;
      hero->SetTargetPoint(hitBloon->GetPosition());
      weapon->Fire();
    }
    hitDamage -= hitLimit;
  }
}

bool CGameScreen::IsLoaded() {
  CTowerFactory *f = systems->towerFactory;
  bool loaded = f->loaded;
  if (!loaded && f->ready) {
    f->Finish();
    f->ready = false;
  }
  return !loaded;
}

bool CGameScreen::IsReady() {
  bool ready = true;
  if (setup.coop) {
    Send(SNetworkEventData(8));
    ready = partnerReady;
  }
  data->unknown20 = ready;
  return ready;
}

void CGameScreen::OnTransitionDone() {
  Continue();
  NET(8)::Observe(systems->events);
}

double CGameScreen::WhenToStart() { return data->time + Now() * 0.5 * speed + 0.2f; }

void CGameScreen::OnButton(CBaseButton *button) {
  if (!button) return;
  if (button->name == "GenericConfirmNo") {
    if (lostIsQuit) systems->events->Dispatch(new CLostGameEvent(3));
    else systems->events->Dispatch(new CLostGameEvent(2));
  } else if (button->name == "GenericConfirmYes") {
    ContinueAlone();
  } else if (button->name == "BloonHuntPoppedQuit") {
    QuitBloonHunt();
  } else if (button->name == "BloonHuntPoppedContinue") {
    paused = false;
    CSettings::Get()->speed = 1;
  }
}

void CGameScreen::ContinueAlone() {
  setup.coop = false;
  int me = data->side;
  setup.side = 0;
  data->side = 0;
  for (unsigned i = 0; i < systems->towers->towers.size(); i++) {
    systems->towers->towers[i]->owner = setup.side;
    systems->towers->towers[i]->ResetWeapons();
    systems->towers->towers[i]->RefreshWeapons();
  }
  for (unsigned i = 0; i < systems->aircraft->towers.size(); i++) {
    systems->aircraft->towers[i]->owner = setup.side;
    systems->aircraft->towers[i]->ResetWeapons();
    systems->aircraft->towers[i]->RefreshWeapons();
  }
  data->AddCash(data->partnerCash);
  data->partnerCash = 0;
  systems->weaponFactory->Clear();
  systems->upgradeFactory->Clear();
  systems->towerFactory->Clear();
  systems->weaponFactory->ApplyProfile(profiles[me]);
  systems->towerFactory->ApplyProfile(profiles[me], 0);
  systems->upgradeFactory->ApplyProfile(profiles[me]);
  systems->towerFactory->ApplyProfile(profiles[me], 1);
}

void CGameScreen::On(CDisconnectGameEvent *event, bool *stop) {
  AddPopup(new CDisconnectGameEvent(*event));
  setup.coop = false;
  data->freeplayDecision = 2;
}

void CGameScreen::On(CMoneyUpdatedEvent *event, bool *stop) {
  if (setup.coop) moneyChanged = true;
}

ON(13) {
  if (setup.side) return;
  AS(SRequestStartRound);
  StartRound(PartnerIsBehind());
}

ON(15) {
  if (setup.side) return;
  SRequestFastForward *m = AS(SRequestFastForward);
  if ((m->fast && speed < 2) || (!m->fast && speed > 2)) ToggleFastForward();
}

ON(16) {
  SFastForward *m = AS(SFastForward);
  speed = m->fast ? 4 : 1;
  if (m->keep) fast = speed > 2;
  systems->events->Dispatch(new CFastForwardUpdated(speed > 2));
}

static inline double HalfPing() { return Now() * 0.5; }

ON(14) {
  if (PartnerIsBehind()) return;
  SHostStartingARound *m = AS(SHostStartingARound);
  if (!systems->rounds->AllWavesSpawned() || !systems->bloons->bloons.empty() || setup.kind == 3) return;
  data->SetTime(m->time + HalfPing());
  if (systems->rounds->round == 0 && setup.side != 0) systems->roundFactory->SeedAll(m->roundSeed);
  systems->rounds->StartNextRound();
  for (unsigned i = 0; i < systems->towers->towers.size(); i++) {
    CBaseTower *tower = systems->towers->towers[i];
    if (tower) tower->SeedAll(m->towerSeed);
  }
}

ON(35) {
  SOpponentCollectedCollectable *m = AS(SOpponentCollectedCollectable);
  CBaseTower *tower;
  if (m->aircraft) tower = systems->aircraft->Find(m->tower);
  else tower = systems->towers->Find(m->tower);
  if (!tower) return;
  Vec2 at = tower->GetPosition() + m->at;
  std::vector<CCollectableTask *> found;
  systems->tasks->FindTasksInRange(13, at, 50, &found);
  for (unsigned i = 0; i < found.size(); i++) {
    CCollectableTask *task = found[i];
    if (task->IsClaimable() && !task->IsCollected()) task->Collect();
  }
}

ON(19) {
  SOpponentConfirmBuiltATower *m = AS(SOpponentConfirmBuiltATower);
  for (unsigned i = 0; i < systems->towers->waiting.size(); i++) {
    CBaseTower *tower = systems->towers->waiting[i].tower;
    if (tower->id != m->tower) continue;
    if (m->valid) {
      systems->towers->waiting[i].wait = m->time;
    } else {
      if (tower->wasFree) systems->freeTowers->Give(tower->type);
      else if (tower->unknown19c) data->AddCash((unsigned)tower->unknown19c);
      else data->GiveFreeTower(tower->type);
      tower->sold = true;
      systems->towers->waiting[i].wait = -1;
    }
    return;
  }
}

ON(28) {
  SOpponentFlightPathChanged *m = AS(SOpponentFlightPathChanged);
  CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->tower));
  if (!a) return;
  if (a->flightMode == 1) {
    a->SetFlightPath(m->path, false);
  } else {
    Vec2 from = a->GetPosition();
    Vec2 to = a->GetPosition();
    a->SetPatrol(from, to);
    a->SetFlightMode(m->path);
  }
}

ON(8) {
  partnerRound = 0;
  partnerReady = true;
}

ON(31) {
  SOpponentMovementPositionChanged *m = AS(SOpponentMovementPositionChanged);
  CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->tower));
  if (!a) a = dynamic_cast<CAircraft *>(systems->aircraft->FindWaiting(m->tower));
  if (!a) return;
  Vec2 to = a->padTower->GetPosition() + m->to;
  a->SetFollowPoint(to);
}

ON(34) {
  SOpponentOverclock *m = AS(SOpponentOverclock);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (!tower) return;
  for (unsigned i = 0; i < tower->weapons.size(); i++) {
    if (!tower->weapons[i]) continue;
    CWeapon *weapon = tower->weapons[i]->GetWeapon();
    if (!weapon || weapon->kind != 181) continue;
    Overclock(systems, tower, weapon, m->to);
    return;
  }
}

ON(32) {
  SOpponentPatrolPositionChanged *m = AS(SOpponentPatrolPositionChanged);
  CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->tower));
  if (!a) return;
  Vec2 from = a->padTower->GetPosition() + m->from;
  Vec2 to = a->padTower->GetPosition() + m->to;
  a->patrolFrom = from;
  a->patrolTo = to;
  a->patrolLeg = 0;
}

ON(33) {
  SOpponentRedeploy *m = AS(SOpponentRedeploy);
  CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->tower));
  if (!a) return;
  a->lastFlightMode = a->flightMode;
  int carried = m->carried;
  Vec2 to = a->padTower->GetPosition() + m->to;
  a->carried = carried;
  a->redeployTo = to;
  a->unknown34c = a->unknown34d = false;
  a->unknown350 = 0;
  a->unknown358 = 0;
  a->redeploying = true;
  a->SetFlightMode(16);
}

ON(20) {
  SOpponentSoldATower *m = AS(SOpponentSoldATower);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (!tower) return;
  SellTower(tower);
  tower->sold = true;
}

ON(9) {
  SOpponentSyncRetrieved *m = AS(SOpponentSyncRetrieved);
  if (setup.kind == 3) return;
  data->SetLives(m->lives);
  if (data->lives > 0) return;
  data->lives = 0;
  if (over) return;
  int round = systems->rounds->round;
  SaveResult(round > 0 ? round - 1 : round, false);
  systems->events->Dispatch(new CLostGameEvent(0));
}

void CGameScreen::SendTowerUpgraded(CGameSystemPointers *systems, CBaseTower *tower) {
  unsigned seed = time(0);
  tower->SeedAll(seed);
  SendNetworkEvent(SOpponentUpgradedATower(tower->id, tower->level[0], tower->level[1], seed), systems->connection);
}

ON(21) {
  SOpponentUpgradedATower *m = AS(SOpponentUpgradedATower);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (!tower) tower = systems->towers->FindWaiting(m->tower);
  if (!tower) return;
  while (tower->level[0] < m->left) systems->towers->UpgradeTower(tower, 0, true);
  while (tower->level[1] < m->right) systems->towers->UpgradeTower(tower, 1, true);
  tower->SeedAll(m->seed);
}

ON(27) {
  SOpponentTowerTargetModeChanged *m = AS(SOpponentTowerTargetModeChanged);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (tower) tower->SetTargetMode(m->mode, true);
}

ON(30) {
  SOpponentTargetPositionChanged *m = AS(SOpponentTargetPositionChanged);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (!tower) tower = systems->towers->FindWaiting(m->tower);
  if (!tower) return;
  Vec2 to = tower->GetPosition() + m->to;
  tower->SetTargetPoint(to);
}

ON(17) {
  SOpponentRoundComplete *m = AS(SOpponentRoundComplete);
  if (m->round > partnerRound) partnerRound = m->round;
  CGameHudScreen_Phone *hud = dynamic_cast<CGameHudScreen_Phone *>(screens->Find("GameHudScreen"));
  if (hud) hud->ShowWaiting(PartnerIsBehind());
}

ON(29) {
  SOpponentUsedAbility *m = AS(SOpponentUsedAbility);
  CBaseTower *tower;
  if (m->aircraft) tower = systems->aircraft->Find(m->tower);
  else tower = systems->towers->Find(m->tower);
  if (!tower || m->slot >= tower->weapons.size() || !tower->weapons[m->slot]) return;
  CWeapon *weapon = tower->weapons[m->slot]->GetWeapon();
  if (weapon && weapon->kind != 172 && weapon->kind != 181) weapon->Activate(0);
}

ON(38) {
  if (over) return;
  SAllyGaveMoney *m = AS(SAllyGaveMoney);
  data->AddCash(m->money);
}

ON(40) { data->freeplayDecision = AS(SAllyFreeplayDecision)->decision; }

ON(39) { data->partnerCash = AS(SAllySentMoneyUpdate)->money; }

ON(42) {
  SGameNetTick *m = AS(SGameNetTick);
  data->partnerCash = m->money;
  SAllySentMoneyUpdate money(m->money);
  systems->events->Dispatch(new CGameNetworkEvent<(eNetworkEventType)39>(&money));
  for (unsigned i = 0; i < m->towers.size(); i++) {
    CBaseTower *tower = systems->towers->Find(m->towers[i].tower);
    if (!tower) tower = systems->towers->FindWaiting(m->towers[i].tower);
    if (!tower) continue;
    Vec2 to = tower->GetPosition() + m->towers[i].to;
    tower->SetTargetPoint(to);
  }
  for (unsigned i = 0; i < m->aircraft.size(); i++) {
    CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->aircraft[i].tower));
    if (!a) a = dynamic_cast<CAircraft *>(systems->aircraft->FindWaiting(m->aircraft[i].tower));
    if (!a) continue;
    Vec2 to = a->padTower->GetPosition() + m->aircraft[i].to;
    a->SetFollowPoint(to);
  }
}
