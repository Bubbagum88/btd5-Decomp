// BTD5
// MATCH 0x3610b8 _ZN23CBasePositionableObject6UpdateERKf
// MATCH 0x3610bc _ZN23CBasePositionableObject7HitTestE4Vec2f
// MATCH 0x3610f0 _ZN23CBasePositionableObject6MoveToE4Vec3
// MATCH 0x361100 _ZN23CBasePositionableObject6MoveToE4Vec2
// MATCH 0x36110c _ZN23CBasePositionableObject6MoveToEff
// MATCH 0x361118 _ZN23CBasePositionableObject4SetXEf
// MATCH 0x361120 _ZN23CBasePositionableObject4SetYEf
// MATCH 0x361128 _ZN23CBasePositionableObject4SetZEf
// MATCH 0x361130 _ZN23CBasePositionableObject6MoveByE4Vec3
// MATCH 0x361150 _ZN23CBasePositionableObject6MoveByE4Vec2
// MATCH 0x361164 _ZN23CBasePositionableObject7MoveXByEf
// MATCH 0x361174 _ZN23CBasePositionableObject7MoveYByEf
// MATCH 0x361184 _ZN23CBasePositionableObject7MoveZByEf
// MATCH 0x361194 _ZN23CBasePositionableObject8SetScaleEff
// MATCH 0x3611a0 _ZN23CBasePositionableObject8SetScaleE4Vec2
// MATCH 0x3611ac _ZN23CBasePositionableObject9SetScaleXEf
// MATCH 0x3611b4 _ZN23CBasePositionableObject9SetScaleYEf
// MATCH 0x3611bc _ZN23CBasePositionableObject8SetAngleEf
// MATCH 0x3611c4 _ZN23CBasePositionableObject7SetSizeE4Vec2
// MATCH 0x3611e4 _ZN23CBasePositionableObject8SetWidthEf
// MATCH 0x361200 _ZN23CBasePositionableObject9SetHeightEf
// MATCH 0x36121c _ZN23CBasePositionableObject9SetAnchorEi
// MATCH 0x361224 _ZN23CBasePositionableObject10SetAnchorYEi
// MATCH 0x36122c _ZN23CBasePositionableObject10SetAnchorsEii
// MATCH 0x361234 _ZNK23CBasePositionableObject12GetPosition3Ev
// MATCH 0x361240 _ZNK23CBasePositionableObject11GetPositionEv
// MATCH 0x361248 _ZNK23CBasePositionableObject4GetXEv
// MATCH 0x361250 _ZNK23CBasePositionableObject4GetYEv
// MATCH 0x361258 _ZNK23CBasePositionableObject4GetZEv
// MATCH 0x361260 _ZNK23CBasePositionableObject13GetScaledSizeEv
// MATCH 0x361274 _ZNK23CBasePositionableObject14GetScaledWidthEv
// MATCH 0x361284 _ZNK23CBasePositionableObject15GetScaledHeightEv
// MATCH 0x361294 _ZN23CBasePositionableObject14UpdateVerticesEv
// MATCH 0x361298 _ZN23CBasePositionableObject16OnDeleteChildrenEv
// MATCH 0x36c170 _ZNSt6__ndk127__tree_balance_after_insertIPNS_16__tree_node_baseIPvEEEEvT_S5_
// MATCH 0x42fcac _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEjEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x85b660 _GLOBAL__sub_I_TimerTrackerGraph.cpp
// MATCH 0x85b7c0 _ZN18CTimerTrackerGraphC2ERKN5boost10shared_ptrI13CTimerTrackerEE
// MATCH 0x85b898 _ZN18CTimerTrackerGraphD2Ev
// MATCH 0x85b934 _ZThn200_N18CTimerTrackerGraphD1Ev
// MATCH 0x85b9d0 _ZN18CTimerTrackerGraphD0Ev
// MATCH 0x85ba74 _ZThn200_N18CTimerTrackerGraphD0Ev
// MATCH 0x85ba7c _ZN18CTimerTrackerGraph7OnFrameERK11STimedFrame
// MATCH 0x85c2c0 _ZThn200_N18CTimerTrackerGraph7OnFrameERK11STimedFrame
// MATCH 0x85c2c8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPN18CTimerTrackerGraph4SRowEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE7destroyEPNS_11__tree_nodeISB_PvEE
// MATCH 0x85c314 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPN18CTimerTrackerGraph4SRowEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE4findIS7_EENS_15__tree_iteratorISB_PNS_11__tree_nodeISB_PvEElEERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "timer_tracker_graph.h"
#include "math_helper.h"

static const float kHeight = 50;  // of a second
static const unsigned kColours[] = {0xff0000ff, 0xff00ffff, 0xffff00ff, 0xffff0000, 0xff00ff00, 0xffffff00};

CTimerTrackerGraph::CTimerTrackerGraph(const boost::shared_ptr<CTimerTracker> &t) { tracker = t; }

CTimerTrackerGraph::~CTimerTrackerGraph() {}

unsigned CTimerTrackerGraph::GetColour(const std::string &name) {
  static unsigned next = 0;
  std::map<std::string, unsigned>::iterator known = colours.find(name);
  if (known != colours.end()) return known->second;
  unsigned colour = kColours[next];
  ++next;
  colours.insert(std::pair<std::string, unsigned>(name, colour));
  return colour;
}

void CTimerTrackerGraph::OnFrame(const STimedFrame &frame) {
  for (std::map<std::string, SRow *>::iterator i = rows.begin(); i != rows.end(); ++i) {
    SRow *row = i->second;
    for (std::list<CDebugLines *>::iterator j = row->lines.begin(); j != row->lines.end(); ++j) {
      (*j)->MoveXBy(1);
      float height = Abs((*j)->GetLastPoint().y);
      if (height > row->highest) row->highest = height;
      if (height / kHeight > row->slowest) row->slowest = height / kHeight;
    }
    row->last = row->highest / kHeight;
    float scale = kHeight / row->highest;
    row->highest = -1000000;
    row->parent->SetScaleY(std::max(scale, 0.f));
  }

  for (Parts::const_iterator i = frame.parts.begin(); i != frame.parts.end(); ++i) {
    SRow *row = GetRow(i->first);
    if (!row) continue;
    CDebugLines *lines = 0;
    for (std::list<CDebugLines *>::iterator j = row->lines.begin(); j != row->lines.end(); ++j) {
      if ((*j)->GetX() > row->width / frame.time) {
        lines = *j;
        lines->Clear();
        lines->SetX(0);
        break;
      }
    }
    if (!lines) {
      lines = new CDebugLines(Vec2(0, 0), 0xffffffff);
      lines->SetParent(row->parent);
      row->lines.push_back(lines);
    }
    float y = 0;
    for (Parts::iterator j = i->second->parts.begin(), end = i->second->parts.end(); j != end; ++j) {
      unsigned colour = GetColour(j->first);
      lines->AddPoint(Vec2(0, y * kHeight), colour);
      y -= (float)j->second->time;
      lines->AddPoint(Vec2(0, y * kHeight), colour);
    }
  }
}
