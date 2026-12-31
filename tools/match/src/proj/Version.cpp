// BTD5
// MATCH 0x87a03c __cxx_global_array_dtor
// MATCH 0x87a160 _GLOBAL__sub_I_Version.cpp
// MATCH 0x87a2c0 _ZN8SVersionC2Ev
// MATCH 0x87a2d4 _ZNK8SVersion9GetNumberEv
// MATCH 0x87a2f4 _ZNK8SVersion7GetTextEv
// MATCH 0x87a43c _ZN8SVersionC2Ei
// MATCH 0x87a4fc _ZN8SVersion3SetEi
// MATCH 0x87a598 _ZNK8SVersion8ToStringEv
// A version as three numbers and as text. SVersion is our name; app.h has the layout.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "app.h"
#include "string_helper.h"

SVersion::SVersion() : major(0), minor(0), patch(0) {}

int SVersion::GetNumber() const { return patch + minor * 100 + major * 10000; }

std::string SVersion::GetText() const {
  std::string result = ToString();
  if (patch) result += StringHelper::Format(".%d", (int)patch);
  return result;
}

SVersion::SVersion(int number) {
  build = number;
  major = number / 10000;
  number -= major * 10000;
  minor = number / 100;
  patch = number - minor * 100;
  text = GetText();
}

void SVersion::Set(int number) {
  build = number;
  major = number / 10000;
  number -= major * 10000;
  minor = number / 100;
  patch = number - minor * 100;
  text = GetText();
}

std::string SVersion::ToString() const { return StringHelper::Format("%d.%d", (int)major, (int)minor); }
