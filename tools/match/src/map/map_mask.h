// What kind of ground each point of a track is, and what lies on it. CMapMask, InitialiseMask and the
// modifier classes are in the binary, the other names are ours.
#pragma once
class CFileSystem;
#include "../bloon/vec2.h"
#include <string>
#include <vector>

class CBaseTower;

struct FloatRect {
  FloatRect() {}
  FloatRect(const float &l, const float &r, const float &t, const float &b) : left(l), right(r), top(t), bottom(b) {}
  float left, right, top, bottom;
};
bool IsInRect(const Vec2 &p, const FloatRect &rect);
bool LineMeetsCircle(const Vec2 &a, const Vec2 &b, bool segment, const Vec2 &centre, const float &radius,
                     std::vector<Vec2> &points);

enum { kGroundBlocked = 1, kGroundTrack = 2, kGroundWater = 4 };

// Ice, contraptions and other things that let towers stand where they couldn't.
class CMapMaskModifier {
public:
  CMapMaskModifier(const Vec2 &p, int g) : at(p), ground(g) {}
  virtual ~CMapMaskModifier() {}
  virtual bool Covers(const FloatRect &rect) const = 0;
  virtual bool Covers(const Vec2 &p, float radius) const = 0;
  virtual bool Touches(const FloatRect &rect) const = 0;
  virtual bool Touches(const Vec2 &p, float radius) const = 0;

  Vec2 at;                            // +0x8
  unsigned ground;                    // +0x10
  std::vector<CBaseTower *> towers;   // +0x18, on it
};
class CCircleMapMaskModifier : public CMapMaskModifier {
public:
  CCircleMapMaskModifier(const Vec2 &at, float radius, int ground);
  virtual bool Covers(const FloatRect &rect) const;
  virtual bool Covers(const Vec2 &p, float radius) const;
  virtual bool Touches(const FloatRect &rect) const;
  virtual bool Touches(const Vec2 &p, float radius) const;
  float radius;                       // +0x30
};
class CAreaMapMaskModifier : public CMapMaskModifier {
public:
  CAreaMapMaskModifier(const Vec2 &at, const Vec2 &size, int ground);
  virtual bool Covers(const FloatRect &rect) const;
  virtual bool Covers(const Vec2 &p, float radius) const;
  virtual bool Touches(const FloatRect &rect) const;
  virtual bool Touches(const Vec2 &p, float radius) const;
  Vec2 size;                          // +0x30
};

// Half a byte for each point.
class CMapMask {
public:
  CMapMask();
  ~CMapMask();
  void AddModifier(CMapMaskModifier *m);
  void Clear();
  // All of the area is one of `grounds`. `on` gets the modifier that decided it, or 0.
  bool IsAll(const FloatRect &rect, const unsigned &grounds, CMapMaskModifier **on) const;
  bool IsAll(const Vec2 &p, const float &radius, const unsigned &grounds, CMapMaskModifier **on) const;
  void Draw();  // does nothing
  // Any of it is.
  bool IsAny(const FloatRect &rect, const unsigned &grounds, CMapMaskModifier **on) const;
  bool IsAny(const Vec2 &p, const float &radius, const unsigned &grounds, CMapMaskModifier **on) const;
  bool Is(int x, int y, const unsigned &grounds) const {
    unsigned i = y * width + x;
    return data[i >> 1] & grounds << (i & 1) * 4;
  }
  void InitialiseMask(const unsigned int &width, const unsigned int &height);
  void RemoveModifier(CMapMaskModifier *m);

  unsigned char *data;
  unsigned bytes;                                  // +0x8
  unsigned width, height;                          // +0xc
  Vec2 origin;                                     // +0x14
  std::vector<CMapMaskModifier *> modifiers;       // +0x20
};
bool LoadMapMask(const std::string &name, CMapMask &mask, CFileSystem *files);
