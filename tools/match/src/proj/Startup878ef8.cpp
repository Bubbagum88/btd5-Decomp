// The start-up code of a file whose name is not known. It only holds the constants of these headers.
// MATCH 0x878ef8 _GLOBAL__sub_I_Startup878ef8.cpp
// MATCH 0x879764 _ZNSt6__ndk16vectorIfNS_9allocatorIfEEED2Ev
// MATCH 0x878cb0 __cxx_global_array_dtor
// MATCH 0x878dd4 __cxx_global_array_dtor.56
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/shaders.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include <vector>

// The file has one global of its own, a vector.
std::vector<float> gUnknownVector;
