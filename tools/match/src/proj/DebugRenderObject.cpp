// BTD5
// MATCH 0x778a30 __cxx_global_array_dtor
// MATCH 0x778b54 _GLOBAL__sub_I_DebugRenderObject.cpp
// MATCH 0x778c90 _ZN18CDebugRenderObjectC2Ev
// MATCH 0x778cc0 _ZN18CDebugRenderObjectD2Ev
// MATCH 0x778cf0 _ZN18CDebugRenderObjectD0Ev
// Base of the shapes without a texture.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "debug_shapes.h"

CDebugRenderObject::CDebugRenderObject() : vertices(0), count(0) { kind = 2; }

CDebugRenderObject::~CDebugRenderObject() { Release(); }
