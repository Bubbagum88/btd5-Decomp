// Minimal stand-ins for engine types, enough for the matched units.
// Names come from RTTI / assert strings; members are assumptions unless noted.
#pragma once
typedef unsigned long size_t;
void *operator new(size_t);
void operator delete(void *) noexcept;

// Declarations must be hidden too: typeinfo of classes defined in other TUs is
// addressed with adrp+add, which -fvisibility=hidden alone does not give.
#pragma GCC visibility push(hidden)

struct CVec2 { float x, y; };
struct CRect { float x, y, w, h; };

class CBoundingGeometryBase {
public:
  virtual ~CBoundingGeometryBase();
};

// Assert reporter: 0x7d90b8 returns the reporter, 0x7d9204 logs
// (reporter, file, __PRETTY_FUNCTION__, line, message). Names assumed.
struct CAssertReporter {
  static CAssertReporter *Get();
  void Fail(const char *file, const char *func, int line, const char *msg);
};
#define NK_ASSERT_FAIL(file, line, msg) \
  CAssertReporter::Get()->Fail(file, __PRETTY_FUNCTION__, line, msg)
