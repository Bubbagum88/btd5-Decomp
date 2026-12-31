// BTD5
// MATCH 0x771594 _ZN16CAnalyticsLevelsC2Ev
// MATCH 0x77170c _ZN16CAnalyticsLevels3GetEj
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "analytics.h"

static const int kPriorities[8] = {0, 0, 0, 0, 0, 0, 1, 2};

CAnalyticsLevels::CAnalyticsLevels() {
  levels.reserve(8);
  for (int i = 0; i < 8; ++i) levels.push_back(SLevel(i, true, 100, kPriorities[i]));
}

const CAnalyticsLevels::SLevel &CAnalyticsLevels::Get(unsigned level) { return levels.at(level); }
