// The contested territory's matches on Ninja Kiwi's servers.
// MATCH 0x731bc8 _ZN28CContestedTerritoriesManager19CreateMatchCallbackEPK7NKError7NKMatch
// NEAR  0x731fb8 _ZN28CContestedTerritoriesManager16ReadHelloMessageENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_b
// NEAR  0x733654 _ZN28CContestedTerritoriesManager20ProcessPubSubMessageERK38NKResponsePubsubUserReadChannelMessageb
#include "battle_setup.h"
#include "account.h"
#include "special_events.h"
#include "event_base.h"
#include "profile.h"
#include "cloud.h"
#include "logger.h"
#include "report.h"
#include <stdlib.h>
#include <utility>
#include <time.h>

void CContestedTerritoriesManager::CreateMatchCallback(const NKError *error, NKMatch match) {
  creatingMatch = false;
  if (!error) {
    matchId = match.id;
    Reporter::Get()->SetFlag("CT Match ID", matchId);
    JoinMatch();
  } else {
    Logger::Get().Log("Game/Managers/ContestedTerritoriesManager.cpp", __PRETTY_FUNCTION__, 495,
                      "WARNING! Failed to create match!: %s", error->Description().c_str());
  }
}

void CContestedTerritoriesManager::ProcessPubSubMessage(const NKResponsePubsubUserReadChannelMessage &message,
                                                        const bool unknown) {
  if (message.type == 1001) {
    ReadHelloMessage(message.name, message.text, unknown);
  } else if (message.type == 1002) {
    ReadScoreMessage(message.name, atoi(message.text.c_str()), message.time, unknown);
  } else {
    Logger::Get().Log("Game/Managers/ContestedTerritoriesManager.cpp", __PRETTY_FUNCTION__, 684,
                      "Unknown CT pub sub message type %llu", message.type);
  }
  time_t time = message.time / 1000;
  char text[50];
  strftime(text, sizeof text, "%d-%m-%y %H:%M:%S", localtime(&time));
}

// One entry of the players of a contested territory: 0x50 bytes. The header calls the vector `attacks`.
struct SCTPlayer {
  std::string name;              // +0x0, from the hello message
  std::string text;              // +0x18, the text of the hello message
  int level;                     // +0x30, city level of the local player
  int unknown34;                 // +0x34, int of the account's user
  std::string unknown38;         // +0x38, string of the account's user
};

// Sent when the hello message is from the local player.
class CCTPlayerInfoUpdatedEvent : public IEvent {
public:
  explicit CCTPlayerInfoUpdatedEvent(std::string n) : name(std::move(n)) {}
  std::string name;
};

void CContestedTerritoriesManager::ReadHelloMessage(std::string name, std::string text, const bool unknown) {
  std::vector<SCTPlayer> &players = *reinterpret_cast<std::vector<SCTPlayer> *>(&attacks);
  int index = -1;
  if (!players.empty()) {
    for (size_t i = 0; i < players.size(); ++i)
      if (players[i].name == name) {
        index = (int)i;
        break;
      }
    if (index == -1)
      for (size_t i = 0; i < players.size(); ++i)
        if (players[i].name.size() == 0) {
          index = (int)i;
          break;
        }
  }
  if (index == -1 && !unknown) {
    Logger::Get().Log("Game/Managers/ContestedTerritoriesManager.cpp", __PRETTY_FUNCTION__, 527,
                      "Received hello message for player when we don't have any room for them");
    return;
  }
  SCTPlayer &player = players[index];
  player.name = name;
  player.text = text;
  Account &account = ServerClock::Get()->GetAccount();
  if (player.name != account.User().id) return;
  player.level = (int)systems->profile->CurrentCity().level.Get();
  player.unknown34 = *(const int *)((const char *)&account.User() + 0x80);
  player.unknown38 = *(const std::string *)((const char *)&account.User() + 0x30);
  systems->bus->Send(new CCTPlayerInfoUpdatedEvent(player.name));
}
