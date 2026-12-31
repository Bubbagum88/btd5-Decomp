// BTD5
// MATCH 0x85aa4c __cxx_global_array_dtor
// MATCH 0x85b2cc _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP10STimedPartEENS_19__map_value_compareIS7_SA_NS_4lessIS7_EELb1EEENS5_ISA_EEE7destroyEPNS_11__tree_nodeISA_PvEE
// MATCH 0x85b318 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP10STimedPartEENS_19__map_value_compareIS7_SA_NS_4lessIS7_EELb1EEENS5_ISA_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISL_EERKT_
// MATCH 0x85b42c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP10STimedPartEENS_19__map_value_compareIS7_SA_NS_4lessIS7_EELb1EEENS5_ISA_EEE4findIS7_EENS_15__tree_iteratorISA_PNS_11__tree_nodeISA_PvEElEERKT_
// MATCH 0x85ab70 _GLOBAL__sub_I_TimerTracker.cpp
// MATCH 0x85acd0 _ZN13CTimerTrackerC2Ev
// MATCH 0x85ad10 _ZN13CTimerTrackerD2Ev
// MATCH 0x85adac _ZN13CTimerTrackerD0Ev
// MATCH 0x85ae38 _ZN13CTimerTracker3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK6CTimer
// MATCH 0x85af7c _ZN13CTimerTracker3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_RK6CTimer
// MATCH 0x85b1bc _ZN13CTimerTracker8AddTimerEP6CTimer
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "timer_tracker.h"

CTimerTracker::CTimerTracker() {
  unknown58 = 0.1f;
  unknown50 = 0.1f;
}

CTimerTracker::~CTimerTracker() {}

void CTimerTracker::Add(const std::string &name, const CTimer &timer) {
  Parts::iterator i = parts.find(name);
  if (i == parts.end()) {
    parts.insert(std::pair<std::string, STimedPart *>(name, new STimedPart()));
    i = parts.find(name);
  }
  i->second->time += timer.elapsed;
}

void CTimerTracker::Add(const std::string &name, const std::string &part, const CTimer &timer) {
  Parts::iterator i = parts.find(name);
  if (i == parts.end()) return;
  parts.insert(std::pair<std::string, STimedPart *>(name, new STimedPart()));
  i = parts.find(name);
  Parts::iterator j = i->second->parts.find(part);
  if (j == i->second->parts.end()) {
    i->second->parts.insert(std::pair<std::string, STimedPart *>(part, new STimedPart()));
    j = i->second->parts.find(part);
  }
  j->second->time += timer.elapsed;
}

void CTimerTracker::AddTimer(CTimer *timer) { timers.push_back(timer); }
