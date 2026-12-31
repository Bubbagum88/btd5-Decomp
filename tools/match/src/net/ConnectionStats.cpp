// Counts how the connections ended.
// MATCH 0x77be34 _GLOBAL__sub_I_ConnectionStats.cpp
// MATCH 0x77bf70 _ZN16CConnectionStatsC2Ev
// MATCH 0x77bf84 _ZN16CConnectionStatsD2Ev
// MATCH 0x77bf8c _ZN16CConnectionStats3AddENS_7eReasonE
// MATCH 0x77c070 _ZN16CConnectionStats11UpdateTotalEv
// MATCH 0x77c284 _ZNSt6__ndk16__treeINS_12__value_typeIN16CConnectionStats7eReasonEiEENS_19__map_value_compareIS3_S4_NS_4lessIS3_EELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "connection_stats.h"

CConnectionStats::CConnectionStats() {}
CConnectionStats::~CConnectionStats() {}
void CConnectionStats::Add(eReason reason) {
  ++counts[reason];
  UpdateTotal();
}
void CConnectionStats::UpdateTotal() {
  total = 0;
  total += GetCount(kClosed);
  total += GetCount(kConnectFailed);
  total += GetCount(kNoDelegate);
  total += GetCount(kNoAnswer);
  total += GetCount(kReadError);
  total += GetCount(kReason6);
  total += GetCount(kReason9);
}
