// BTD5
// MATCH 0x37739c _ZN12StringHelper6FormatIjEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x4ae1c0 _ZN12StringHelper6FormatIjPKcEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_T_T0_
// MATCH 0x83c254 _Z7ReplaceRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_S7_
// MATCH 0x83c58c _Z9IsNewlinej
// MATCH 0x83c598 _Z5IsTabj
// MATCH 0x83c5a4 _Z7IsSpacej
// MATCH 0x83c5ec _Z15IsSpaceOrHyphenj
// MATCH 0x83c634 _Z7IsBlankRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x83c6a8 _Z7ToLowerRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x83c760 _Z7ToUpperRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x83c818 _Z13SubstringUtf8RKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEmm
// MATCH 0x83ca64 _Z7ShortenRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEj4eCut
// MATCH 0x83ceec _Z12FormatNumberRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_
// MATCH 0x83d148 _Z12FormatNumberjRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x83d424 _Z10HashStringPKcmm
// MATCH 0x83d450 _Z4HashPKc
// MATCH 0x83d480 _Z5SplitRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_RNS_6vectorIS5_NS3_IS5_EEEE
// MATCH 0x83d704 _Z5CountRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_
// MATCH 0x83dae4 _GLOBAL__sub_I_StringFunctions.cpp
// Functions for text: replacing, cutting UTF-8, numbers with separators, hashes. Names are ours.
#include <boost/system/error_code.hpp>
#include <algorithm>
#include <string>
#include <vector>
#include <boost/algorithm/string.hpp>
#include <utf8.h>
#include "string_helper.h"

std::string Replace(const std::string &text, const std::string &what, const std::string &with) {
  std::string result;
  size_t start = 0;
  size_t length = what.length();
  size_t at = text.find(what);
  while (at != std::string::npos) {
    result += text.substr(start, at - start);
    result += with;
    start = at + length;
    at = text.find(what, start);
  }
  result += text.substr(start);
  return result;
}

bool IsNewline(unsigned c) { return c == '\n'; }

bool IsTab(unsigned c) { return c == '\t'; }

// The last two are the spaces of Latin-1 and of Chinese, Japanese and Korean.
bool IsSpace(unsigned c) { return c == ' ' || c == '\n' || c == '\t' || c == 0xa0 || c == 0x3000; }

bool IsSpaceOrHyphen(unsigned c) { return c == ' ' || c == '\n' || c == '\t' || c == '-' || c == 0xa0 || c == 0x3000; }

bool IsBlank(const std::string &text) {
  for (unsigned i = 0; i < text.length(); ++i) {
    if (!IsSpace((unsigned char)text[i])) return false;
  }
  return true;
}

std::string ToLower(const std::string &text) {
  std::string result = text;
  boost::to_lower(result);
  return result;
}

std::string ToUpper(const std::string &text) {
  std::string result = text;
  boost::to_upper(result);
  return result;
}

// Like substr, but counts characters.
std::string SubstringUtf8(const std::string &text, size_t start, size_t count) {
  int length = utf8::distance(text.begin(), text.end());
  if ((size_t)length <= start || count == 0) return std::string();
  std::string::const_iterator first = text.begin();
  utf8::advance(first, start, text.end());
  std::string::const_iterator last = first;
  if (count == std::string::npos) {
    last = text.end();
  } else {
    utf8::advance(last, std::min(count, length - start), text.end());
  }
  return std::string(first, last);
}

enum eCut { CUT_START = 0, CUT_MIDDLE = 1, CUT_END = 2 };

// Puts three dots where the text is cut so that it has no more than `most` characters.
std::string Shorten(const std::string &text, unsigned most, eCut cut) {
  std::string dots;
  for (int i = 0; i < 3; ++i) dots.push_back('.');
  size_t length = utf8::distance(text.begin(), text.end());
  if (length > most) {
    if (most <= 3) return dots.substr(0, most);
    switch (cut) {
      case CUT_MIDDLE: {
        std::string left = SubstringUtf8(text, 0, length / 2);
        std::string right = SubstringUtf8(text, length / 2, std::string::npos);
        size_t l = utf8::distance(left.begin(), left.end());
        size_t r = utf8::distance(right.begin(), right.end());
        while (l + r + 3 > most) {
          if (l > r) {
            --l;
            left = SubstringUtf8(left, 0, l);
          } else {
            right = SubstringUtf8(right, 1, std::string::npos);
            --r;
          }
        }
        return left + dots + right;
      }
      case CUT_START: return dots + SubstringUtf8(text, length - (most - 3), std::string::npos);
      default: return SubstringUtf8(text, 0, most - 3) + dots;
    }
  }
  return text;
}

// 1234567 with a separator between the thousands.
std::string FormatNumber(const std::string &number, const std::string &separator) {
  std::string result;
  std::string digits = number;
  if (!number.empty() && number.at(0) == '-') {
    digits = number.substr(1, number.length());
    result = number.at(0);
  }
  int length = digits.length();
  if (length / 3 == 0 || (length / 3 == 1 && length % 3 == 0)) {
    result = number;
  } else {
    for (int i = 0; i < length; ++i) {
      result.push_back(digits[i]);
      if ((i + 1 + 3 - length % 3) % 3 == 0 && i != length - 1) result += separator;
    }
  }
  return result;
}

std::string FormatNumber(unsigned number, const std::string &separator) {
  std::string rest = "";
  while (number >= 1000) {
    rest = separator + StringHelper::Format("%03d", number % 1000) + rest;
    number /= 1000;
  }
  return StringHelper::Format("%d%s", number, rest.c_str());
}

// FNV-1a
size_t HashString(const char *s, size_t basis, size_t prime) {
  while (*s) basis = ((uint32_t)basis ^ (unsigned char)*s++) * prime;
  return (uint32_t)basis;
}

unsigned Hash(const char *text) {
  unsigned hash = 0;
  while (*text) hash = hash * 33 ^ (unsigned char)*text++;
  return hash;
}

void Split(const std::string &text, const std::string &separators, std::vector<std::string> &parts) {
  size_t start = 0;
  size_t end;
  while ((end = text.find_first_of(separators, start)) != std::string::npos) {
    if (end != start) parts.push_back(std::string(text.data() + start, end - start));
    start = end + 1;
  }
  if (start != text.length()) parts.push_back(std::string(text.data() + start, text.length() - start));
}

int Count(const std::string &text, const std::string &what) {
  size_t length = what.length();
  size_t at = 0;
  int count = 0;
  while ((at = text.find(what, at)) != std::string::npos) {
    ++count;
    at += length;
  }
  return count;
}
