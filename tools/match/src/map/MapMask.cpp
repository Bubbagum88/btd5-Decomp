// What kind of ground each point of a track is, and what lies on it.
// MATCH 0x554de4 _GLOBAL__sub_I_MapMask.cpp
// MATCH 0x554f20 _ZN8CMapMaskC2Ev
// MATCH 0x554f38 _ZN8CMapMaskD2Ev
// MATCH 0x554f68 _ZN8CMapMask11AddModifierEP16CMapMaskModifier
// MATCH 0x55507c _ZN8CMapMask5ClearEv
// MATCH 0x555098 _ZNK8CMapMask5IsAllERK9FloatRectRKjPP16CMapMaskModifier
// MATCH 0x555294 _ZNK8CMapMask5IsAllERK4Vec2RKfRKjPP16CMapMaskModifier
// MATCH 0x5554c0 _ZN8CMapMask4DrawEv
// MATCH 0x5554c4 _ZNK8CMapMask5IsAnyERK9FloatRectRKjPP16CMapMaskModifier
// MATCH 0x55571c _ZNK8CMapMask5IsAnyERK4Vec2RKfRKjPP16CMapMaskModifier
// MATCH 0x555940 _ZN8CMapMask14InitialiseMaskERKjS1_
// MATCH 0x555a30 _ZN8CMapMask14RemoveModifierEP16CMapMaskModifier
// MATCH 0x555aa0 _ZN22CCircleMapMaskModifierC2ERK4Vec2fi
// NEAR  0x555b3c _ZNK22CCircleMapMaskModifier6CoversERK4Vec2f
// MATCH 0x555b7c _ZNK22CCircleMapMaskModifier7TouchesERK9FloatRect
// MATCH 0x555ce0 _ZNK22CCircleMapMaskModifier7TouchesERK4Vec2f
// MATCH 0x555d10 _ZN20CAreaMapMaskModifierC2ERK4Vec2S2_i
// MATCH 0x555d44 _ZNK20CAreaMapMaskModifier6CoversERK9FloatRect
// MATCH 0x555e1c _ZNK20CAreaMapMaskModifier6CoversERK4Vec2f
// MATCH 0x555ed4 _ZNK20CAreaMapMaskModifier7TouchesERK9FloatRect
// MATCH 0x555f94 _ZNK20CAreaMapMaskModifier7TouchesERK4Vec2f
// MATCH 0x55610c _ZN22CCircleMapMaskModifierD0Ev
// MATCH 0x55613c _ZN16CMapMaskModifierD2Ev
// MATCH 0x556160 _ZN20CAreaMapMaskModifierD0Ev
// MATCH 0x556190 _ZN16CMapMaskModifierD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <algorithm>
#include <string.h>
#include "../loaders/logger.h"
#include "map_mask.h"

CMapMask::CMapMask() : data(0), bytes(0), width(0), height(0) {}
CMapMask::~CMapMask() {
  if (data) delete[] data;
}

void CMapMask::AddModifier(CMapMaskModifier *m) {
  if (m) modifiers.push_back(m);
}

void CMapMask::Clear() {
  if (data) memset(data, 0, bytes);
}

bool CMapMask::IsAll(const FloatRect &rect, const unsigned &grounds, CMapMaskModifier **on) const {
  if (!data) return false;
  int left = (int)rect.left - origin.x;
  int top = (int)rect.top - origin.y;
  if (left < 0 || top < 0) return false;
  int right = (int)rect.right - origin.x;
  int bottom = (int)rect.bottom - origin.y;
  if (right >= width || bottom >= height) return false;
  CMapMaskModifier *m = 0;
  for (unsigned i = 0; i < modifiers.size(); ++i) {
    if (grounds & modifiers[i]->ground) {
      if (modifiers[i]->Covers(rect)) {
        if (on) *on = modifiers[i];
        return true;
      }
    }
    if (modifiers[i]->Touches(rect)) {
      m = modifiers[i];
      break;
    }
  }
  if (on) *on = m;
  if (m) return false;
  for (int y = top; y <= bottom; ++y) {
    for (int x = left; x <= right; ++x) {
      if (!Is(x, y, grounds)) return false;
    }
  }
  return true;
}

bool CMapMask::IsAll(const Vec2 &p, const float &radius, const unsigned &grounds, CMapMaskModifier **on) const {
  if (!data) return false;
  Vec2 at = p - origin;
  float r = radius;
  int left = (int)at.x - r;
  int top = (int)at.y - r;
  if (left < 0 || top < 0) return false;
  int right = (int)at.x + r;
  int bottom = (int)at.y + r;
  if (right >= width || bottom >= height) return false;
  CMapMaskModifier *m = 0;
  for (unsigned i = 0; i < modifiers.size(); ++i) {
    if (grounds & modifiers[i]->ground) {
      if (modifiers[i]->Covers(p, r)) {
        if (on) *on = modifiers[i];
        return true;
      }
    }
    if (modifiers[i]->Touches(p, r)) {
      m = modifiers[i];
      break;
    }
  }
  if (on) *on = m;
  if (m) return false;
  for (int y = top; y <= bottom; ++y) {
    for (int x = left; x <= right; ++x) {
      if ((Vec2(x, y) - at).LengthSquared() <= r * r && !Is(x, y, grounds)) return false;
    }
  }
  return true;
}

void CMapMask::Draw() {}

bool CMapMask::IsAny(const FloatRect &rect, const unsigned &grounds, CMapMaskModifier **on) const {
  if (!data) return false;
  int left = (int)rect.left - origin.x;
  int top = (int)rect.top - origin.y;
  if (left < 0 || top < 0) return false;
  int right = (int)rect.right - origin.x;
  int bottom = (int)rect.bottom - origin.y;
  if (right >= width || bottom >= height) return false;
  CMapMaskModifier *m = 0;
  for (unsigned i = 0; i < modifiers.size(); ++i) {
    if (grounds & modifiers[i]->ground) {
      if (modifiers[i]->Touches(rect)) {
        if (on) *on = modifiers[i];
        return true;
      }
    }
    if (modifiers[i]->Covers(rect)) {
      m = modifiers[i];
      break;
    }
  }
  if (on) *on = m;
  if (m) return false;
  for (int y = top; y <= bottom; ++y) {
    if (y < 0 || y >= height) continue;
    for (int x = left; x <= right; ++x) {
      if (x < 0 || x >= width) continue;
      if (Is(x, y, grounds)) return true;
    }
  }
  return false;
}

bool CMapMask::IsAny(const Vec2 &p, const float &radius, const unsigned &grounds, CMapMaskModifier **on) const {
  if (!data) return false;
  Vec2 at = p - origin;
  float r = radius;
  int left = (int)at.x - r;
  int top = (int)at.y - r;
  if (left < 0 || top < 0) return false;
  int right = (int)at.x + r;
  int bottom = (int)at.y + r;
  if (right >= width || bottom >= height) return false;
  CMapMaskModifier *m = 0;
  for (unsigned i = 0; i < modifiers.size(); ++i) {
    if (grounds & modifiers[i]->ground) {
      if (modifiers[i]->Touches(p, r)) {
        if (on) *on = modifiers[i];
        return true;
      }
    }
    if (modifiers[i]->Covers(p, r)) {
      m = modifiers[i];
      break;
    }
  }
  if (on) *on = m;
  if (m) return false;
  for (int y = top; y <= bottom; ++y) {
    for (int x = left; x <= right; ++x) {
      if ((Vec2(x, y) - at).LengthSquared() <= r * r && Is(x, y, grounds)) return true;
    }
  }
  return false;
}

void CMapMask::InitialiseMask(const unsigned int &w, const unsigned int &h) {
  if (w == 0 || h == 0) {
    Logger::Get().Log("Game/Objects/Maps/Masks/MapMask.cpp", __PRETTY_FUNCTION__, 0x134,
                      "Invalid dimension size (%d, %d)", w, h);
    return;
  }
  if (w == width && h == height && data) {
    memset(data, 0, bytes);
    return;
  }
  width = w;
  height = h;
  if (data) {
    delete data;
    data = 0;
  }
  unsigned points = w * h;
  unsigned size = points >> 1;
  if (points & 3) ++size;
  bytes = size;
  data = new unsigned char[size];
  memset(data, 0, bytes);
}

void CMapMask::RemoveModifier(CMapMaskModifier *m) {
  std::vector<CMapMaskModifier *>::iterator i = std::find(modifiers.begin(), modifiers.end(), m);
  if (i != modifiers.end()) modifiers.erase(i, i + 1);
}

struct Corner : Vec2 {
  Corner(const float &x_, const float &y_) {
    x = x_;
    y = y_;
  }
};

CCircleMapMaskModifier::CCircleMapMaskModifier(const Vec2 &p, float r, int g) : CMapMaskModifier(p, g), radius(r) {}

bool CCircleMapMaskModifier::Covers(const FloatRect &rect) const {
  Vec2 d = Vec2(rect.left, rect.top) - at;
  float most = radius * radius;
  if (d.LengthSquared() <= most) {
    float b = (Vec2(rect.left, rect.bottom) - at).LengthSquared();
    float c = (Vec2(rect.right, rect.top) - at).LengthSquared();
    float e = (Vec2(rect.right, rect.bottom) - at).LengthSquared();
    if (b > most) return false;
    if (c > most) return false;
    if (e > most) return false;
    return true;
  }
  return false;
}

bool CCircleMapMaskModifier::Covers(const Vec2 &p, float r) const {
  if (r > radius) return false;
  return (p - at).LengthSquared() <= (radius - r) * (radius - r);
}

bool CCircleMapMaskModifier::Touches(const FloatRect &rect) const {
  if (IsInRect(at, rect)) return true;
  std::vector<Vec2> points;
  if (LineMeetsCircle(Corner(rect.left, rect.top), Corner(rect.right, rect.top), true, at, radius, points) ||
         LineMeetsCircle(Corner(rect.left, rect.top), Corner(rect.left, rect.bottom), true, at, radius, points) ||
         LineMeetsCircle(Corner(rect.right, rect.top), Corner(rect.right, rect.bottom), true, at, radius, points) ||
         LineMeetsCircle(Corner(rect.left, rect.bottom), Corner(rect.right, rect.bottom), true, at, radius, points))
    return true;
  return false;
}

bool CCircleMapMaskModifier::Touches(const Vec2 &p, float r) const {
  return (p - at).LengthSquared() <= (radius + r) * (radius + r);
}

CAreaMapMaskModifier::CAreaMapMaskModifier(const Vec2 &p, const Vec2 &s, int g) : CMapMaskModifier(p, g), size(s) {}

// The middle of the rectangle is never set, so this compares with the corner of the map.
bool CAreaMapMaskModifier::Covers(const FloatRect &rect) const {
  Vec2 middle;
  Vec2 d = middle - at;
  Vec2 mine = size * 0.5f;
  Vec2 half((rect.right - rect.left) * 0.5f, (rect.bottom - rect.top) * 0.5f);
  if (half.x > mine.x || half.y > mine.y) return false;
  if (Abs((double)d.x) > mine.x - half.x) return false;
  if (Abs((double)d.y) > mine.y - half.y) return false;
  return true;
}

bool CAreaMapMaskModifier::Covers(const Vec2 &p, float r) const {
  Vec2 d = p - at;
  Vec2 mine = size * 0.5f;
  if (r > mine.x || r > mine.y) return false;
  if (Abs((double)d.x) > mine.x - r) return false;
  if (Abs((double)d.y) > mine.y - r) return false;
  return true;
}

bool CAreaMapMaskModifier::Touches(const FloatRect &rect) const {
  Vec2 middle((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
  Vec2 d = middle - at;
  Vec2 mine = size * 0.5f;
  Vec2 half((rect.right - rect.left) * 0.5f, (rect.bottom - rect.top) * 0.5f);
  if (Abs((double)d.x) > half.x + mine.x) return false;
  if (Abs((double)d.y) > half.y + mine.y) return false;
  return true;
}

bool CAreaMapMaskModifier::Touches(const Vec2 &p, float r) const {
  FloatRect rect;
  rect.left = at.x - size.x * 0.5f;
  rect.top = at.y - size.y * 0.5f;
  rect.right = rect.left + size.x;
  rect.bottom = rect.top + size.y;
  if (IsInRect(p, rect)) return true;
  std::vector<Vec2> points;
  if (LineMeetsCircle(Corner(rect.left, rect.top), Corner(rect.right, rect.top), true, p, r, points) ||
         LineMeetsCircle(Corner(rect.left, rect.top), Corner(rect.left, rect.bottom), true, p, r, points) ||
         LineMeetsCircle(Corner(rect.right, rect.top), Corner(rect.right, rect.bottom), true, p, r, points) ||
         LineMeetsCircle(Corner(rect.left, rect.bottom), Corner(rect.right, rect.bottom), true, p, r, points))
    return true;
  return false;
}
