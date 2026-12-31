// Finds a path through the graph of a track. CDepthFirstPathFinder is in the binary, the rest are our names.
#pragma once
#include "path.h"

class IPathFinder {
public:
  virtual ~IPathFinder() {}
  virtual bool Find(const int &from, const int &to, CPath *path) = 0;
};

class CDepthFirstPathFinder : public IPathFinder {
public:
  CDepthFirstPathFinder(const CSparseGraph *graph);                // 0xa457bc
  virtual ~CDepthFirstPathFinder();                                // 0xa457d0
  // `to` = -1: to the first node without links, or whose first link leads to itself.
  virtual bool Find(const int &from, const int &to, CPath *path);  // 0xa457d8

private:
  bool Visit(const int &node, const int &to, std::vector<bool> &seen, std::vector<int> &next);  // 0xa45adc
  const CSparseGraph *graph;   // +0x8
};
