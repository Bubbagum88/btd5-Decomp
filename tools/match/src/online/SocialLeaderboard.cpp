// Friends' and everyone's scores, as the server sends them.
// MATCH 0x3a9a20 _ZN18CSocialLeaderboardC2Ev
// MATCH 0x3a9ac8 _ZN5boost15recursive_mutexC2Ev
// MATCH 0x3a9b94 _ZN18CSocialLeaderboardD2Ev
// MATCH 0x3a9c20 _ZN18CSocialLeaderboardD0Ev
// MATCH 0x3a9c38 _ZN5boost11unique_lockINS_15recursive_mutexEED2Ev
// NEAR  0x3a9c58 _ZN18CSocialLeaderboard14ParseScoreJSONENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3aa208 _ZN18CSocialLeaderboard13ParseMapsJSONENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3aa824 _ZN18CSocialLeaderboard11ClearScoresEv
// MATCH 0x3aa87c _ZN18CSocialLeaderboard12HttpCompleteERK12SHttpRequest
// MATCH 0x3aabb0 _ZN18CSocialLeaderboard10HttpFailedERK12SHttpRequest
// MATCH 0x3aac84 _ZN5boost21thread_resource_errorC2EiPKc
// MATCH 0x3aace0 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorI6SScoreNS5_IS9_EEEEEENS_19__map_value_compareIS7_SC_NS_4lessIS7_EELb1EEENS5_ISC_EEE7destroyEPNS_11__tree_nodeISC_PvEE
// MATCH 0x3aad7c _ZNSt6__ndk16__treeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_4lessIS6_EENS4_IS6_EEE7destroyEPNS_11__tree_nodeIS6_PvEE
// MATCH 0x3aadc8 _ZN5boost11unique_lockINS_15recursive_mutexEE4lockEv
// MATCH 0x3ab530 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorI6SScoreNS5_IS9_EEEEEENS_19__map_value_compareIS7_SC_NS_4lessIS7_EELb1EEENS5_ISC_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSN_IJEEEEEENS_4pairINS_15__tree_iteratorISC_PNS_11__tree_nodeISC_PvEElEEbEERKT_DpOT0_
// MATCH 0x3ab600 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorI6SScoreNS5_IS9_EEEEEENS_19__map_value_compareIS7_SC_NS_4lessIS7_EELb1EEENS5_ISC_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISN_EERKT_
// MATCH 0x3ab714 _ZNSt6__ndk16vectorI6SScoreNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x3ab8b0 _ZNSt6__ndk114__split_bufferI6SScoreRNS_9allocatorIS1_EEED2Ev
#include "../loaders/json_reader.h"
#include "social_leaderboard.h"
#include "../net/assert_reporter.h"

#define SOURCE "Game/SocialLeaderboard.cpp"
namespace json_spirit {
bool read_string(const std::string &text, mValue &value);  // 0x88f040
}

CSocialLeaderboard::CSocialLeaderboard() {
  unknown20 = true;
  unknown90 = NULL;
  requests = 0;
  unknown98 = false;
  unknownC0 = 0;
}

CSocialLeaderboard::~CSocialLeaderboard() {}

// Not exact yet: the original has a second landing pad for the score.
void CSocialLeaderboard::ParseScoreJSON(std::string text) {
  try {
    json_spirit::mValue value;
    if (!json_spirit::read_string(text, value)) {
      REPORT(0xb1, "## CSocialLeaderboard: Cannot parse JSON data");
      return;
    }
    json_spirit::mObject object = value.get_obj();
    JSON_PropertyReader reader;
    reader.SetObject(object);
    std::string player = "";
    unsigned points = 0;
    std::string map = "";
    reader.TryRead(points, "score");
    reader.TryRead(player, "fbid");
    reader.TryRead(map, "map");
    SScore score;
    score.player = player;
    score.score = points;
    score.thousands = (int)points / 1000;
    if (!player.empty()) AddScore(map, score);
  } catch (...) {
  }
}

// Not exact yet: two registers are swapped.
void CSocialLeaderboard::AddScore(std::string map, SScore score) {
  boost::unique_lock<boost::recursive_mutex> lock(scoresMutex);
  std::vector<SScore> &all = scores[map];
  for (unsigned i = 0; i < all.size(); ++i) {
    SScore &old = all[i];
    if (old.player == score.player) {
      if (old.score < score.score) {
        old.score = score.score;
        old.thousands = score.thousands;
      }
      return;
    }
  }
  all.push_back(score);
}

void CSocialLeaderboard::ParseMapsJSON(std::string text) {
  try {
    json_spirit::mValue value;
    if (!json_spirit::read_string(text, value)) {
      REPORT(0xea, "## CSocialLeaderboard: Cannot parse JSON data");
      return;
    }
    json_spirit::mObject object = value.get_obj();
    JSON_PropertyReader reader;
    reader.SetObject(object);
    json_spirit::mObject results;
    reader.TryRead(results, "results");
    for (json_spirit::mObject::iterator it = results.begin(); it != results.end(); ++it) {
      std::string map = it->first;
      JSON_PropertyReader mapReader;
      json_spirit::mObject players = it->second.get_obj();
      for (json_spirit::mObject::iterator player = players.begin(); player != players.end(); ++player) {
        std::string id = player->first;
        unsigned points = player->second.get_uint64();
        SScore score;
        score.player = id;
        score.score = points;
        score.thousands = (int)points / 1000;
        if (score.player == "") REPORT(0x10c, "SCORE FOR EMPTY PLAYER ID");
        AddScore(map, score);
      }
    }
  } catch (...) {
  }
}

void CSocialLeaderboard::ClearScores() {
  boost::unique_lock<boost::recursive_mutex> lock(otherMutex);
  unknownA8.clear();
  unknownC0 = 0;
}

void CSocialLeaderboard::HttpComplete(const SHttpRequest &request) {
  std::string text(request.response.begin(), request.response.end());
  if (request.tag == "postscore") {
  } else if (request.tag == "getscore") {
    if (!request.response.empty()) ParseScoreJSON(text);
  } else if (request.tag.find("getMapsScores") != std::string::npos) {
    if (!request.response.empty()) ParseMapsJSON(text);
  }
  boost::unique_lock<boost::recursive_mutex> lock(scoresMutex);
  --requests;
}

void CSocialLeaderboard::HttpFailed(const SHttpRequest &request) {
  REPORT(0x18b, "## CSocialLeaderboard: Error (%s)", GetHttpErrorText(request).c_str());
  --requests;
  REPORT(0x18e, "Number of requests = %d", requests);
}
