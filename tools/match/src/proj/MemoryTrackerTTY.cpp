// BTD5
// MATCH 0x37ff30 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEjEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x37ff34 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEjEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x7dada8 __cxx_global_array_dtor
// MATCH 0x7db118 _ZN12StringHelper6FormatIjjjJjjjEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_T0_T1_DpT2_
// MATCH 0x7db328 _ZN12StringHelper7FillAllIjJjjjjjEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEERN5boost12basic_formatIcS4_S6_EET_DpT0_
// MATCH 0x7db04c _ZN17CMemoryTrackerTTYD0Ev
// MATCH 0x7daecc _GLOBAL__sub_I_MemoryTrackerTTY.cpp
// MATCH 0x7db02c _ZN17CMemoryTrackerTTYC2Ev
// MATCH 0x7db03c _ZN17CMemoryTrackerTTYD2Ev
// MATCH 0x7db050 _ZN17CMemoryTrackerTTY6ReportERK10SMemoryUse
#include <stdio.h>
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "memory_tracker.h"
#include "string_helper.h"

CMemoryTrackerTTY::CMemoryTrackerTTY() {}
CMemoryTrackerTTY::~CMemoryTrackerTTY() { ; }

void CMemoryTrackerTTY::Report(const SMemoryUse &use) {
  std::string text = StringHelper::Format("MemoryTracker: RAM (%dMB %dKB %dB) TEX (%dMB %dKB %dB)", use.ram.megabytes, use.ram.kilobytes, use.ram.rest,
                                          use.textures.megabytes, use.textures.kilobytes, use.textures.rest);
  puts(text.c_str());
}
