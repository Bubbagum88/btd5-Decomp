// The track of a map: a graph of lines, and paths through it. CSparseGraph, SGraphLink, CPath and
// the methods with a log message are named by the binary; the other names are ours.
#pragma once
#include "vec2.h"
#include <string.h>
#include <vector>

struct SGraphLink {
  SGraphLink();                // 0xa42c40
  int from, to;                // nodes
  int flags;                   // 1 always, 4 = a jump that adds no distance
  float length;                // from the end of one line to the start of the next
  int kind;                    // the bloon's move state on it
};

struct SGraphNode {
  SGraphNode() {}
  SGraphNode(const SGraphNode &o);  // 0xa43c50
  std::vector<Vec2> points;
  std::vector<float> lengths;  // +0x18, up to each point
  unsigned flags;              // +0x30, 4 = tunnel, 8 = under a bridge
};

class CSparseGraph {
public:
  CSparseGraph();                                                                // 0xa42c58
  ~CSparseGraph();                                                               // 0xa42c7c
  const SGraphNode *GetNode(unsigned node) const;                                // 0xa42dc4
  const SGraphLink &GetLink(const int &node, const int &link) const;             // 0xa42dfc
  const SGraphLink &GetNodeLinkTo(const int &from, const int &to) const;         // 0xa42e20
  const unsigned int GetNodeLinkCount(const int &node) const;                    // 0xa42edc
  const bool HasLinkTo(const int &from, const int &to) const;                    // 0xa42fac
  void AddNode(const SGraphNode &node);                                          // 0xa430bc
  void AddLink(const SGraphLink &link);                                          // 0xa432b8
  void AddLink(const int &from, const int &to, const int &flags, const int kind);  // 0xa432c8

  void Reverse();                                                                // 0xa434fc
  void Clear();                                                                  // 0xa43dfc

  unsigned GetNodeCount() const { return nodes.size(); }

  std::vector<SGraphNode> nodes;
  std::vector<std::vector<SGraphLink> > links;  // +0x18, by the node they start from
  SGraphLink none;             // +0x30
};

// A point on a path: which of its nodes and which point of that node. Or a link: from, to.
struct PathIndex {
  PathIndex() : a(-1), b(-1) {}
  void Clear() { memset(this, -1, sizeof(*this)); }
  PathIndex(int a_, int b_) : a(a_), b(b_) {}
  PathIndex &operator=(const PathIndex &o) {
    a = o.a;
    b = o.b;
    return *this;
  }
  bool operator==(const PathIndex &o) const { return a == o.a && b == o.b; }
  int a, b;
};

struct CPathPosition {
  CPathPosition();             // 0x90a59c
  Vec2 step;                   // between the points before and after
  Vec2 position;               // +0x8
  // +0x10, of the link, and 0x100 = at the end, 0x200 = between two points, 0x400 = in a tunnel,
  // 0x800 = under a bridge
  unsigned flags;
  float t;                     // +0x14, between the two points
  unsigned kind;               // +0x18, of the link, becomes the bloon's move state
  float distance;              // +0x1c
  float speed;                 // +0x20, scale on the link, used with flag 0x20
  PathIndex before, after;     // +0x24
  PathIndex link;              // +0x34
};

class CDebugLines;
class CPath {
public:
  CPath(CSparseGraph *graph);                                                    // 0x90a5b4
  ~CPath();                                                                      // 0x90a6dc
  // The point of the path closest to `to`.
  void FindClosest(const Vec2 &to, float &away, float &distance, Vec2 &step, bool notHidden) const;  // 0x90a7b0
  // The point closest to `to` where the path runs within `spread` degrees of `angle`.
  void FindClosest(const Vec2 &to, float angle, float spread, Vec2 &position, Vec2 &direction) const;  // 0x90aa7c
  float Length() const;        // 0x90adf0
  const Vec2 GetStartPosition() const;                                           // 0x90ae10
  CPathPosition GetPosition(const float &distance) const;  // 0x90ae74
  // The same, searched from the last position on.
  CPathPosition GetPosition(const float &distance, const CPathPosition &last) const;  // 0x90b240
  void SetNodes(const std::vector<int> &nodes);                                  // 0x90b80c

private:
  void Find(const float &distance, PathIndex &before, PathIndex &after, PathIndex &link) const;  // 0x90ad00
  void Find(const float &distance, const CPathPosition &last, PathIndex &before, PathIndex &after,
            PathIndex &link) const;                                              // 0x90b558

public:
  CSparseGraph *graph;
  std::vector<int> nodes;                    // +0x8
  std::vector<std::vector<float> > lengths;  // +0x20, distance at each point of each node
  bool drawn;                                // +0x38
  CDebugLines *lines;                        // +0x40
};
