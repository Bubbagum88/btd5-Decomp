// BTD5
// MATCH 0x7a6750 _GLOBAL__sub_I_HttpRequest.cpp
// MATCH 0x7a61b0 _ZNSt6__ndk115basic_stringbufIwNS_11char_traitsIwEENS_9allocatorIwEEED2Ev
// MATCH 0x7a61e4 _ZNSt6__ndk115basic_stringbufIwNS_11char_traitsIwEENS_9allocatorIwEEED0Ev
// MATCH 0x7a6354 _ZNSt6__ndk115basic_stringbufIwNS_11char_traitsIwEENS_9allocatorIwEEE7seekposENS_4fposI9mbstate_tEEj
// MATCH 0x7a56fc _ZN12SHttpRequestC2Ev
// MATCH 0x7a5760 _ZNK12SHttpRequest7GetBodyEv
// MATCH 0x7a5864 _ZNK12SHttpRequest10GetHeadersEv
// MATCH 0x7a5c54 _ZNSt6__ndk14pairIKNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_ED2Ev
// MATCH 0x7a5c88 _ZNSt6__ndk118basic_stringstreamIwNS_11char_traitsIwEENS_9allocatorIwEEED1Ev
// MATCH 0x7a5d10 _ZNSt6__ndk114basic_iostreamIwNS_11char_traitsIwEEED1Ev
// MATCH 0x7a5d4c _ZNSt6__ndk114basic_iostreamIwNS_11char_traitsIwEEED0Ev
// MATCH 0x7a5d90 _ZThn16_NSt6__ndk114basic_iostreamIwNS_11char_traitsIwEEED1Ev
// MATCH 0x7a5dcc _ZThn16_NSt6__ndk114basic_iostreamIwNS_11char_traitsIwEEED0Ev
// MATCH 0x7a5e10 _ZTv0_n24_NSt6__ndk114basic_iostreamIwNS_11char_traitsIwEEED1Ev
// MATCH 0x7a5e54 _ZTv0_n24_NSt6__ndk114basic_iostreamIwNS_11char_traitsIwEEED0Ev
// MATCH 0x7a5ea0 _ZNSt6__ndk118basic_stringstreamIwNS_11char_traitsIwEENS_9allocatorIwEEED0Ev
// MATCH 0x7a5f30 _ZThn16_NSt6__ndk118basic_stringstreamIwNS_11char_traitsIwEENS_9allocatorIwEEED1Ev
// MATCH 0x7a5fc8 _ZThn16_NSt6__ndk118basic_stringstreamIwNS_11char_traitsIwEENS_9allocatorIwEEED0Ev
// MATCH 0x7a6068 _ZTv0_n24_NSt6__ndk118basic_stringstreamIwNS_11char_traitsIwEENS_9allocatorIwEEED1Ev
// MATCH 0x7a6108 _ZTv0_n24_NSt6__ndk118basic_stringstreamIwNS_11char_traitsIwEENS_9allocatorIwEEED0Ev
// MATCH 0x7a6220 _ZNSt6__ndk115basic_stringbufIwNS_11char_traitsIwEENS_9allocatorIwEEE7seekoffExNS_8ios_base7seekdirEj
// MATCH 0x7a6368 _ZNSt6__ndk115basic_stringbufIwNS_11char_traitsIwEENS_9allocatorIwEEE9underflowEv
// MATCH 0x7a63b8 _ZNSt6__ndk115basic_stringbufIwNS_11char_traitsIwEENS_9allocatorIwEEE9pbackfailEj
// MATCH 0x7a6428 _ZNSt6__ndk115basic_stringbufIwNS_11char_traitsIwEENS_9allocatorIwEEE8overflowEj
// MATCH 0x7a65b4 _ZNSt6__ndk116__pad_and_outputIwNS_11char_traitsIwEEEENS_19ostreambuf_iteratorIT_T0_EES6_PKS4_S8_S8_RNS_8ios_baseES4_
#include <boost/system/error_code.hpp>
#include "http.h"
#include <sstream>

bool EncodeText(const std::string &from, std::string &to);  // 0x81a6b4

SHttpRequest::SHttpRequest()
    : method(GET),
      contentType(FORM),
      target(HTTP_MEMORY),
      unknown58(-1),
      connectTimeout(0),
      timeout(0),
      lowSpeedLimit(0),
      lowSpeedTime(0),
      failOnError(false),
      file(0),
      id(0),
      start(0),
      state(QUEUED),
      responseCode(0),
      result(OK) {}

std::string SHttpRequest::GetBody() const { return std::string(response.begin(), response.end()); }

std::string SHttpRequest::GetHeaders() const {
  std::string text = "";
  for (std::pair<const std::string, std::string> header : responseHeaders) text += header.first + "," + header.second + ",";
  std::string encoded;
  if (EncodeText(text, encoded)) return encoded;
  return "FAILED TO TRANSLATE HEADERS";
}

// The game's file has a function here that uses a std::wstringstream and that the linker dropped.
std::wstring Dropped(const std::wstring &text) {
  std::wstringstream s;
  s << text;
  return s.str();
}
