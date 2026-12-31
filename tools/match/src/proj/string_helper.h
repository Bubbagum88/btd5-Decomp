// StringHelper is in the binary (in an error text of Format).
#pragma once
#include <string>
#include <boost/format.hpp>

struct StringHelper {
  // printf style, with one or two values.
  template <class T> static std::string Format(std::string format, T value) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return Fill(f, value).str();
  }
  template <class T, class U> static std::string Format(std::string format, T value, U value2) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return Fill(f, value, value2).str();
  }
  // The same with more values.
  template <class T, class U, class V, class... R> static std::string Format(std::string format, T value, U value2, V value3, R... rest) {
    static const std::string error = "Empty format string passed to StringHelper::Format()";
    if (format.length() == 0) return error;
    boost::format f;
    f.exceptions(boost::io::no_error_bits);
    f.parse(format);
    return FillAll(f, value, value2, value3, rest...);
  }

private:
  static std::string FillAll(boost::format &f) { return f.str(); }
  template <class T, class... R> static std::string FillAll(boost::format &f, T value, R... rest) { return FillAll(f % value, rest...); }
  template <class T> static boost::format &Fill(boost::format &f, T value) { return f % value; }
  template <class T, class U> static boost::format &Fill(boost::format &f, T value, U value2) { return Fill(f % value, value2); }
};
