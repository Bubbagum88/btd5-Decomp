// All paths of a track and the entrance that bloons use now.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "path_manager.h"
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
  for (size_t i = 0; i < modifiers.size(); ++i) modifiers[i]->OnBloonSpawned(*this, systems->rounds->round.Get());
}

void CPathManager::On(CRoundEndedEvent *event, bool *) {
  for (size_t i = 0; i < modifiers.size(); ++i) modifiers[i]->OnRoundEnd(*this, event->round);
}

void CPathManager::On(CRoundSetEvent *event, bool *) {
  for (size_t i = 0; i < modifiers.size(); ++i) modifiers[i]->OnRoundEnd(*this, event->round);
}

// A reversed track is played from its exits to its entrances.
bool CPathManager::Load(const std::string &name, const Vec2 &offset, bool reversed) {
  CBloonManager *bloons = systems->bloons;
  CJSONWrapper files(systems->files);
  if (!CSparseGraphHelper::Load(files, name + ".path", graph, offset, reversed)) return false;
  if (!reversed) {
    for (unsigned i = 0; i < graph.GetNodeCount(); ++i)
      if (graph.GetNode(i)->flags & 1) spawnNodes.push_back(i);
  } else {
    // The entrances in the order of the exits they led to.
    std::vector<unsigned> exits;
    for (unsigned i = 0; i < graph.GetNodeCount(); ++i)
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
      spawnNodes.push_back(at);
    }
  }
  for (unsigned i = 0; i < spawnNodes.size(); ++i) GetPath(spawnNodes[i]);
  spawnNode = 0;
  bloons->path = GetPath();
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
    Logger::Get().Log("Game/Objects/Maps/Paths/PathManager.cpp", __PRETTY_FUNCTION__, 0x12a,
                      "Node index %d is not a registered spawn node", index);
  }
}
