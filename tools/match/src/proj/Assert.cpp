// BTD5
// MATCH 0x38eda0 _ZN14CTrackingEvent3AddIiEERS_RKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEET_
// MATCH 0x752e8c _ZN12StringHelper6FormatIPKcS2_S2_JiEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_T_T0_T1_DpT2_
// MATCH 0x752920 _Z9_NKAssertbPKcS0_S0_i
// MATCH 0x7526c0 __cxx_global_array_dtor
// MATCH 0x7527e4 _GLOBAL__sub_I_Assert.cpp
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "analytics.h"
#include "assert_reporter.h"
#include "string_helper.h"

bool _NKAssert(bool ok, const char *message, const char *file, const char *function, int line) {
  if (!ok) {
    std::string text = StringHelper::Format("%s in %s %s, line %d", message, file, function, line);
    NKAssertReporter::Instance().Report("Platform/Shared/Assert.cpp", __PRETTY_FUNCTION__, 41, text.c_str());
    DGAnalytics::Get()->Send(
        CTrackingEvent("NKAssert").Add("message", std::string(message)).Add("file", std::string(file)).Add("function", std::string(function)).Add("line", line), true, 6, 2);
  }
  return ok;
}
