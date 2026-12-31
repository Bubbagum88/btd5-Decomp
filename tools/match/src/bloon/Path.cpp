// The way of the bloons over the track. Source file name from its log message.
// MATCH 0x556c10 _GLOBAL__sub_I_Path.cpp
// MATCH 0x557154 _ZN13CPathPositionC2Ev
// MATCH 0x557178 _ZN5CPathC2EP12CSparseGraph
// MATCH 0x557214 _ZNSt6__ndk16vectorINS0_IfNS_9allocatorIfEEEENS1_IS3_EEED2Ev
// MATCH 0x557290 _ZN5CPathD2Ev
// MATCH 0x557328 _ZNK5CPath11FindClosestERK4Vec2RfS3_RS0_b
// NEAR  0x5575e0 _ZNK5CPath11FindClosestERK4Vec2ffRS0_S3_
// MATCH 0x557860 _ZNK5CPath6LengthEv
// MATCH 0x557880 _ZNK5CPath16GetStartPositionEv
// MATCH 0x557cb8 _ZNK5CPath11GetPositionERKfRK13CPathPosition
// NEAR  0x558044 _ZNK5CPath4FindERKfRK13CPathPositionR9PathIndexS6_S6_
// MATCH 0x5583c4 _ZN5CPath8SetNodesERKNSt6__ndk16vectorIiNS0_9allocatorIiEEEE
// MATCH 0x5586c0 _ZNSt6__ndk16vectorINS0_IfNS_9allocatorIfEEEENS1_IS3_EEE21__push_back_slow_pathIS3_EEvOT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "path.h"
#include "logger.h"

class CDebugLines {
public:
  CDebugLines(const Vec2 &at, const int &colour);  // 0xb863d8
  virtual ~CDebugLines();
  void Clear();                                    // 0xb8663c
  char pad8[0x108];
};

const unsigned kTunnel = 4, kUnderBridge = 8, kOwnSpeed = 0x10;

CPathPosition::CPathPosition() : flags(0), t(0), kind(0), distance(0), speed(1) {}

CPath::CPath(CSparseGraph *g) : graph(g) {
  lines = new CDebugLines(Vec2(), -1);
  drawn = false;
}

CPath::~CPath() {
  if (lines) {
    delete lines;
    lines = 0;
  }
}

void CPath::FindClosest(const Vec2 &to, float &away, float &distance, Vec2 &step, bool notHidden) const {
  float best = 3.4028235e+38f;
  for (unsigned long i = 0; i < nodes.size(); ++i) {
    const SGraphNode *node = graph->GetNode(nodes[i]);
    if (notHidden && node->flags & (kTunnel | kUnderBridge)) continue;
    for (unsigned long j = 0; node->points.size() > j; ++j) {
      if (node->points.size() - 1 == j && nodes.size() - 1 == i) continue;
      unsigned next = node->points.size() - 1 == j ? i + 1 : i;
      Vec2 from = node->points[j];
      unsigned nextPoint = next == i ? j + 1 : 0;
      if (node->points.size() - 1 == j && notHidden && nodes.size() - 1 > i) {
        bool a = graph->GetNodeLinkTo(nodes[i], nodes[i + 1]).flags & kTunnel;
        if (graph->GetNode(nodes[i + 1])->flags & (kTunnel | kUnderBridge) || a) continue;
      }
      graph->GetNode(nodes[next]);
      Vec2 end = graph->GetNode(nodes[next])->points[nextPoint];
      Vec2 closest = ClosestOnLine(from, end, to, true);
      Vec2 off = closest - to;
      float d = off.LengthSquared();
      if (d <= best) {
        away = off.Length();
        step = end - from;
        float t = (closest - from).Length() / step.Length();
        distance = Lerp(lengths[i][j], lengths[next][nextPoint], t);
        best = d;
      }
    }
  }
}

void CPath::FindClosest(const Vec2 &to, float angle, float spread, Vec2 &position, Vec2 &direction) const {
  if (nodes.empty()) return;
  float a = ToRadians(angle);
  float s = ToRadians(spread);
  const SGraphNode *first = graph->GetNode(nodes[0]);
  position = first->points[0];
  float best = (position - to).LengthSquared();
  direction = first->points[1] - first->points[0];
  for (size_t i = 0; i < nodes.size(); ++i) {
    const SGraphNode *node = graph->GetNode(nodes[i]);
    for (size_t j = 0; node->points.size() > j; ++j) {
      float d = (node->points[j] - to).LengthSquared();
      if (d <= best) {
        bool last = node->points.size() - 1 == j;
        size_t after = last ? j : j + 1;
        int before = last ? j - 1 : j;
        Vec2 along = node->points[after] - node->points[before];
        along.Normalise();
        float b = along.Angle();
        while (b < a - 3.1415927f) b += 6.2831855f;
        while (b > a + 3.1415927f) b -= 6.2831855f;
        if (Abs(b - a) < s) {
          position = node->points[j];
          direction = along;
          best = d;
        }
      }
    }
  }
}

void CPath::Find(const float &distance, PathIndex &before, PathIndex &after, PathIndex &link) const {
  unsigned count = lengths.size();
  for (unsigned i = 0; i < count; ++i) {
    const std::vector<float> &node = lengths[i];
    unsigned n = node.size();
    if (distance > node[n - 1]) {
      before = PathIndex(i, n - 1);
      continue;
    }
    if (i > 0) {
      link.a = nodes[i - 1];
      link.b = nodes[i];
    } else {
      link.Clear();
    }
    for (unsigned j = 0; j < n; ++j) {
      if (distance <= node[j]) {
        after = PathIndex(i, j);
        if (i == 0 && j == 0) before = after;
        return;
      }
      before = PathIndex(i, j);
    }
  }
  after = before;
}

float CPath::Length() const {
  if (lengths.size() > 0) return lengths.back().back();
  return 0;
}

const Vec2 CPath::GetStartPosition() const {
  if (nodes.empty()) {
    Logger::Get().Log("Game/Objects/Maps/Paths/Path.cpp", "const CVec2 CPath::GetStartPosition() const", 0xed,
                      "No nodes in path");
    return Vec2(1, 1) * -1;
  }
  return graph->GetNode(nodes[0])->points[0];
}

CPathPosition CPath::GetPosition(const float &distance) const {
  PathIndex before(0, 0), after(0, 0), link;
  Find(distance, before, after, link);
  CPathPosition p;
  p.kind = 1;
  p.distance = distance;
  p.flags = 0;
  if (link.a >= 0 && link.a < graph->GetNodeCount() && link.b >= 0 && link.b < graph->GetNodeCount()) {
    const SGraphLink &l = graph->GetNodeLinkTo(link.a, link.b);
    p.flags = l.flags;
    p.kind = l.kind;
  }
  if (before == after) {
    p.t = 0;
    p.position = graph->GetNode(nodes[before.a])->points[before.b];
    if (graph->GetNode(nodes[before.a])->flags & kTunnel) p.flags |= 8;
  } else {
    float t = (distance - lengths[before.a][before.b]) / (lengths[after.a][after.b] - lengths[before.a][before.b]);
    Vec2 a = graph->GetNode(nodes[before.a])->points[before.b];
    Vec2 b = graph->GetNode(nodes[after.a])->points[after.b];
    p.t = t;
    Vec2 step = b - a;
    Vec2 at = a + step * t;
    p.step = step;
    p.position = at;
    if (graph->GetNode(nodes[after.a])->flags & kTunnel) p.flags |= 8;
    if (graph->GetNode(nodes[after.a])->flags & (kTunnel | kUnderBridge)) p.flags |= 0x10;
  }
  if (distance >= Length()) {
    if (graph->HasLinkTo(after.a, after.a))
      p.distance -= lengths[after.a].back() - lengths[after.a].front();
    else
      p.flags |= 1;
  }
  if (before.a != after.a) p.flags |= 4;
  return p;
}

CPathPosition CPath::GetPosition(const float &distance, const CPathPosition &last) const {
  CPathPosition p;
  Find(distance, last, p.before, p.after, p.link);
  p.kind = 1;
  p.distance = distance;
  p.flags = 0;
  if (p.link.a >= 0 && p.link.a < graph->GetNodeCount() && p.link.b >= 0 && p.link.b < graph->GetNodeCount()) {
    const SGraphLink &l = graph->GetNodeLinkTo(p.link.a, p.link.b);
    p.flags = l.flags;
    p.kind = l.kind;
  }
  if (p.before == p.after) {
    p.t = 0;
    p.position = graph->GetNode(nodes[p.before.a])->points[p.before.b];
    p.step = last.step;
    if (graph->GetNode(nodes[p.before.a])->flags & kTunnel) p.flags |= 8;
    if (graph->GetNode(nodes[p.before.a])->flags & (kTunnel | kUnderBridge)) p.flags |= 0x10;
  } else {
    float from = lengths[p.before.a][p.before.b];
    float t = (distance - from) / (lengths[p.after.a][p.after.b] - from);
    Vec2 a = graph->GetNode(nodes[p.before.a])->points[p.before.b];
    Vec2 b = graph->GetNode(nodes[p.after.a])->points[p.after.b];
    p.t = t;
    Vec2 step = b - a;
    Vec2 at = a + step * t;
    p.step = step;
    p.position = at;
    if (graph->GetNode(nodes[p.after.a])->flags & kTunnel) p.flags |= 8;
    if (graph->GetNode(nodes[p.after.a])->flags & (kTunnel | kUnderBridge)) p.flags |= 0x10;
    if (graph->GetNode(nodes[p.after.a])->flags & kOwnSpeed) {
      p.flags |= 0x20;
      p.speed = graph->GetNode(nodes[p.after.a])->speed;
    }
  }
  if (distance >= Length()) {
    if (graph->HasLinkTo(p.after.a, p.after.a))
{
      float d = p.distance - (lengths[p.after.a].back() - lengths[p.after.a].front());
      p = GetPosition(d, p);
    } else
      p.flags |= 1;
  }
  if (p.before.a != p.after.a) p.flags |= 4;
  return p;
}

void CPath::Find(const float &distance, const CPathPosition &last, PathIndex &before, PathIndex &after,
                 PathIndex &link) const {
  if (last.before.a < 0) {
    Find(distance, before, after, link);
    return;
  }
  bool back = distance < last.distance;
  before = last.before;
  after = last.after;
  link = last.link;
  unsigned count = lengths.size();
  if (back) {
    unsigned end = count - 1;
    for (int i = last.after.a; i >= 0; --i) {
      const std::vector<float> &node = lengths[i];
      if (node[0] > distance) {
        after = PathIndex(i, 0);
        continue;
      }
      unsigned m = node.size() - 1;
      for (int j = m; j >= 0; --j) {
        if (node[j] <= distance) {
          if (m == j && end > i) {
            link.a = nodes[i];
            link.b = nodes[i + 1];
          } else if (i > 0) {
            link.a = nodes[i - 1];
            link.b = nodes[i];
            if (m == j && end == i) after = PathIndex(end, m);
          }
          before = PathIndex(i, j);
          return;
        }
        after = PathIndex(i, j);
      }
    }
    before = after;
  } else {
    for (unsigned i = last.before.a; i < count; ++i) {
      const std::vector<float> &node = lengths[i];
      unsigned n = node.size();
      if (distance > node[n - 1]) {
        before = PathIndex(i, n - 1);
        continue;
      }
      if (i > 0) {
        link.a = nodes[i - 1];
        link.b = nodes[i];
      } else {
        link.Clear();
      }
      for (unsigned j = last.before.a == i ? last.before.b : 0; j < n; ++j) {
        if (distance <= node[j]) {
          after = PathIndex(i, j);
          if (i == 0 && j == 0) before = after;
          return;
        }
        before = PathIndex(i, j);
      }
    }
    after = before;
  }
}

void CPath::SetNodes(const std::vector<int> &n) {
  nodes = n;
  lengths.clear();
  if (n.empty()) return;
  float length = 0;
  for (unsigned long i = 0; n.size() > i; ++i) {
    const SGraphNode *node = graph->GetNode(n[i]);
    lengths.push_back(std::vector<float>());
    for (unsigned long j = 0; node->points.size() > j; ++j) lengths[i].push_back(length + node->lengths[j]);
    length += node->lengths.back();
    if (n.size() - 1 > i) {
      const SGraphLink &link = graph->GetNodeLinkTo(n[i], n[i + 1]);
      float more = length + link.length;
      length = link.flags & 4 ? length : more;
    }
  }
  drawn = false;
  lines->Clear();
}
