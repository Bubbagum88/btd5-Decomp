// What a request to the server ends with when nothing is known.
// MATCH 0x7f2b0c _ZN7NKErrorC2Ev
// MATCH 0x7f2b28 _GLOBAL__sub_I_NKError.cpp
#include <boost/system/error_code.hpp>
#include "nk_module.h"

// 0x7f2b0c
NKError::NKError() : type(kNKError_None), name(""), message(""), fix(""), code(-1) {}
