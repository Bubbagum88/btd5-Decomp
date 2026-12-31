// What kind of ground each point of a track is, and what lies on it. CMapMask, InitialiseMask and the
// modifier classes are in the binary, the other names are ours.
#pragma once
#include "file_system.h"
#include "vec2.h"
#include <string>
#include <vector>

class CBaseTower;

struct FloatRect {
  FloatRect() {}
  FloatRect(const float &l, const float &r, const float &t, const float &b) : left(l), right(r), top(t), bottom(b) {}
  float left, right, top, bottom;
};
bool IsInRect(const CVec2 &p, const FloatRect &rect);                 // 0xb73720
bool LineMeetsCircle(const CVec2 &a, const CVec2 &b, bool segment, const CVec2 &centre, const float &radius,
                     std::vector<CVec2> &points);                     // 0xb73470

enum { kGroundBlocked = 1, kGroundTrack = 2, kGroundWater = 4 };

// Ice, contraptions and other things that let towers stand where they couldn't.
class CMapMaskModifier {
public:
  CMapMaskModifier(const CVec2 &p, int g) : at(p), ground(g) {}
  virtual ~CMapMaskModifier() {}
  virtual bool Covers(const FloatRect &rect) const = 0;
  virtual bool Covers(const CVec2 &p, float radius) const = 0;
  virtual bool Touches(const FloatRect &rect) const = 0;
  virtual bool Touches(const CVec2 &p, float radius) const = 0;

  CVec2 at;                            // +0x8
  unsigned ground;                    // +0x10
  std::vector<CBaseTower *> towers;   // +0x18, on it
};
class CCircleMapMaskModifier : public CMapMaskModifier {
public:
  CCircleMapMaskModifier(const CVec2 &at, float radius, int ground);  // 0x9099ec
  virtual bool Covers(const FloatRect &rect) const;
  virtual bool Covers(const CVec2 &p, float radius) const;
  virtual bool Touches(const FloatRect &rect) const;
  virtual bool Touches(const CVec2 &p, float radius) const;
  float radius;                       // +0x30
};
class CAreaMapMaskModifier : public CMapMaskModifier {
public:
  CAreaMapMaskModifier(const CVec2 &at, const CVec2 &size, int ground);  // 0x909cd0
  virtual bool Covers(const FloatRect &rect) const;
  virtual bool Covers(const CVec2 &p, float radius) const;
  virtual bool Touches(const FloatRect &rect) const;
  virtual bool Touches(const CVec2 &p, float radius) const;
  CVec2 size;                          // +0x30
};

// Half a byte for each point.
class CMapMask {
public:
  CMapMask();                                      // 0x908ef4
  ~CMapMask();                                     // 0x908f0c
  void AddModifier(CMapMaskModifier *m);           // 0x908f6c
  void Clear();                                    // 0x908fb8
  // All of the area is one of `grounds`. `on` gets the modifier that decided it, or 0.
  bool IsAll(const FloatRect &rect, const unsigned &grounds, CMapMaskModifier **on) const;                    // 0x908fd4
  bool IsAll(const CVec2 &p, const float &radius, const unsigned &grounds, CMapMaskModifier **on) const;       // 0x9091e8
  void Draw();                                     // 0x909428, does nothing
  // Any of it is.
  bool IsAny(const FloatRect &rect, const unsigned &grounds, CMapMaskModifier **on) const;                    // 0x90942c
  bool IsAny(const CVec2 &p, const float &radius, const unsigned &grounds, CMapMaskModifier **on) const;       // 0x90963c
  bool Is(int x, int y, const unsigned &grounds) const {
    unsigned i = x + y * width;
    return data[i >> 1] & grounds << (i & 1) * 4;
  }
  void InitialiseMask(const unsigned int &width, const unsigned int &height);  // 0x909870
  void RemoveModifier(CMapMaskModifier *m);        // 0x90995c

  unsigned char *data;
  unsigned bytes;                                  // +0x8
  unsigned width, height;                          // +0xc
  CVec2 origin;                                     // +0x14
  std::vector<CMapMaskModifier *> modifiers;       // +0x20
};
bool LoadMapMask(const std::string &name, CMapMask &mask, CBaseFileIO *files);  // 0x90a3ec
