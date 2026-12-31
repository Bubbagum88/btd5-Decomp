// StringHelper is in the binary (in an error text of Format).
#pragma once
#include <string>
#include <boost/format.hpp>

struct StringHelper {
  // printf style, with one value.
  template <class T> static std::string Format(std::string format, T value) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    Fill(f, value);
    return f.str();
  }
  template <class T, class U> static std::string Format(std::string format, T first, U second) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return FormatNext(f, first, second);
  }

private:
  static std::string FormatNext(boost::format &f) { return f.str(); }
  template <class T, class... Rest> static std::string FormatNext(boost::format &f, T value, Rest... rest) {
    f % value;
    return FormatNext(f, rest...);
  }
  template <class T> static void Fill(boost::format &f, T value) { f % value; }
};
