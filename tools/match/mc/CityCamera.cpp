// The camera of the city map. Names are ours.
// MATCH 0x8740d0 _ZNK11CCityCamera6BoundsEv
// MATCH 0x874c00 _ZNK11CCityCamera8ToScreenERK5CVec2
// MATCH 0x874c8c _ZNK11CCityCamera7ToWorldERK5CVec2
#include "bloon_manager.h"
#include "buildings.h"

inline CVec2 ScreenMiddle() { return CVec2(GetScreenSize().width, GetScreenSize().height) * 0.5f; }

ViewBounds CCityCamera::Bounds() const {
  float width = (float)GetScreenSize().unknown44, height = (float)GetScreenSize().unknown48;
  float halfWidth = width / (zoom + extraZoom) * 0.5f, halfHeight = height / (zoom + extraZoom) * 0.5f;
  ViewBounds view;
  view.left = center.x - halfWidth;
  view.right = center.x + halfWidth;
  view.top = center.y - halfHeight;
  view.bottom = center.y + halfHeight;
  return view;
}

CVec2 CCityCamera::ToScreen(const CVec2 &world) const {
  CVec2 at = center;
  CVec2 offset = at * Zoom();
  return ScreenMiddle() - offset + world * Zoom();
}

CVec2 CCityCamera::ToWorld(const CVec2 &screen) const { 
  CVec2 at = center;
  return at + (screen - ScreenMiddle()) / Zoom();
 }
