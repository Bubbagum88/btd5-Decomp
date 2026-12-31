// What kind of ground each point of a track is, and what lies on it.
// MATCH 0x908ef4 _ZN8CMapMaskC2Ev
// MATCH 0x908f0c _ZN8CMapMaskD2Ev
// MATCH 0x908f6c _ZN8CMapMask11AddModifierEP16CMapMaskModifier
// MATCH 0x908fb8 _ZN8CMapMask5ClearEv
// NEAR  0x908fd4 _ZNK8CMapMask5IsAllERK9FloatRectRKjPP16CMapMaskModifier
// NEAR  0x9091e8 _ZNK8CMapMask5IsAllERK5CVec2RKfRKjPP16CMapMaskModifier
// MATCH 0x909428 _ZN8CMapMask4DrawEv
// NEAR  0x90942c _ZNK8CMapMask5IsAnyERK9FloatRectRKjPP16CMapMaskModifier
// NEAR  0x90963c _ZNK8CMapMask5IsAnyERK5CVec2RKfRKjPP16CMapMaskModifier
// MATCH 0x909870 _ZN8CMapMask14InitialiseMaskERKjS1_
// MATCH 0x90995c _ZN8CMapMask14RemoveModifierEP16CMapMaskModifier
// MATCH 0x9099ec _ZN22CCircleMapMaskModifierC2ERK5CVec2fi
// MATCH 0x909a24 _ZNK22CCircleMapMaskModifier6CoversERK9FloatRect
// MATCH 0x909aa0 _ZNK22CCircleMapMaskModifier6CoversERK5CVec2f
// MATCH 0x909adc _ZNK22CCircleMapMaskModifier7TouchesERK9FloatRect
// MATCH 0x909ca4 _ZNK22CCircleMapMaskModifier7TouchesERK5CVec2f
// MATCH 0x909cd0 _ZN20CAreaMapMaskModifierC2ERK5CVec2S2_i
// MATCH 0x909d0c _ZNK20CAreaMapMaskModifier6CoversERK9FloatRect
// MATCH 0x909dd8 _ZNK20CAreaMapMaskModifier6CoversERK5CVec2f
// NEAR  0x909e90 _ZNK20CAreaMapMaskModifier7TouchesERK9FloatRect
// MATCH 0x909f54 _ZNK20CAreaMapMaskModifier7TouchesERK5CVec2f
// MATCH 0x90a120 _ZN22CCircleMapMaskModifierD0Ev
// MATCH 0x90a180 _ZN16CMapMaskModifierD2Ev
// MATCH 0x90a1c8 _ZN20CAreaMapMaskModifierD0Ev
// MATCH 0x90a228 _ZN16CMapMaskModifierD0Ev
// MATCH 0x90a288 _ZNSt6__ndk16vectorIP16CMapMaskModifierNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
#include "map_mask.h"
#include "logger.h"
#include <algorithm>
#include <string.h>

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
  int left = rect.left - origin.x;
  int top = rect.top - origin.y;
  if (left < 0 || top < 0) return false;
  int right = rect.right - origin.x;
  if (right >= width) return false;
  int bottom = rect.bottom - origin.y;
  if (bottom >= height) return false;
  CMapMaskModifier *m = 0;
  for (unsigned i = 0; i < modifiers.size(); ++i) {
    if (modifiers[i]->ground & grounds) {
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

bool CMapMask::IsAll(const CVec2 &p, const float &radius, const unsigned &grounds, CMapMaskModifier **on) const {
  if (!data) return false;
  CVec2 at = p - origin;
  float r = radius;
  int left = at.x - r;
  int top = at.y - r;
  if (left < 0 || top < 0) return false;
  int right = at.x + r;
  if (right >= width) return false;
  int bottom = at.y + r;
  if (bottom >= height) return false;
  CMapMaskModifier *m = 0;
  for (unsigned i = 0; i < modifiers.size(); ++i) {
    if (modifiers[i]->ground & grounds) {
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
      if ((CVec2(x, y) - at).LengthSquared() <= r * r && !Is(x, y, grounds)) return false;
    }
  }
  return true;
}

void CMapMask::Draw() {}

bool CMapMask::IsAny(const FloatRect &rect, const unsigned &grounds, CMapMaskModifier **on) const {
  if (!data) return false;
  int left = rect.left - origin.x;
  int top = rect.top - origin.y;
  if (left < 0 || top < 0) return false;
  int right = rect.right - origin.x;
  if (right >= width) return false;
  int bottom = rect.bottom - origin.y;
  if (bottom >= height) return false;
  CMapMaskModifier *m = 0;
  for (unsigned i = 0; i < modifiers.size(); ++i) {
    if (modifiers[i]->ground & grounds) {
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

bool CMapMask::IsAny(const CVec2 &p, const float &radius, const unsigned &grounds, CMapMaskModifier **on) const {
  if (!data) return false;
  CVec2 at = p - origin;
  float r = radius;
  int left = at.x - r;
  int top = at.y - r;
  if (left < 0 || top < 0) return false;
  int right = at.x + r;
  if (right >= width) return false;
  int bottom = at.y + r;
  if (bottom >= height) return false;
  CMapMaskModifier *m = 0;
  for (unsigned i = 0; i < modifiers.size(); ++i) {
    if (modifiers[i]->ground & grounds) {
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
      if ((CVec2(x, y) - at).LengthSquared() <= r * r && Is(x, y, grounds)) return true;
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

struct Corner : CVec2 {
  Corner(const float &x_, const float &y_) {
    x = x_;
    y = y_;
  }
};

CCircleMapMaskModifier::CCircleMapMaskModifier(const CVec2 &p, float r, int g) : CMapMaskModifier(p, g), radius(r) {}

bool CCircleMapMaskModifier::Covers(const FloatRect &rect) const {
  CVec2 d = CVec2(rect.left, rect.top) - at;
  float most = radius * radius;
  if (d.LengthSquared() <= most &&
      (CVec2(rect.left, rect.bottom) - at).LengthSquared() <= most &&
      (CVec2(rect.right, rect.top) - at).LengthSquared() <= most &&
      (CVec2(rect.right, rect.bottom) - at).LengthSquared() <= most)
    return true;
  return false;
}

bool CCircleMapMaskModifier::Covers(const CVec2 &p, float r) const {
  if (r > radius) return false;
  return (p - at).LengthSquared() <= (radius - r) * (radius - r);
}

bool CCircleMapMaskModifier::Touches(const FloatRect &rect) const {
  if (IsInRect(at, rect)) return true;
  std::vector<CVec2> points;
  if (LineMeetsCircle(Corner(rect.left, rect.top), Corner(rect.right, rect.top), true, at, radius, points) ||
         LineMeetsCircle(Corner(rect.left, rect.top), Corner(rect.left, rect.bottom), true, at, radius, points) ||
         LineMeetsCircle(Corner(rect.right, rect.top), Corner(rect.right, rect.bottom), true, at, radius, points) ||
         LineMeetsCircle(Corner(rect.left, rect.bottom), Corner(rect.right, rect.bottom), true, at, radius, points))
    return true;
  return false;
}

bool CCircleMapMaskModifier::Touches(const CVec2 &p, float r) const {
  return (p - at).LengthSquared() <= (radius + r) * (radius + r);
}

CAreaMapMaskModifier::CAreaMapMaskModifier(const CVec2 &p, const CVec2 &s, int g) : CMapMaskModifier(p, g), size(s) {}

// The middle of the rectangle is never set, so this compares with the corner of the map.
bool CAreaMapMaskModifier::Covers(const FloatRect &rect) const {
  CVec2 middle;
  CVec2 d = middle - at;
  CVec2 mine = size * 0.5f;
  CVec2 half((rect.right - rect.left) * 0.5f, (rect.bottom - rect.top) * 0.5f);
  if (half.x > mine.x || half.y > mine.y) return false;
  if (Abs((double)d.x) > mine.x - half.x) return false;
  if (Abs((double)d.y) > mine.y - half.y) return false;
  return true;
}

bool CAreaMapMaskModifier::Covers(const CVec2 &p, float r) const {
  CVec2 d = p - at;
  CVec2 mine = size * 0.5f;
  if (r > mine.x || r > mine.y) return false;
  if (Abs((double)d.x) > mine.x - r) return false;
  if (Abs((double)d.y) > mine.y - r) return false;
  return true;
}

bool CAreaMapMaskModifier::Touches(const FloatRect &rect) const {
  CVec2 middle((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
  CVec2 mine = size * 0.5f;
  CVec2 half((rect.right - rect.left) * 0.5f, (rect.bottom - rect.top) * 0.5f);
  CVec2 d = middle - at;
  if (Abs((double)d.x) > half.x + mine.x) return false;
  if (Abs((double)d.y) > half.y + mine.y) return false;
  return true;
}

bool CAreaMapMaskModifier::Touches(const CVec2 &p, float r) const {
  FloatRect rect;
  rect.left = at.x - size.x * 0.5f;
  rect.top = at.y - size.y * 0.5f;
  rect.right = rect.left + size.x;
  rect.bottom = rect.top + size.y;
  if (IsInRect(p, rect)) return true;
  std::vector<CVec2> points;
  if (LineMeetsCircle(Corner(rect.left, rect.top), Corner(rect.right, rect.top), true, p, r, points) ||
         LineMeetsCircle(Corner(rect.left, rect.top), Corner(rect.left, rect.bottom), true, p, r, points) ||
         LineMeetsCircle(Corner(rect.right, rect.top), Corner(rect.right, rect.bottom), true, p, r, points) ||
         LineMeetsCircle(Corner(rect.left, rect.bottom), Corner(rect.right, rect.bottom), true, p, r, points))
    return true;
  return false;
}
