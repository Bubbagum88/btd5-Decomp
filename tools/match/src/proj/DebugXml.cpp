// BTD5
// MATCH 0x778d28 __cxx_global_array_dtor
// MATCH 0x778e4c _GLOBAL__sub_I_DebugXml.cpp
// MATCH 0x778fac _ZN9CDebugXmlC2EP11CBaseFileIO
// MATCH 0x778fc4 _ZN9CDebugXml8GetValueERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x779058 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEbEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE4findIS7_EENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "assert_reporter.h"
#include "debug_xml.h"

CDebugXml::CDebugXml(CBaseFileIO *files) : loaded(false) {}

bool CDebugXml::GetValue(const std::string &key) {
  if (!loaded) return false;
  std::map<std::string, bool>::iterator found = values.find(key);
  if (found == values.end()) {
    NKAssertReporter::Instance().Report("Utilities/Misc/DebugXml.cpp", __PRETTY_FUNCTION__, 99,
                                        "Could not find debug value with key '%s'.", key.c_str());
    return false;
  }
  return found->second;
}
