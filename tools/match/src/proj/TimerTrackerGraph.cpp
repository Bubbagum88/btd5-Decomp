// BTD5
// MATCH 0x85b53c __cxx_global_array_dtor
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
