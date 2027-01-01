// The contested territory's matches on Ninja Kiwi's servers.
// MATCH 0x731bc8 _ZN28CContestedTerritoriesManager19CreateMatchCallbackEPK7NKError7NKMatch
// NEAR  0x733654 _ZN28CContestedTerritoriesManager20ProcessPubSubMessageERK38NKResponsePubsubUserReadChannelMessageb
#include "battle_setup.h"
#include "cloud.h"
#include "logger.h"
#include "report.h"
#include <stdlib.h>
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
