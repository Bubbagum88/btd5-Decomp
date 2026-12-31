// The screen to join a friend's co-op game, CoopJoinGameScreen.cpp. The class name is in the binary, the other names are ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "available_games.h"
#include "game_packet.h"
#include "matchmaking.h"
#include "network_events.h"
#include "popup.h"
#include "spinner.h"

class CCoopJoinGameScreen : public CPopupScreenBase,
                            public CObserver<CGameNetworkEvent<NETWORK_EVENT_1> >,
                            public CObserver<InviteCodeSetEvent>,
                            public ICoopEnterCodeScreenDelegate {
public:
  CCoopJoinGameScreen(CGameSystemPointers *systems);
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void Update(const float &dt);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void On(CGameNetworkEvent<NETWORK_EVENT_1> *event, bool *stop);
  virtual void OnCodeChanged(const std::string &code);
  virtual void OnCodeEntered(const std::string &code);
  virtual void On(InviteCodeSetEvent *event, bool *stop);

private:
  struct SService {
    SService(int k, const std::string &i, int t) : kind(k), icon(i), text(t) {}
    int kind;                                      // EInviteService
    std::string icon;
    int text;
  };
  struct SChoice {
    SChoice() : id(""), cycle(-1) {}
    std::string id;
    int cycle;                                     // -1 = none
  };
  typedef std::map<int, CMainButton *> Buttons;

  void CheckMatchMaking(const float &dt);
  SGameScreenPacket *GetGamePacket();
  void ChooseService(int kind);
  void ShowAvailableGames(int);
  void OnGamesFound(std::vector<std::string> ids);
  void SendPlayerInfo();
  void StartGame();
  void AskForUpdate(int);
  void ShowTimeout(int);
  void ShowEnterCode(int);
  void ShowWaiting(int);
  void ShowNotConnected(int);
  void Reset() {
    if (client) {
      delete client;
      client = 0;
    }
    queue->Disconnect(true);
    if (CInviteService *service = GetInviteService(inviteServices, game.service)) service->Leave();
    hasSearched = false;
    isConnected = false;
    hasStarted = false;
    hasSentInfo = false;
    hasOtherInfo = false;
    isHost = false;
    game.code = "";
  }

  CLegacyMatchmakingClient_BTD5 *client;           // +0x428
  int lastState;                                   // +0x430, not set by the constructor
  CTextObject *status;                             // +0x438
  float timeLeft, searchIn;                        // +0x440, seconds
  unsigned short searches;                         // +0x448, that found nothing
  std::vector<SPrivateGameReqData> games;               // +0x450
public:
  SPrivateGameReqData game;                             // +0x468, that was chosen, CCoopAvailableGameScreen sets it

private:
  bool hasSearched, asksForUpdate, isConnected;    // +0x4a0
  bool hasStarted, hasSentInfo, hasOtherInfo;      // +0x4a3
  bool isHost;                                     // +0x4a6
  std::string enteredCode;                         // +0x4a8
  Buttons buttons;                                 // +0x4c0, by EInviteService
  CBasePositionableObject *row, *waiting;          // +0x4d8
  float unknown4e8;
  bool retries;                                    // +0x4ec
  std::string track;                               // +0x4f0
  SSendingPlayerInfo other;                        // +0x508
  int serviceKind;                                 // +0x630, EInviteService
  SChoice preferredMonkey, monkeyTeam;             // +0x638
};
