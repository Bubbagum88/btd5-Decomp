// StringHelper is in the binary (in an error text of Format).
#pragma once
#include <string>
#include <boost/format.hpp>

#ifndef STRING_HELPER   // the first of the two copies (ability/, loaders/) counts
#define STRING_HELPER
struct StringHelper {
  static std::string Format(std::string format) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return f.str();
  }
  // printf style.
  template <class... T> static std::string Format(std::string format, T... values) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return Fill(f, values...).str();
  }
private:
  template <class T> static boost::format &Fill(boost::format &f, T value) { return f % value; }
  template <class T, class... U> static boost::format &Fill(boost::format &f, T value, U... rest) { return Fill(f % value, rest...); }
};
#endif
