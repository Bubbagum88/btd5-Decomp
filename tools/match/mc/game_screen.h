// The screen of a battle and the screens that open over it. Class names are in the binary, other
// names are ours.
#pragma once
#include "status_effect.h"
#include "map.h"
#include "game_profile.h"
#include "game_setup.h"
#include "battle_setup.h"
#include "button_delegate.h"
#include "binary_heap.h"
#include <memory>
#include <string>

struct IScreenData {
  virtual ~IScreenData() {}
};
struct SInGameTowerSelectionData : public IScreenData {
  SInGameTowerSelectionData(CBaseTower *const &t, CWeapon *const &w) : tower(t), weapon(w) {}
  CBaseTower *tower;                  // +0x8
  CWeapon *weapon;                    // +0x10
};
class COverclockTowerTask;
struct STowerTargetScreenData : public IScreenData {
  STowerTargetScreenData(CBaseTower *const &t, COverclockTowerTask *k) : tower(t), task(k) {}
  CBaseTower *tower;                  // +0x8
  COverclockTowerTask *task;          // +0x10
};

// How the screens change.
struct ScreenChange {
  ScreenChange(int k) : kind(k) {}
  int kind;
  float unknown4;
};
class CBaseScreen {
public:
  virtual ~CBaseScreen();
  CBaseScreen *Find(const std::string &name);  // 0xb70f98
  void Close(CBaseScreen *screen);    // 0xb710b4
  void Open(CBaseScreen *screen, const IScreenData &data, const ScreenChange &change, float time);  // 0xb71388

  CTextureManager *textures;          // +0x8
  char pad10[0x28];
  class CScreenManager *screens;      // +0x38
  char pad40[0x10];
  class CTransitions *transitions;       // +0x50
  char pad58[8];
  class CUserService *user;           // +0x60
  char pad68[0x50];
  class CLoc *texts;                  // +0xb8
  char padc0[8];
  CEventManager *events;              // +0xc8
  char padd0[0x40];
  unsigned flags;                     // +0x110
  char pad114[0x44];
};
class CBloonsBaseScreen : public CBaseScreen {
public:
  virtual void Uninit();
  double GetPing() const;             // 0xa4c460, the mean of the last ones, to the other player and back
  BattleSystems *systems;             // +0x158
  std::vector<double> pings;          // +0x160
  char pad178[0x10];
};
class CFastForwardUpdated : public IEvent {
public:
  CFastForwardUpdated(bool a, bool b, bool c) : on(a), wanted(b), allowed(c) {}
  bool on;                                         // +0x8
  bool wanted;                                     // +0x9, starts with the next round
  bool allowed;                                    // +0xa, not in Apopalypse
};
class CBloonPoppedEvent;
class CRoundStartedEvent;
class CRoundEndedEvent;
// Shows which bloon the player chose. The name is ours.
class CTargetMark : public CBasePositionableObject {
public:
  void *unknownc8;
  bool shown;                         // +0xd0
};
// Something that has to load before a change of screens. The class name is in the binary.
class ITransitionLoader {
public:
  virtual ~ITransitionLoader() {}
  virtual bool IsLoaded() = 0;
  virtual bool IsWaiting() = 0;
  virtual void OnChanged() = 0;
  virtual bool Unknown5() = 0;
};
// What another player's game sends.
struct __attribute__((visibility("default"))) SNetworkEventData {
  SNetworkEventData(int k = 0) : kind(k) {}
  virtual ~SNetworkEventData() {}
  int kind;                           // +0x8
};
class CNetworkEvent : public IEvent {
public:
  CNetworkEvent(int k, SNetworkEventData *d) : kind(k), data(d) { d->kind = k; }
  template <class T> T *Get() const { return dynamic_cast<T *>(data); }
  int kind;                           // +0x8
  SNetworkEventData *data;            // +0x10
};
enum eNetworkEventType {};
template <eNetworkEventType T> class CGameNetworkEvent : public CNetworkEvent {
public:
  CGameNetworkEvent(SNetworkEventData *d) : CNetworkEvent(T, d) {}
};
typedef CGameNetworkEvent<(eNetworkEventType)8> CNetEvent8;    // not traced
typedef CGameNetworkEvent<(eNetworkEventType)9> CNetSync;
typedef CGameNetworkEvent<(eNetworkEventType)13> CNetStartRound;
typedef CGameNetworkEvent<(eNetworkEventType)14> CNetRoundStarts;
typedef CGameNetworkEvent<(eNetworkEventType)15> CNetAskFastForward;
typedef CGameNetworkEvent<(eNetworkEventType)16> CNetFastForward;
typedef CGameNetworkEvent<(eNetworkEventType)17> CNetRoundComplete;
typedef CGameNetworkEvent<(eNetworkEventType)18> CNetTowerBuilt;
typedef CGameNetworkEvent<(eNetworkEventType)19> CNetTowerConfirmed;
typedef CGameNetworkEvent<(eNetworkEventType)20> CNetTowerSold;
typedef CGameNetworkEvent<(eNetworkEventType)21> CNetTowerUpgraded;
typedef CGameNetworkEvent<(eNetworkEventType)27> CNetTargetMode;
typedef CGameNetworkEvent<(eNetworkEventType)28> CNetFlightPath;
typedef CGameNetworkEvent<(eNetworkEventType)29> CNetAbility;
typedef CGameNetworkEvent<(eNetworkEventType)30> CNetAim;
typedef CGameNetworkEvent<(eNetworkEventType)31> CNetMoved;
typedef CGameNetworkEvent<(eNetworkEventType)32> CNetPatrol;
typedef CGameNetworkEvent<(eNetworkEventType)33> CNetRedeploy;
typedef CGameNetworkEvent<(eNetworkEventType)34> CNetOverclock;
typedef CGameNetworkEvent<(eNetworkEventType)35> CNetCollected;
typedef CGameNetworkEvent<(eNetworkEventType)38> CNetGaveMoney;
typedef CGameNetworkEvent<(eNetworkEventType)39> CNetMoney;
typedef CGameNetworkEvent<(eNetworkEventType)40> CNetFreeplay;
typedef CGameNetworkEvent<(eNetworkEventType)42> CNetTick;

// Popups that wait for the end of the round, the highest kind first.
typedef DTS::binary_heap_ordered<CPopupEvent *, unsigned long long, std::vector<std::pair<CPopupEvent *, unsigned long long> > > PopupQueue;

class CGameScreen : public CBloonsBaseScreen,
                    public IButtonDelegate,
                    public CObserver<CBloonPoppedEvent>,
                    public CObserver<CBloonEscapedEvent>,
                    public CObserver<CRoundStartedEvent>,
                    public CObserver<CRoundEndedEvent>,
                    public CObserver<CAutoRoundStartUpdatedEvent>,
                    public CObserver<CGiveMoneyEvent>,
                    public CObserver<CGiveLivesEvent>,
                    public CObserver<CTowerUnlockedEvent>,
                    public CObserver<CTowerLeveledUpEvent>,
                    public CObserver<CTipPopupEvent>,
                    public CObserver<CLostGameEvent>,
                    public CObserver<CWonGameEvent>,
                    public CObserver<CTowerPurchaseAgentEvent>,
                    public CObserver<CMoneyUpdatedEvent>,
                    public CObserver<CGameTutorialPopupOpenEvent>,
                    public CObserver<CAchievementCompleteEvent>,
                    public CObserver<CBlockAutoStartRound>,
                    public CObserver<CAbilityFiredEvent>,
                    public CObserver<CBloonDamagedEvent>,
                    public ITransitionLoader,
                    public CObserver<CBloonStunProjectileEvent>,
                    public CObserver<CDisconnectGameEvent>,
                    public CObserver<CNetAskFastForward>,
                    public CObserver<CNetFastForward>,
                    public CObserver<CNetStartRound>,
                    public CObserver<CNetRoundStarts>,
                    public CObserver<CNetTowerBuilt>,
                    public CObserver<CNetCollected>,
                    public CObserver<CNetTowerConfirmed>,
                    public CObserver<CNetFlightPath>,
                    public CObserver<CNetEvent8>,
                    public CObserver<CNetMoved>,
                    public CObserver<CNetOverclock>,
                    public CObserver<CNetPatrol>,
                    public CObserver<CNetRedeploy>,
                    public CObserver<CNetTowerSold>,
                    public CObserver<CNetSync>,
                    public CObserver<CNetTargetMode>,
                    public CObserver<CNetAim>,
                    public CObserver<CNetTowerUpgraded>,
                    public CObserver<CNetAbility>,
                    public CObserver<CNetGaveMoney>,
                    public CObserver<CNetFreeplay>,
                    public CObserver<CNetMoney>,
                    public CObserver<CNetRoundComplete>,
                    public CObserver<CNetTick> {
public:
  virtual ~CGameScreen();
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);                       // 0xae3968
  virtual void HandleEvent(CBloonEscapedEvent *event, bool &stop);                      // 0xae4340
  virtual void HandleEvent(CRoundStartedEvent *event, bool &stop);                      // 0xae34a4
  virtual void HandleEvent(CRoundEndedEvent *event, bool &stop);                        // 0xae1c4c
  virtual void HandleEvent(CAutoRoundStartUpdatedEvent *event, bool &stop);             // 0xae3830
  virtual void HandleEvent(CGiveMoneyEvent *event, bool &stop);                         // 0xae4248
  virtual void HandleEvent(CGiveLivesEvent *event, bool &stop);                         // 0xae42a0
  virtual void HandleEvent(CTowerUnlockedEvent *event, bool &stop);                     // 0xae47a0
  virtual void HandleEvent(CTowerLeveledUpEvent *event, bool &stop);                    // 0xae48c4
  virtual void HandleEvent(CTipPopupEvent *event, bool &stop);                          // 0xae49ec
  virtual void HandleEvent(CLostGameEvent *event, bool &stop);                          // 0xae4b08
  virtual void HandleEvent(CWonGameEvent *event, bool &stop);                           // 0xae4cbc
  virtual void HandleEvent(CTowerPurchaseAgentEvent *event, bool &stop);                // 0xae4e44
  virtual void HandleEvent(CGameTutorialPopupOpenEvent *event, bool &stop);             // 0xae4e4c
  virtual void HandleEvent(CAchievementCompleteEvent *event, bool &stop);               // 0xae504c
  virtual void HandleEvent(CBlockAutoStartRound *event, bool &stop);                    // 0xae5c5c
  virtual void HandleEvent(CAbilityFiredEvent *event, bool &stop);                      // 0xae5c6c
  virtual void HandleEvent(CBloonDamagedEvent *event, bool &stop);                      // 0xae4010
  virtual void HandleEvent(CBloonStunProjectileEvent *event, bool &stop);               // 0xae4128
  virtual bool IsLoaded();            // 0xae55dc
  virtual bool IsWaiting();                 // 0xae5688, a name of ours is missing
  virtual void OnChanged();           // 0xae56e0
  virtual bool Unknown5() { return false; }  // 0xae9fa4
  virtual void OnButton(CSpriteButton *button);  // 0xae5818
  virtual void HandleEvent(CDisconnectGameEvent *event, bool &stop);                    // 0xae5a58
  virtual void HandleEvent(CMoneyUpdatedEvent *event, bool &stop);                      // 0xae5c34
  virtual void HandleEvent(CNetStartRound *event, bool &stop);                          // 0xae5f04
  virtual void HandleEvent(CNetAskFastForward *event, bool &stop);                      // 0xae5fb4
  virtual void HandleEvent(CNetFastForward *event, bool &stop);                         // 0xae6098
  virtual void HandleEvent(CNetRoundStarts *event, bool &stop);                         // 0xae6210
  virtual void HandleEvent(CNetTowerBuilt *event, bool &stop);                          // 0xae6418
  virtual void HandleEvent(CNetCollected *event, bool &stop);                           // 0xae67d8
  virtual void HandleEvent(CNetTowerConfirmed *event, bool &stop);                      // 0xae6950
  virtual void HandleEvent(CNetFlightPath *event, bool &stop);                          // 0xae6a98
  virtual void HandleEvent(CNetEvent8 *event, bool &stop);                              // 0xae6ba4
  virtual void HandleEvent(CNetMoved *event, bool &stop);                               // 0xae6bbc
  virtual void HandleEvent(CNetOverclock *event, bool &stop);                           // 0xae6cd4
  virtual void HandleEvent(CNetPatrol *event, bool &stop);                              // 0xae705c
  virtual void HandleEvent(CNetRedeploy *event, bool &stop);                            // 0xae7144
  virtual void HandleEvent(CNetTargetMode *event, bool &stop);                          // 0xae77cc
  virtual void HandleEvent(CNetTowerUpgraded *event, bool &stop);                       // 0xae7654
  virtual void HandleEvent(CNetTowerSold *event, bool &stop);                           // 0xae7228
  virtual void HandleEvent(CNetSync *event, bool &stop);                                // 0xae7304
  virtual void HandleEvent(CNetAim *event, bool &stop);                                 // 0xae78b4
  virtual void HandleEvent(CNetAbility *event, bool &stop);                             // 0xae7a34
  virtual void HandleEvent(CNetGaveMoney *event, bool &stop);                           // 0xae7af0
  virtual void HandleEvent(CNetFreeplay *event, bool &stop);                            // 0xae7ba0
  virtual void HandleEvent(CNetMoney *event, bool &stop);                               // 0xae7c30
  virtual void HandleEvent(CNetRoundComplete *event, bool &stop);                       // 0xae7994
  virtual void HandleEvent(CNetTick *event, bool &stop);                                // 0xae7cc8

  virtual void Uninit();              // 0xad98d4
  void ShowSmoke(CBaseTower *t);      // 0xae19f4
  void ToggleSpeed();                 // 0xadc99c
  void StartRound(bool ahead);        // 0xade614
  double GetNetTime() const;          // 0xae57c4, when the other player has what happens now
  void SendSpeed(bool on) { systems->events->Send(new CFastForwardUpdated(on, wasFast, packet.gameMode != 1)); }
  void SetupGame(const SGameScreenPacket &packet, bool resumed);  // 0xad7b28
  void RestartRound();                // 0xad892c, a guess
  void ResetGame();                   // 0xad80e4
  void LoadMap(std::string name, int unknown, bool resumed, bool reversed);  // 0xad8b54
  void SetupGameRules(const SGameScreenPacket &packet);  // 0xad8f08
  void MakeProfile();                 // 0xad93cc
  void OpenHud(const SGameScreenPacket &packet);  // 0xad96d8
  void StartMusic();                  // 0xad979c

  GameSystems *Game() const { return reinterpret_cast<GameSystems *>(systems); }  // the same object with other members

  RoundManager *Rounds() const { return reinterpret_cast<RoundManager *>(systems->rounds); }

  bool ready;                         // +0x4d0
  bool reversed;                      // +0x4d1
  bool unknown4d2, unknown4d3;
  SGameScreenPacket packet;           // +0x4d8
  char pad610[8];
  float speed;                        // +0x618, 4 while fast forward is on
  bool fast;                          // +0x61c
  bool wasFast;                       // +0x61d, starts fast forward with the round
  bool keepsFast;                     // +0x61e
  bool over;                          // +0x61f
  bool losesLives;                    // +0x620, after some time
  float livesTimer;                   // +0x624
  std::string unknown628;
  float pierceTimer, cooldownTimer;   // +0x640, how long an ability changes the towers
  float cooldownScale;                // +0x648
  char pad64c[0xc];
  bool bossBattle;                    // +0x658
  bool bossDead;                      // +0x659
  bool roundRuns;                     // +0x65a
  std::shared_ptr<void> unknown660;
  char pad670[8];
  CVec2 mapOffset;                    // +0x678
  CBasePositionableObject *frame;     // +0x680, holds the picture beside the map on wide screens
  CMap *map;                          // +0x688
  CGameRules *rules;                  // +0x690
  SGameSetup *setup;                  // +0x698
  std::unique_ptr<CGameProfile> profile;  // +0x6a0
  char pad6a8[8];
  CBloon *target;                     // +0x6b0
  CCompoundSprite *bossDeath;         // +0x6b8
  CCompoundSprite *unknown6c0;
  CCompoundSprite *bossDeathSprite;   // +0x6c8
  char pad6d0[8];
  CTargetMark *targetMark;            // +0x6d8
  int pad6e0;
  unsigned bossType;                  // +0x6e4
  std::vector<CBasePositionableObject *> unknown6e8;
  std::vector<CCompoundSprite *> objects;  // +0x700, effects that play once
  std::vector<class CParticleEmitter *> emitters;  // +0x718
  CBasePositionableObject *unknown730, *unknown738;
  char pad740[8];
  bool unknown748;
  int opponentRound;                  // +0x74c
  int unknown750;
  bool unknown754;
  int effect;                         // +0x758
  unsigned unknown75c;                // +0x75c, flags
  CBaseTower *crateTower;             // +0x760, builds what the player gets from supply crates
  CBasePositionableObject *unknown768;
  PopupQueue popups;                  // +0x770
};
class CGameHudScreen : public CBaseScreen {
public:
  virtual void vf2() = 0;
  virtual void vf3() = 0;
  virtual void vf4() = 0;
  virtual void vf5() = 0;
  virtual void vf6() = 0;
  virtual void vf7() = 0;
  virtual void vf8() = 0;
  virtual void vf9() = 0;
  virtual void vf10() = 0;
  virtual void vf11() = 0;
  virtual void vf12() = 0;
  virtual void vf13() = 0;
  virtual void vf14() = 0;
  virtual void vf15() = 0;
  virtual void vf16() = 0;
  virtual void vf17() = 0;
  virtual void vf18() = 0;
  virtual void vf19() = 0;
  virtual void vf20() = 0;
  virtual void vf21() = 0;
  virtual void vf22() = 0;
  virtual void vf23() = 0;
  virtual void vf24() = 0;
  virtual void vf25() = 0;
  virtual void vf26() = 0;
  virtual void vf27() = 0;
  virtual void OpenTowerSelection() = 0;           // slot 28
};
class CTowerSelectionScreen : public CBaseScreen {
public:
  virtual ~CTowerSelectionScreen();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void vf25();
  virtual void vf26();
  virtual void vf27();
  virtual void Place(int type, CVec2 at, const std::string &icon);  // slot 28
};
class CScreenManager : public CBaseScreen {};
struct GameSettings {
  static GameSettings *Get();                      // 0xbbfe2c
  int width, height;
  char pad8[0x24];
  float scale;                                     // +0x2c, from the units of the game's files
  char pad30[0x10];
  int unknown40;                                   // 0 = phone, 1 = iPad
  char pad44[8];
  int wideWidth;                                   // +0x4c
};
CBaseScreen *CreateScreen(const std::string &name, int unknown, BattleSystems *systems);  // 0xa4cb2c
