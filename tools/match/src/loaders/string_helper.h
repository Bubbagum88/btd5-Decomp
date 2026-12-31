// StringHelper is in the binary (in an error text of Format).
#pragma once
#include <string>
#include <vector>
#include <boost/format.hpp>

#ifndef STRING_HELPER   // the first of the two copies (ability/, loaders/) counts
#define STRING_HELPER
struct StringHelper {
  // printf style, with one value.
  template <class T> static std::string Format(std::string format, T value) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return Fill(f, value).str();
  }
  template <class T, class U> static std::string Format(std::string format, T first, U second) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return Fill(f, first, second).str();
  }
  template <class T, class U, class V> static std::string Format(std::string format, T first, U second, V third) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return Fill(f, first, second, third).str();
  }
  static std::string ToLower(const std::string &text);                          // 0x83c6a8
  static void Split(const std::string &text, const std::string &separators, std::vector<std::string> &parts);  // 0x83d480

private:
  template <class T> static boost::format &Fill(boost::format &f, T value) { return f % value; }
  template <class T, class U> static boost::format &Fill(boost::format &f, T first, U second) { return Fill(f % first, second); }
  template <class T, class U, class V> static boost::format &Fill(boost::format &f, T first, U second, V third) {
    return Fill(f % first, second, third);
  }
};
#endif
