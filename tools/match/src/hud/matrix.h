// A 4 by 4 matrix, by columns. Names are ours.
#pragma once
#include "vec2.h"
#include <vector>

struct Vec3 {
  Vec3() : x(0), y(0), z(0) {}
  Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
  Vec3(const Vec3 &o) = default;
  Vec3 &operator=(const Vec3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  Vec3 operator+(const Vec3 &o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
  float x, y, z;
  Vec2 XY() const { return Vec2(x, y); }
};

struct Matrix {
  Matrix() {}
  Matrix(int identity);                           // 0x7d9768
  Matrix(const Matrix &o);                         // 0x7d97d0
  void SetIdentity();                              // 0x7d97a4
  void SetView(float left, float right, float bottom, float top, float nearest, float farthest);  // 0x7d9854
  void Set(const Vec3 &at, float degrees);         // 0x7d98c4
  bool Invert(Matrix &out) const;                  // 0x7d9970
  Matrix &operator=(const Matrix &o);              // 0x7d9cc4
  Matrix operator*(const Matrix &o) const;         // 0x7d9cd8
  Vec3 operator*(const Vec3 &v) const;             // 0x7d9e34
  Vec2 operator*(const Vec2 &v) const;             // 0x7d9e84
  void Transform(const Vec2 &v, Vec2 &out) const;  // 0x7d9eac
  void TransformInto(const Vec2 &v, Vec2 &out) const;  // 0x7d9ef0, `out` may be `v`
  void SetRotation(const float &degrees);          // 0x7d9f18
  void Scale(const Vec2 &s);                       // 0x7d9f90
  void Translate(const Vec2 &by);                  // 0x7da004
  float m[16];
};

// A place with a fourth part, which `Transform` takes as 1.
struct Vec4 {
  void Transform(const Matrix &by);                // 0x879acc
  float x, y, z, w;
};

class CMatrixStack {
public:
  CMatrixStack();                                  // 0x7da070
  virtual ~CMatrixStack();                         // 0x7da0cc
  void Push();                                     // 0x7da120
  void Pop();                                      // 0x7da170
  Matrix &Get();                                   // 0x7da1a4
private:
  std::vector<Matrix> stack;
  Matrix current;                                  // +0x20
};
