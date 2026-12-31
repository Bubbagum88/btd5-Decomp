// The graph of track pieces of a map. Source file name and method names from its log messages.
// MATCH 0xa42c40 _ZN10SGraphLinkC2Ev
// MATCH 0xa42c58 _ZN12CSparseGraphC2Ev
// MATCH 0xa42c7c _ZN12CSparseGraphD2Ev
// MATCH 0xa42dc4 _ZNK12CSparseGraph7GetNodeEj
// MATCH 0xa42dfc _ZNK12CSparseGraph7GetLinkERKiS1_
// MATCH 0xa42e20 _ZNK12CSparseGraph13GetNodeLinkToERKiS1_
// MATCH 0xa42edc _ZNK12CSparseGraph16GetNodeLinkCountERKi
// MATCH 0xa42fac _ZNK12CSparseGraph9HasLinkToERKiS1_
// MATCH 0xa430bc _ZN12CSparseGraph7AddNodeERK10SGraphNode
// MATCH 0xa432b8 _ZN12CSparseGraph7AddLinkERK10SGraphLink
// MATCH 0xa43c50 _ZN10SGraphNodeC2ERKS_
// MATCH 0xa432c8 _ZN12CSparseGraph7AddLinkERKiS1_S1_i
// MATCH 0xa434fc _ZN12CSparseGraph7ReverseEv
// MATCH 0xa43dfc _ZN12CSparseGraph5ClearEv
// MATCH 0x65e4f0 _ZNSt6__ndk16vectorI10SGraphLinkNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x65e68c _ZNSt6__ndk16vectorI5CVec2NS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0xa441b8 _ZNSt6__ndk16vectorINS0_I10SGraphLinkNS_9allocatorIS1_EEEENS2_IS4_EEE21__push_back_slow_pathIS4_EEvOT_
// MATCH 0xa443f4 _ZNSt6__ndk16vectorI10SGraphNodeNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0xa446c0 _ZNSt6__ndk16vectorIfNS_9allocatorIfEEE6assignIPfEENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIfNS_15iterator_traitsIS7_E9referenceEEE5valueEvE4typeES7_S7_
// MATCH 0xa44858 _ZNSt6__ndk16vectorINS0_I10SGraphLinkNS_9allocatorIS1_EEEENS2_IS4_EEE6assignIPS4_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS4_NS_15iterator_traitsISA_E9referenceEEE5valueEvE4typeESA_SA_
// MATCH 0xa44ac4 _ZNSt6__ndk16vectorINS0_I10SGraphLinkNS_9allocatorIS1_EEEENS2_IS4_EEE18__construct_at_endIPS4_EENS_9enable_ifIXsr21__is_forward_iteratorIT_EE5valueEvE4typeESA_SA_m
// MATCH 0xa44c00 _ZNSt6__ndk16vectorI10SGraphLinkNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
#include "path.h"
#include "logger.h"

#define FILE_NAME "Game/Objects/Maps/Paths/Graph/SparseGraph.cpp"

SGraphLink::SGraphLink() : from(-1), to(-1), flags(0), kind(1) {}

SGraphNode::SGraphNode(const SGraphNode &o) : points(o.points), lengths(o.lengths), flags(o.flags) {}

CSparseGraph::CSparseGraph() {}

CSparseGraph::~CSparseGraph() {}

const SGraphNode *CSparseGraph::GetNode(unsigned node) const { return node < nodes.size() ? &nodes[node] : 0; }

const SGraphLink &CSparseGraph::GetLink(const int &node, const int &link) const { return links[node][link]; }

const SGraphLink &CSparseGraph::GetNodeLinkTo(const int &from, const int &to) const {
  for (unsigned long i = 0; i < links[from].size(); ++i)
    if (links[from][i].to == to) return links[from][i];
  Logger::Get().Log(FILE_NAME, "const SGraphLink &CSparseGraph::GetNodeLinkTo(const int &, const int &) const", 0x4f,
                    "Failed to find a node link from %d to %d", from, to);
  return none;
}

const unsigned int CSparseGraph::GetNodeLinkCount(const int &node) const {
  if (node < 0 || node >= links.size()) {
    Logger::Get().Log(FILE_NAME, "const unsigned int CSparseGraph::GetNodeLinkCount(const int &) const", 0x59,
                      "Node Index (%d) Out Of Range (%d)", node, links.size());
    return 0;
  }
  return links[node].size();
}

const bool CSparseGraph::HasLinkTo(const int &from, const int &to) const {
  if (from < 0 || from >= links.size()) {
    Logger::Get().Log(FILE_NAME, "const bool CSparseGraph::HasLinkTo(const int &, const int &) const", 0x7e,
                      "Start Node Index (%d) Out Of Range (%d)", from, links.size());
    return false;
  }
  for (unsigned long i = 0; i < links[from].size(); ++i)
    if (links[from][i].to == to) return true;
  return false;
}

void CSparseGraph::AddNode(const SGraphNode &node) {
  nodes.push_back(node);
  links.push_back(std::vector<SGraphLink>());
  float length = 0;
  for (unsigned long i = 0; i < node.points.size(); ++i) {
    nodes.back().lengths.push_back(length);
    if (i < node.points.size() - 1) length += (node.points[i + 1] - node.points[i]).Length();
  }
}

void CSparseGraph::AddLink(const SGraphLink &link) { AddLink(link.from, link.to, link.flags, link.kind); }

void CSparseGraph::AddLink(const int &from, const int &to, const int &flags, const int kind) {
  if (from < 0 || from >= links.size()) {
    Logger::Get().Log(FILE_NAME, "void CSparseGraph::AddLink(const int &, const int &, const int &, const int)", 0xa8,
                      "Start Node Index (%d) Out Of Range (%d)", from, links.size());
    return;
  }
  if (to < 0 || to >= links.size()) {
    Logger::Get().Log(FILE_NAME, "void CSparseGraph::AddLink(const int &, const int &, const int &, const int)", 0xad,
                      "End Node Index (%d) Out Of Range (%d)", to, links.size());
    return;
  }
  for (unsigned long i = 0; i < links[from].size(); ++i) {
    if (links[from][i].to == to) {
      links[from][i].flags = flags | 1;
      return;
    }
  }
  SGraphLink link;
  link.from = from;
  link.to = to;
  link.flags = flags | 1;
  link.kind = kind;
  link.length = (nodes[to].points.front() - nodes[from].points.back()).Length();
  links[from].push_back(link);
}

// Swaps entrances and exits. Links to a node that is linked already are left out.
void CSparseGraph::Reverse() {
  std::vector<SGraphNode> newNodes;
  std::vector<std::vector<SGraphLink> > newLinks;
  for (unsigned i = 0; i < nodes.size(); ++i) {
    SGraphNode node = nodes[i];
    std::reverse(node.points.begin(), node.points.end());
    node.lengths.clear();
    float length = 0;
    for (unsigned j = 0; j < node.points.size(); ++j) {
      node.lengths.push_back(length);
      if (j < node.points.size() - 1) length += (node.points[j + 1] - node.points[j]).Length();
    }
    if ((node.flags & 3) == 1) {
      node.flags &= ~3;
      node.flags |= 2;
    } else if ((node.flags & 3) == 2) {
      node.flags &= ~3;
      node.flags |= 1;
    }
    newNodes.push_back(node);
    newLinks.push_back(std::vector<SGraphLink>());
  }
  for (unsigned i = 0; i < links.size(); ++i) {
    const std::vector<SGraphLink> &from = links[i];
    for (unsigned j = 0; j < from.size(); ++j) {
      SGraphLink link = from[j];
      std::swap(link.from, link.to);
      bool found = false;
      for (unsigned k = 0; k < newLinks[link.from].size(); ++k) {
        if (newLinks[link.from][k].to == link.to) {
          found = true;
          break;
        }
      }
      if (!found) newLinks[link.from].push_back(link);
    }
  }
  nodes = newNodes;
  links = newLinks;
}

void CSparseGraph::Clear() {
  nodes.clear();
  links.clear();
}
