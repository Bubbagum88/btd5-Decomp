// Friends' and everyone's scores, as the server sends them. CSocialLeaderboard is in the binary, the member names are ours.
#pragma once
#include <map>
#include <set>
#include <string>
#include <vector>
#include <boost/thread/recursive_mutex.hpp>
#include "../proj/http.h"

struct SScore {
  SScore() {
    player = "";
    score = 0;
    thousands = 0;
  }
  std::string player;
  unsigned score;                                  // +0x18
  unsigned thousands;                              // score / 1000
};

class CSocialLeaderboard : public IHttpCallback {
public:
  CSocialLeaderboard();                                                   // 0x3a9a20
  virtual ~CSocialLeaderboard();                                          // 0x3a9b94
  virtual void HttpComplete(const SHttpRequest &request);                 // 0x3aa87c
  virtual void HttpFailed(const SHttpRequest &request);                   // 0x3aabb0
  void ParseScoreJSON(std::string text);                                  // 0x3a9c58
  void ParseMapsJSON(std::string text);                                   // 0x3aa208

private:
  void AddScore(std::string map, SScore score);                           // 0x3aa038
  void ClearScores();                                                     // 0x3aa824

  std::map<std::string, std::vector<SScore> > scores;                     // +0x8, by map
  bool unknown20;
  int requests;                                                           // +0x24, waiting for an answer
  boost::recursive_mutex scoresMutex, otherMutex;                         // +0x28
  std::vector<SHttpRequest> pending;                                      // +0x78
  void *unknown90;
  bool unknown98;
  void *unknownA0;
  std::set<std::string> unknownA8;
  int unknownC0;
};
