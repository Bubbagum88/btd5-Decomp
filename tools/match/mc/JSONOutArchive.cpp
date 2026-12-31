// Writing plain values into the archive.
// MATCH 0xbce148 _ZN14JSONOutArchive4SaveERKb
// MATCH 0xbce174 _ZN14JSONOutArchive4SaveERKi
// MATCH 0xbce1b4 _ZN14JSONOutArchive4SaveERKj
// MATCH 0xbce1f4 _ZN14JSONOutArchive4SaveERKl
// MATCH 0xbce234 _ZN14JSONOutArchive4SaveERKm
// MATCH 0xbce274 _ZN14JSONOutArchive4SaveERKf
// MATCH 0xbce2b8 _ZN14JSONOutArchive4SaveERKd
// MATCH 0xbce2e4 _ZN14JSONOutArchive4SaveERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0xbcf590 _ZN14JSONOutArchive3PutIbEEvRKT_b
// MATCH 0xbcfa04 _ZN14JSONOutArchive3PutIiEEvRKT_b
// MATCH 0xbcfe78 _ZN14JSONOutArchive3PutImEEvRKT_b
// MATCH 0xbd02ec _ZN14JSONOutArchive3PutIlEEvRKT_b
// MATCH 0xbd0760 _ZN14JSONOutArchive3PutIdEEvRKT_b
// MATCH 0xbd0bd4 _ZN14JSONOutArchive3PutINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEvRKT_b
#include "save_archive.h"

#define SAVE(Type, As)                                  \
  JSONOutArchive &JSONOutArchive::Save(const Type &v) { \
    Put(As, TakeNamed());                               \
    return *this;                                       \
  }
SAVE(bool, v)
SAVE(int, int(v))
SAVE(unsigned, (unsigned long)v)
SAVE(long, long(v))
SAVE(unsigned long, (unsigned long)v)
SAVE(float, double(v))
SAVE(double, v)
SAVE(std::string, v)
