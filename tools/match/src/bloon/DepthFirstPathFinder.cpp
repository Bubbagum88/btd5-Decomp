// Finds a path through the graph of a track, always along the first links that lead there.
// MATCH 0x58a7fc _GLOBAL__sub_I_DepthFirstPathFinder.cpp
// MATCH 0x58a938 _ZN21CDepthFirstPathFinderC2EPK12CSparseGraph
// MATCH 0x58a948 _ZN21CDepthFirstPathFinderD2Ev
// MATCH 0x58a94c _ZN21CDepthFirstPathFinderD0Ev
// MATCH 0x58a950 _ZN21CDepthFirstPathFinder4FindERKiS1_P5CPath
// MATCH 0x58ac74 _ZN21CDepthFirstPathFinder5VisitERKiS1_RNSt6__ndk16vectorIbNS2_9allocatorIbEEEERNS3_IiNS4_IiEEEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "path_finder.h"

CDepthFirstPathFinder::CDepthFirstPathFinder(const CSparseGraph *g) : graph(g) {}
CDepthFirstPathFinder::~CDepthFirstPathFinder() {}

bool CDepthFirstPathFinder::Find(const int &from, const int &to, CPath *path) {
  if (from < 0 || from >= (int)graph->GetNodeCount()) return false;
  if (to < -1 || to >= (int)graph->GetNodeCount()) return false;
  std::vector<bool> seen(graph->GetNodeCount(), false);
  std::vector<int> next(graph->GetNodeCount(), -1);
  if (!Visit(from, to, seen, next)) return false;
  std::vector<int> nodes;
  int node = from;
  do {
    nodes.push_back(node);
    node = next[node];
  } while (node != -1);
  path->SetNodes(nodes);
  return true;
}

bool CDepthFirstPathFinder::Visit(const int &node, const int &to, std::vector<bool> &seen, std::vector<int> &next) {
  seen[node] = true;
  if (node == to || (to == -1 && (graph->GetNodeLinkCount(node) == 0 || graph->GetLink(node, 0).to == node))) return true;
  for (int i = 0; i < graph->GetNodeLinkCount(node); ++i) {
    if (graph->GetLink(node, i).flags & 1) {
      int to_ = graph->GetLink(node, i).to;
      if (!seen[to_] && Visit(to_, to, seen, next)) {
        next[node] = to_;
        return true;
      }
    }
  }
  return false;
}
