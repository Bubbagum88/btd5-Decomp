// Shapes drawn without a texture, to check things on the screen. Class names are in the binary, the rest is ours.
#pragma once
#include "positionable.h"
#include "render_batches.h"

class CDebugRenderObject : public CBasePositionableObject {
public:
  CDebugRenderObject();            // 0x778c90
  virtual ~CDebugRenderObject();   // 0x778cc0
  const Vertex &GetLastPoint() const { return vertices[count - 1]; }
protected:
  void Release() {
    if (vertices) {
      delete[] vertices;
      vertices = 0;
    }
  }

  Vertex *vertices;                // +0xc8
  unsigned count;                  // +0xd0
};

// A filled circle, or a slice of one.
class CDebugCircle : public CDebugRenderObject {
public:
  CDebugCircle(const Vec2 &at, const float &radius, const unsigned &colour, const float &degrees);  // 0x7778c4
  virtual ~CDebugCircle();         // 0x777964
  void Make();                     // 0x7779cc
  void Make(float degrees);        // 0x777abc
  virtual void Draw(bool withChildren);  // 0x777bb8
private:
  float radius;                    // +0xd4
  unsigned colour, centreColour;   // +0xd8
  float degrees;                   // +0xe0
  bool changed;                    // +0xe4
};

class CDebugOutlineCircle : public CDebugRenderObject {
public:
  CDebugOutlineCircle(const Vec2 &at, const float &radius, const unsigned &colour);  // 0x778754
  void Make();                     // 0x7787dc
  virtual ~CDebugOutlineCircle();  // 0x7788c0
  virtual void Draw(bool withChildren);  // 0x778928
private:
  float radius;                    // +0xd4
  unsigned colour;                 // +0xd8
};

class CDebugLines : public CDebugRenderObject {
public:
  CDebugLines(const Vec2 &at, const unsigned &colour);  // 0x777f68
  virtual ~CDebugLines();          // 0x778018
  void AddPoint(const Vec2 &at);   // 0x7780a0
  void AddPoint(const Vec2 &at, const unsigned &colour);  // 0x7781c8
  void Clear();                    // 0x7782f0
  virtual void Draw(bool withChildren);  // 0x778304
private:
  int unknownd4;
  char padd8[0x10];
  unsigned colour;                 // +0xe8
  std::vector<Vertex> points;      // +0xf0
  bool changed;                    // +0x108
};
