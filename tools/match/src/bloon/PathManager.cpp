// All paths of a track and the entrance that bloons use now.
// MATCH 0x558cf8 _GLOBAL__sub_I_PathManager.cpp
// MATCH 0x559244 _ZN12CPathManagerC2Ev
// MATCH 0x559300 _ZN12CPathManagerD2Ev
// MATCH 0x55946c _ZN12CPathManager5ClearEv
// MATCH 0x55957c _ZNSt6__ndk16vectorIP13IPathModifierNS_9allocatorIS2_EEED2Ev
// MATCH 0x559594 _ZNSt6__ndk13mapIiP5CPathNS_4lessIiEENS_9allocatorINS_4pairIKiS2_EEEEED2Ev
// MATCH 0x55959c _ZThn16_N12CPathManagerD1Ev
// MATCH 0x5595a4 _ZThn32_N12CPathManagerD1Ev
// MATCH 0x5595ac _ZN12CPathManagerD0Ev
// MATCH 0x5595c4 _ZThn16_N12CPathManagerD0Ev
// MATCH 0x5595e0 _ZThn32_N12CPathManagerD0Ev
// MATCH 0x5595fc _ZN12CPathManager11AddModifierEP13IPathModifier
// MATCH 0x559758 _ZNK12CPathManager11FindClosestERK4Vec2RP5CPathRffb
// MATCH 0x55986c _ZN12CPathManager7GetPathEv
// MATCH 0x5598a0 _ZN12CPathManager7GetPathERKiS1_RKb
// MATCH 0x559a7c _ZN12CPathManager15GetReversedPathERKiS1_
// MATCH 0x559b28 _ZN12CPathManager2OnEP18CBloonSpawnedEventPb
// MATCH 0x559b8c _ZThn32_N12CPathManager2OnEP18CBloonSpawnedEventPb
// MATCH 0x559bf0 _ZN12CPathManager2OnEP16CRoundEndedEventPb
// MATCH 0x559c48 _ZN12CPathManager2OnEP14CRoundSetEventPb
// MATCH 0x559ca0 _ZThn16_N12CPathManager2OnEP14CRoundSetEventPb
// MATCH 0x559cf8 _ZNK12CPathManager14FindSpawnNodesE12CSparseGraphRNSt6__ndk16vectorIiNS1_9allocatorIiEEEEb
// MATCH 0x55a188 _ZN12CPathManager4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK4Vec2bb
// MATCH 0x55a72c _ZN12CPathManager12SetSpawnNodeERKi
// MATCH 0x55a7bc _ZN9CObserverI14CRoundSetEventE7ReceiveEP6IEventPb
// MATCH 0x55a7fc _ZN9CObserverI14CRoundSetEventE11ManagerGoneEv
// MATCH 0x55a804 _ZN9CObserverI14CRoundSetEventE6HandleEPS0_
// MATCH 0x55a808 _ZN9CObserverI18CBloonSpawnedEventE7ReceiveEP6IEventPb
// MATCH 0x55a848 _ZN9CObserverI18CBloonSpawnedEventE11ManagerGoneEv
// MATCH 0x55a850 _ZN9CObserverI18CBloonSpawnedEventE6HandleEPS0_
// MATCH 0x55a854 _ZNSt6__ndk16vectorINS0_I10SGraphLinkNS_9allocatorIS1_EEEENS2_IS4_EEEC2ERKS6_
// MATCH 0x55a9c4 _ZNSt6__ndk16vectorI10SGraphNodeNS_9allocatorIS1_EEED2Ev
// MATCH 0x55aa5c _ZNSt6__ndk113__vector_baseI10SGraphNodeNS_9allocatorIS1_EEED2Ev
// MATCH 0x55aaf4 _ZN10SGraphNodeC2ERKS_
// MATCH 0x55ac28 _ZNSt6__ndk113__vector_baseINS_6vectorI10SGraphLinkNS_9allocatorIS2_EEEENS3_IS5_EEED2Ev
// MATCH 0x55aca4 _ZN9CObserverI14CRoundSetEventED2Ev
// MATCH 0x55ace0 _ZN9CObserverI14CRoundSetEventED0Ev
// MATCH 0x55ad1c _ZN9CObserverI14CRoundSetEventE2OnEPS0_Pb
// MATCH 0x55ad28 _ZN9CObserverI18CBloonSpawnedEventED2Ev
// MATCH 0x55ad64 _ZN9CObserverI18CBloonSpawnedEventED0Ev
// MATCH 0x55ada0 _ZN9CObserverI18CBloonSpawnedEventE2OnEPS0_Pb
// MATCH 0x55adac _ZNSt6__ndk16__treeINS_12__value_typeIiP5CPathEENS_19__map_value_compareIiS4_NS_4lessIiEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// MATCH 0x4b2b88 _ZNSt6__ndk16vectorIiNS_9allocatorIiEEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "path_manager.h"
#include "round_manager.h"
#include "bloon.h"
#include "bloon_manager.h"
#include "logger.h"
#include "path_finder.h"
#include "sparse_graph_helper.h"

// Also in game_event.h, with other bases.
class CRoundSetEvent : public IEvent {
public:
  int round;                   // +0x8
};

CPathManager::CPathManager() : spawnNode(-1) {}
CPathManager::~CPathManager() { Clear(); }

void CPathManager::Clear() {
  spawnNodes.clear();
  reversedSpawnNodes.clear();
  for (std::map<int, CPath *>::iterator i = paths.begin(); i != paths.end(); ++i) {
    if (i->second) {
      delete i->second;
      i->second = 0;
    }
  }
  paths.clear();
  for (std::vector<IPathModifier *>::iterator i = modifiers.begin(), end = modifiers.end(); i != end; ++i) {
    if (*i) {
      delete *i;
      *i = 0;
    }
  }
  modifiers.clear();
  spawnNode = -1;
}

void CPathManager::AddModifier(IPathModifier *modifier) {
  if (modifier && std::find(modifiers.begin(), modifiers.end(), modifier) == modifiers.end())
    modifiers.push_back(modifier);
}

bool CPathManager::FindClosest(const Vec2 &to, CPath *&path, float &distance, float most, bool notHidden) const {
  path = 0;
  for (std::map<int, CPath *>::const_iterator i = paths.begin(); i != paths.end(); ++i) {
    float away = 1e8f;
    float at = 0;
    Vec2 step(0, 0);
    i->second->FindClosest(to, away, at, step, notHidden);
    if (away < most) {
      distance = at;
      path = i->second;
      most = away;
    }
  }
  return path != 0;
}

CPath *CPathManager::GetPath() { return GetPath(spawnNodes[spawnNode]); }

inline CPath *CPathManager::GetKept(const int &from) const {
  std::map<int, CPath *>::const_iterator i = paths.find(from);
  if (i == paths.end()) return 0;
  return i->second;
}

CPath *CPathManager::GetPath(const int &from, const int &to, const bool &keep) {
  if (keep) {
    CPath *path = GetKept(from);
    if (path) return path;
  }
  CDepthFirstPathFinder finder(&graph);
  CPath *path = new CPath(&graph);
  if (finder.Find(from, to, path)) {
    if (keep) paths[from] = path;
  } else {
    delete path;
    path = 0;
  }
  return path;
}

void CPathManager::On(CBloonSpawnedEvent *, bool *) {
  for (size_t i = 0; i < modifiers.size(); ++i) modifiers[i]->OnBloonSpawned(*this, systems->rounds->GetRound());
}

void CPathManager::On(CRoundEndedEvent *event, bool *) {
  for (size_t i = 0; i < modifiers.size(); ++i) modifiers[i]->OnRoundEnd(*this, event->round);
}

void CPathManager::On(CRoundSetEvent *event, bool *) {
  for (size_t i = 0; i < modifiers.size(); ++i) modifiers[i]->OnRoundEnd(*this, event->round);
}

CPath *CPathManager::GetReversedPath(const int &from, const int &to) {
  CDepthFirstPathFinder finder(&reversedGraph);
  CPath *path = new CPath(&reversedGraph);
  if (!finder.Find(from, to, path)) {
    delete path;
    path = 0;
  }
  return path;
}

void CPathManager::FindSpawnNodes(CSparseGraph graph, std::vector<int> &out, bool reversed) const {
  if (!reversed) {
    for (int i = 0; i < graph.GetNodeCount(); ++i)
      if (graph.GetNode(i)->flags & 1) out.push_back(i);
  } else {
    std::vector<int> exits;
    for (int i = 0; i < graph.GetNodeCount(); ++i)
      if (graph.GetNode(i)->flags & 2) exits.push_back(i);
    for (unsigned i = 0; i < exits.size(); ++i) {
      unsigned at = exits[i];
      const SGraphNode *node = graph.GetNode(at);
      while (!(node->flags & 1)) {
        bool found = false;
        for (unsigned n = 0; !found && n < graph.GetNodeCount(); ++n) {
          // Only the first link of each node is looked at.
          for (unsigned l = 0; l < !found && graph.GetNodeLinkCount(n); ++l) {
            const SGraphLink &link = graph.GetLink(n, l);
            if (link.to == at) {
              at = link.from;
              node = graph.GetNode(at);
              found = true;
            }
          }
        }
      }
      out.push_back(at);
    }
  }
}

// A reversed track is played from its exits to its entrances.
bool CPathManager::Load(const std::string &name, const Vec2 &offset, bool reversed, bool bothWays) {
  CBloonManager *bloons = systems->bloons;
  CJSONWrapper files(systems->files);
  if (!CSparseGraphHelper::Load(files, name + ".path", graph, offset, reversed)) return false;
  FindSpawnNodes(graph, spawnNodes, reversed);
  if (bothWays) {
    if (!CSparseGraphHelper::Load(files, name + ".path", reversedGraph, offset, !reversed)) return false;
    FindSpawnNodes(reversedGraph, reversedSpawnNodes, !reversed);
  }
  for (unsigned i = 0; i < spawnNodes.size(); ++i) GetPath(spawnNodes[i]);
  spawnNode = 0;
  bloons->path = GetPath();
  if (bothWays) bloons->reversedPath = GetReversedPath(reversedSpawnNodes[0]);
  CObserver<CRoundEndedEvent>::Observe(systems->events);
  CObserver<CRoundSetEvent>::Observe(systems->events);
  CObserver<CBloonSpawnedEvent>::Observe(systems->events);
  return true;
}

void CPathManager::SetSpawnNode(const int &index) {
  if (index >= 0 && index < spawnNodes.size()) {
    CBloonManager *bloons = systems->bloons;
    spawnNode = index;
    bloons->path = GetPath();
  } else {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathManager.cpp", __PRETTY_FUNCTION__, 0x14f,
                      "Node index %d is not a registered spawn node", index);
  }
}
