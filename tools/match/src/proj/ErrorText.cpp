// BTD5
// MATCH 0x76ef00 _Z9ErrorTexti
// MATCH 0x76e938 _GLOBAL__sub_I_ErrorText.cpp
#include <boost/system/error_code.hpp>
#include <cstring>
#include <string>

std::string ErrorText(int error) {
  char *buffer = new char[512];
  std::string text(strncpy(buffer, strerror(error), sizeof buffer));  // the size of the pointer: 8 characters
  delete[] buffer;
  return text;
}
