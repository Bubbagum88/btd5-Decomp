// AABoundingBox2D (Math/CollisionDetection/BoundingGeometry/AABB/AABoundingBox.cpp)
// Layout from the decompile: vptr, minX 0x8, maxX 0xc, minY 0x10, maxY 0x14.
// MATCH 0x745acc _ZN15AABoundingBox2DC2Ev
// MATCH 0x745ae0 _ZN15AABoundingBox2DC2ERK5CRect
// MATCH 0x745b18 _ZN15AABoundingBox2D3SetEffff
// MATCH 0x745b2c _ZN15AABoundingBox2D9GetScaledE5CVec2P21CBoundingGeometryBase
// MATCH 0x745bf4 _ZNK15AABoundingBox2D8ContainsERK5CVec2
#include "nk_min.h"

class AABoundingBox2D : public CBoundingGeometryBase {
public:
  AABoundingBox2D();
  AABoundingBox2D(const CRect &r);
  void Set(float a, float b, float c, float d);  // name assumed (0x745b18 is unnamed)
  virtual CBoundingGeometryBase *GetScaled(CVec2 s, CBoundingGeometryBase *out);
  virtual bool Contains(const CVec2 &p) const;   // vtable slot 3 ("vf3")
  float minX, maxX, minY, maxY;
};

AABoundingBox2D::AABoundingBox2D() : minX(0), maxX(0), minY(0), maxY(0) {}

AABoundingBox2D::AABoundingBox2D(const CRect &r) {
  minX = r.x;
  minY = r.y;
  maxX = minX + r.w;
  maxY = minY + r.h;
}


void AABoundingBox2D::Set(float a, float b, float c, float d) {
  minX = a; maxX = b; minY = c; maxY = d;
}

CBoundingGeometryBase *AABoundingBox2D::GetScaled(CVec2 s, CBoundingGeometryBase *out) {
  if (out == nullptr) {
    AABoundingBox2D *n = new AABoundingBox2D();
    n->Set(minX * s.x, maxX * s.x, minY * s.y, maxY * s.y);
    return n;
  }
  AABoundingBox2D *b = dynamic_cast<AABoundingBox2D *>(out);
  if (b == nullptr) {
    NK_ASSERT_FAIL("Math/CollisionDetection/BoundingGeometry/AABB/AABoundingBox.cpp", 94,
                   "You are passing the wrong geometry type.");
    return nullptr;
  }
  b->Set(minX * s.x, maxX * s.x, minY * s.y, maxY * s.y);
  return b;
}

bool AABoundingBox2D::Contains(const CVec2 &p) const {
  return p.x > minX && p.x < maxX && p.y > minY && p.y < maxY;
}
