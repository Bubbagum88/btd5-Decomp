// All paths of a track. The class names, SetSpawnNode, OnRoundEnd and Create* are in the binary, the
// other method names are ours.
#pragma once
#include "events.h"
#include "json_reader.h"
#include "logger.h"
#include "path.h"
#include <map>
#include <random>
#include <time.h>

class CRoundSetEvent;
struct CGameSystemPointers;
class CPathManager;

// Changes where bloons enter.
class IPathModifier {
public:
  virtual ~IPathModifier() {}
  virtual void OnBloonSpawned(CPathManager &paths, const int &round) = 0;
  virtual void OnRoundEnd(CPathManager &paths, const int &round) = 0;
};

class CPathManager : public CObserver<CRoundEndedEvent>,
                     public CObserver<CRoundSetEvent>,
                     public CObserver<CBloonSpawnedEvent> {
public:
  CPathManager();                                            // 0x90bcc0
  virtual ~CPathManager();                                   // 0x90bdd8
  void Clear();                                              // 0x90bf2c
  void AddModifier(IPathModifier *modifier);                 // 0x90c0d4
  // The path and the distance on it closest to `to`, at most `most` away.
  bool FindClosest(const Vec2 &to, CPath *&path, float &distance, float most, bool notHidden) const;  // 0x90c154
  CPath *GetPath();                                          // 0x90c254, from the current entrance
  CPath *GetPath(const int &from, const int &to = -1, const bool &keep = true);  // 0x90c294
  CPath *GetReversedPath(const int &from, const int &to = -1);  // a new one each time
  CPath *GetKept(const int &from) const;
  virtual void On(CBloonSpawnedEvent *event, bool *stop);    // 0x90c494
  virtual void On(CRoundEndedEvent *event, bool *stop);      // 0x90c594
  virtual void On(CRoundSetEvent *event, bool *stop);        // 0x90c5f8
  bool Load(const std::string &name, const Vec2 &offset, bool reversed, bool bothWays);  // 0x90c6c0
  // The entrances of a graph, in the order of the exits they lead to when reversed.
  void FindSpawnNodes(CSparseGraph graph, std::vector<int> &out, bool reversed) const;
  void SetSpawnNode(const int &index);                       // 0x90cba0

  CGameSystemPointers *systems;                  // +0x30
  CSparseGraph graph;                      // +0x38
  CSparseGraph reversedGraph;              // +0x68, the other way around
  std::vector<int> spawnNodes;             // +0x98
  std::vector<int> reversedSpawnNodes;     // +0xb0
  int spawnNode;                           // +0xc8, index in spawnNodes
  std::map<int, CPath *> paths;            // +0xd0, by the node they start from
  std::vector<IPathModifier *> modifiers;  // +0xe8
};

// Uses the entrances in turn: a row for each round, the entries of a row for each bloon.
class CPatternedPathModifier : public IPathModifier {
public:
  CPatternedPathModifier(const std::vector<std::vector<int> > &p) : pattern(p), next(0) {}
  virtual ~CPatternedPathModifier() {}
  virtual void OnBloonSpawned(CPathManager &paths, const int &round) {
    if (pattern.empty()) return;
    const int row = round % pattern.size();
    if (pattern[row].size() > 1) {
      next = (next + 1) % pattern[row].size();
      paths.SetSpawnNode(pattern[row][next]);
    }
  }
  virtual void OnRoundEnd(CPathManager &paths, const int &round) {
    if (pattern.empty()) {
      Logger::Get().Log("Game/Objects/Maps/Paths/PatternedPathModifier.h", __PRETTY_FUNCTION__, 0x2b,
                        "Path modifier has no spawn pattern");
      return;
    }
    const int row = (round + 1) % pattern.size();
    if (!pattern[row].empty()) {
      next = 0;
      paths.SetSpawnNode(pattern[row][0]);
    }
  }

private:
  std::vector<std::vector<int> > pattern;  // +0x8
  int next;                                // +0x20
};

// Uses an entrance of the list at random for each bloon.
class CRandomisedPathModifier : public IPathModifier {
public:
  CRandomisedPathModifier(const std::vector<int> &pattern, unsigned seed);
  virtual ~CRandomisedPathModifier();
  virtual void OnBloonSpawned(CPathManager &paths, const int &round);
  virtual void OnRoundEnd(CPathManager &paths, const int &round);

private:
  std::mt19937 random;       // +0x8
  std::vector<int> pattern;  // +0x1390
  int index;                 // +0x13a8
};

class CPathModifierFactory {
public:
  CPathModifierFactory();                                                              // 0x90cfcc
  ~CPathModifierFactory();                                                             // 0x90d65c
  IPathModifier *const Create(const json_spirit::mObject &object, bool reversed) const;  // 0x90d664
  static IPathModifier *const CreateRandomisedPathModifier(const json_spirit::mObject &object, bool reversed);
  static IPathModifier *const CreatePatternedPathModifier(const json_spirit::mObject &object, bool reversed);  // 0x90d0d8

private:
  typedef IPathModifier *const (*Creator)(const json_spirit::mObject &, bool);
  std::map<std::string, Creator> creators;
};
