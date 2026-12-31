// CBeeTarget.
// MATCH 0x53e49c _GLOBAL__sub_I_BeeTarget.cpp
// MATCH 0x53e9e0 _ZN10CBeeTargetC2Ev
// MATCH 0x53ea04 _ZN10CBeeTargetD2Ev
// MATCH 0x53ea08 _ZN10CBeeTargetD0Ev
// MATCH 0x53ea20 _ZN10CBeeTarget7OnApplyEv
// MATCH 0x53ea24 _ZN10CBeeTarget4DrawEv
// MATCH 0x53ea28 _ZNK10CBeeTarget5CloneEv
// MATCH 0x53ea74 _ZNK10CBeeTarget7GetFlagEv
// MATCH 0x53ea7c _ZN10CBeeTarget6UpdateERKf
// MATCH 0x53ea80 _ZN10CBeeTarget8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CBeeTarget::CBeeTarget() : CStatusEffect(1) {}
CBeeTarget::~CBeeTarget() {}
CStatusEffect *CBeeTarget::Clone() const { return new CBeeTarget; }
