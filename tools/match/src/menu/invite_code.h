// Asking a friend to a co-op game. CPrivateGameInterface, SPrivateGameReqData, Disconnect, ClosePanel, GetPlayerDetails,
// InviteCodeInterface and InviteCodeEvent are in the binary, the other names are ours.
#pragma once
#include <boost/function.hpp>
#include <deque>
#include <string>
#include <vector>
#include "../hud/events.h"

enum EInviteService { NO_SERVICE, GAME_CENTER, GOOGLE_PLAY = 3, STEAM, INVITE_CODE };
// A game of a friend that this player can join.
struct SPrivateGameReqData {
  SPrivateGameReqData() : service(NO_SERVICE), unknown34(true) {}
  std::string code, name;                          // name is on the card
  int service;                                     // +0x30, EInviteService
  bool unknown34;
};
typedef boost::function1<void, std::vector<std::string> > InviteCallback;

// One way to ask a friend. Works like CInviteService of src/coop/.
class CPrivateGameInterface {
public:
  CPrivateGameInterface(int k) { kind = k; unknown78 = false; }
  virtual ~CPrivateGameInterface() {}              // 0x706c38
  virtual void Invite(const std::string &text, const InviteCallback &then, int unknown) = 0;
  virtual void vf3() = 0;
  virtual bool IsConnected() = 0;
  virtual void Disconnect() = 0;
  virtual void ClosePanel() = 0;
  virtual std::string GetPlayerId() = 0;
  virtual bool vf8() { return false; }             // 0x706920
  virtual bool IsPlayerId(std::string id) {        // 0x706928, of this service
    return id.substr(0, GetCodePrefix().size()) == GetCodePrefix();
  }
  virtual SPrivateGameReqData GetPlayerDetails(std::string id) = 0;
  virtual std::string GetName() = 0;               // of the player
  virtual std::string GetInviteCode() = 0;
  virtual void *vf13() { return 0; }               // 0x706ad4
  virtual void ForgetGames() {                     // 0x706adc
    while (!games.empty()) games.pop_front();
  }
  virtual int GetKind() { return kind; }           // 0x706bd8, EInviteService
  virtual std::string GetCodePrefix() { return prefix; }  // 0x706be0, stands before a player's id

protected:
  std::deque<SPrivateGameReqData> games;                // +0x8, never filled by codes
  int kind;                                        // +0x38
  std::string prefix;                              // +0x40
  InviteCallback unknown58;
  bool unknown78;
};

class InviteCodeEvent : public IEvent {};

// The player sends a code of six letters to the friend.
class InviteCodeInterface : public CPrivateGameInterface, public CObserver<InviteCodeEvent> {
public:
  InviteCodeInterface(CEventManager *events);      // 0x705efc
  virtual ~InviteCodeInterface();                  // 0x70604c
  virtual void Invite(const std::string &text, const InviteCallback &then, int unknown);  // 0x706164
  virtual void vf3();                              // 0x7066e8
  virtual bool IsConnected() { return true; }      // 0x706910
  virtual void Disconnect() {}                          // 0x706918
  virtual void ClosePanel() {}                            // 0x70691c
  virtual std::string GetPlayerId();               // 0x7066ec
  virtual SPrivateGameReqData GetPlayerDetails(std::string id);  // 0x7067f8
  virtual std::string GetName();                   // 0x7068f8
  virtual std::string GetInviteCode();             // 0x706904
  virtual void On(InviteCodeEvent *event, bool *stop);  // 0x70640c

  void MakeCode(std::string &code);                // 0x7061b4

private:
  std::string name, code;                          // +0x90
  CEventManager *events;                           // +0xc0
  InviteCallback then;                             // +0xc8
};
