// How the two players of a co-op game find each other. CLegacyMatchmakingClient_BTD5, CNetworkMessage,
// CGameEventNetworkMessage and CLegacyNetworkQueue are in the binary, the other names are ours.
#pragma once
#include <boost/function.hpp>
#include <map>
#include <string.h>
#include <string>
#include <vector>
#include "../net/network_message.h"

class CEventManager;
class ILegacyConnection;

// src/net/ has the whole classes.
class CLegacyNetConnectionManager {
public:
  class IConnectionDelegate;
};
class CLegacyNetworkQueue {
public:
  void Send(const CNetworkMessage &message);        // 0x7cb2e8
  void Disconnect(bool unknown);                    // 0x7cb2ac, name is a guess
  CLegacyNetConnectionManager::IConnectionDelegate *GetLegacyConnectionDelegate();  // 0x7cb374, in the binary
};

void NetworkMessageTranslator(CEventManager *events, CNetworkMessage &message);  // 0x3b022c

// Friends of a service that the player can ask to a game: Game Center, Steam or by a code that they send themselves.
enum EInviteService { NO_SERVICE, GAME_CENTER, STEAM = 4, INVITE_CODE };
// A game of a friend that this player can join.
struct SPrivateGameReqData {
  SPrivateGameReqData() : service(NO_SERVICE), unknown34(true) {}
  std::string code, name;                          // name is on the card
  int service;                                     // +0x30, EInviteService
  bool unknown34;
};
// CPrivateGameInterface in the binary, src/menu/ has the whole class.
class CInviteService {
public:
  virtual ~CInviteService();
  virtual void Invite(const std::string &text, const boost::function1<void, std::vector<std::string> > &then, int unknown);  // slot 2
  virtual void vf3();
  virtual bool IsConnected();                      // slot 4
  virtual void Leave();                            // slot 5
  virtual void vf6();
  virtual std::string GetPlayerId();               // slot 7
  virtual void vf8();
  virtual void vf9();
  virtual SPrivateGameReqData GetGame(std::string id);  // slot 10
  virtual std::string GetName();                   // slot 11, of the player
  virtual std::string GetInviteCode();             // slot 12
  virtual void vf13();
  virtual void vf14();
  virtual int GetKind();                           // slot 15, EInviteService
  virtual std::string GetCodePrefix();             // slot 16, name is a guess, stands before a code that was typed in
};
typedef std::map<int, CInviteService *> InviteServices;
inline CInviteService *GetInviteService(InviteServices *services, int kind) {
  InviteServices::iterator i = services->find(kind);
  return i != services->end() ? i->second : 0;
}
std::string GetPlayerName(InviteServices *services);  // 0x5c4e30, of the first service that is connected, else "PLAYER"

class CLegacyMatchmakingClient_BTD5 {
public:
  enum EState { STATE_2 = 2, INVITING = 3, STATE_6 = 6, STATE_7, STATE_8, STATE_9, CONNECTED = 15, STATE_16 };
  CLegacyMatchmakingClient_BTD5(CLegacyNetworkQueue *queue, std::string unknown);  // 0x7b6d78
  virtual ~CLegacyMatchmakingClient_BTD5();
  void Start();                                    // 0x7b7414
  void FindStranger(unsigned gameTypes, float level);  // 0x7b75dc
  void HostGame(const std::string &playerId);      // 0x7b7a90
  void InvitePlayers(const std::string &playerId, const std::vector<std::string> &ids);  // 0x7b7d10
  void FindGames(const std::string &playerId, const boost::function1<void, std::vector<std::string> > &then);  // 0x7b81e0
  void JoinGame(const std::string &playerId, const std::string &code);  // 0x7b8484
  void Update(const float &dt);                    // 0x7b8590
  bool IsHost() const;                             // 0x7b8850
  ILegacyConnection *GetConnection() const;        // 0x7b89c8, 0 until both are there
  bool IsVersionUnsupported() const;               // 0x7b89e4
  bool Receive(CNetworkMessage &message);          // 0x7b8fa8, false if there is none

  char pad8[0xc8];
  int state;                                       // +0xd0, EState
  char padd4[0x164];
};
static_assert(sizeof(CLegacyMatchmakingClient_BTD5) == 0x238, "layout");
int GetStateText(const unsigned &state);           // 0x62e168, number of a text

class CNetMgr {
public:
  void SetConnectionDelegate(ILegacyConnection *connection, CLegacyNetConnectionManager::IConnectionDelegate *delegate);  // 0x7be184
};
extern CNetMgr *netMgr;                            // 0xbe88d8
