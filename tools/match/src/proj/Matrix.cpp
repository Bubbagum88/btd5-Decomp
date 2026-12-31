// BTD5
// MATCH 0x7d9508 __cxx_global_array_dtor
// MATCH 0x7d962c _GLOBAL__sub_I_Matrix.cpp
// MATCH 0x7d9768 _ZN6MatrixC2Ei
// MATCH 0x7d97a4 _ZN6Matrix11SetIdentityEv
// MATCH 0x7d97d0 _ZN6MatrixC2ERKS_
// MATCH 0x7d9854 _ZN6Matrix7SetViewEffffff
// MATCH 0x7d98c4 _ZN6Matrix3SetERK4Vec3f
// MATCH 0x7d9970 _ZNK6Matrix6InvertERS_
// MATCH 0x7d9cc4 _ZN6MatrixaSERKS_
// MATCH 0x7d9cd8 _ZNK6MatrixmlERKS_
// MATCH 0x7d9e34 _ZNK6MatrixmlERK4Vec3
// MATCH 0x7d9e84 _ZNK6MatrixmlERK4Vec2
// MATCH 0x7d9eac _ZNK6Matrix9TransformERK4Vec2RS0_
// MATCH 0x7d9ef0 _ZNK6Matrix13TransformIntoERK4Vec2RS0_
// MATCH 0x7d9f18 _ZN6Matrix11SetRotationERKf
// MATCH 0x7d9f90 _ZN6Matrix5ScaleERK4Vec2
// MATCH 0x7da004 _ZN6Matrix9TranslateERK4Vec2
// 4 by 4 matrices, by columns.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "matrix.h"
#include <string.h>

Matrix::Matrix(int identity) {
  if (identity) {
    SetIdentity();
  } else {
    memset(m, 0, sizeof(m));
  }
}

void Matrix::SetIdentity() {
  memset(m, 0, sizeof(m));
  m[0] = m[5] = m[10] = m[15] = 1;
}

Matrix::Matrix(const Matrix &o) {
  m[0] = o.m[0];
  m[1] = o.m[1];
  m[2] = o.m[2];
  m[3] = o.m[3];
  m[4] = o.m[4];
  m[5] = o.m[5];
  m[6] = o.m[6];
  m[7] = o.m[7];
  m[8] = o.m[8];
  m[9] = o.m[9];
  m[10] = o.m[10];
  m[11] = o.m[11];
  m[12] = o.m[12];
  m[13] = o.m[13];
  m[14] = o.m[14];
  m[15] = o.m[15];
}

void Matrix::SetView(float left, float right, float bottom, float top, float nearest, float farthest) {
  float x = -(left + right) / (right - left), y = -(bottom + top) / (top - bottom), z = -(nearest + farthest) / (farthest - nearest);
  m[0] = 2 / (right - left);
  m[1] = 0;
  m[2] = 0;
  m[3] = 0;
  m[4] = 0;
  m[5] = 2 / (top - bottom);
  m[6] = 0;
  m[7] = 0;
  m[8] = 0;
  m[9] = 0;
  m[10] = 2 / (farthest - nearest);
  m[11] = 0;
  m[12] = x;
  m[13] = y;
  m[14] = z;
  m[15] = 1;
}

void Matrix::Set(const Vec3 &at, float degrees) {
  SetIdentity();
  m[12] = at.x;
  m[13] = at.y;
  if (degrees != 0) {
    float c = Cos(degrees * 3.1415927f / 180);
    float s = Sin(degrees * 3.1415927f / 180);
    m[0] = c;
    m[1] = s;
    m[4] = -s;
    m[5] = c;
  }
}

// By 2 by 2 blocks, the way of Geometric Tools. False when there is no inverse.
bool Matrix::Invert(Matrix &out) const {
  float a0 = m[0] * m[5] - m[1] * m[4];
  float a1 = m[0] * m[6] - m[2] * m[4];
  float a2 = m[0] * m[7] - m[3] * m[4];
  float a3 = m[1] * m[6] - m[2] * m[5];
  float a4 = m[1] * m[7] - m[3] * m[5];
  float a5 = m[2] * m[7] - m[3] * m[6];
  float b0 = m[8] * m[13] - m[9] * m[12];
  float b1 = m[8] * m[14] - m[10] * m[12];
  float b2 = m[8] * m[15] - m[11] * m[12];
  float b3 = m[9] * m[14] - m[10] * m[13];
  float b4 = m[9] * m[15] - m[11] * m[13];
  float b5 = m[10] * m[15] - m[11] * m[14];
  float d = a0 * b5 - a1 * b4 + a2 * b3 + a3 * b2 - a4 * b1 + a5 * b0;
  bool possible = Abs(d) > 1e-5f;
  if (possible) {
    out.m[0] = m[5] * b5 - m[6] * b4 + m[7] * b3;
    out.m[4] = -m[4] * b5 + m[6] * b2 - m[7] * b1;
    out.m[8] = m[4] * b4 - m[5] * b2 + m[7] * b0;
    out.m[12] = -m[4] * b3 + m[5] * b1 - m[6] * b0;
    out.m[1] = -m[1] * b5 + m[2] * b4 - m[3] * b3;
    out.m[5] = m[0] * b5 - m[2] * b2 + m[3] * b1;
    out.m[9] = -m[0] * b4 + m[1] * b2 - m[3] * b0;
    out.m[13] = m[0] * b3 - m[1] * b1 + m[2] * b0;
    out.m[2] = m[13] * a5 - m[14] * a4 + m[15] * a3;
    out.m[6] = -m[12] * a5 + m[14] * a2 - m[15] * a1;
    out.m[10] = m[12] * a4 - m[13] * a2 + m[15] * a0;
    out.m[14] = -m[12] * a3 + m[13] * a1 - m[14] * a0;
    out.m[3] = -m[9] * a5 + m[10] * a4 - m[11] * a3;
    out.m[7] = m[8] * a5 - m[10] * a2 + m[11] * a1;
    out.m[11] = -m[8] * a4 + m[9] * a2 - m[11] * a0;
    out.m[15] = m[8] * a3 - m[9] * a1 + m[10] * a0;
    float k = 1 / d;
    out.m[0] *= k;
    out.m[1] *= k;
    out.m[2] *= k;
    out.m[3] *= k;
    out.m[4] *= k;
    out.m[5] *= k;
    out.m[6] *= k;
    out.m[7] *= k;
    out.m[8] *= k;
    out.m[9] *= k;
    out.m[10] *= k;
    out.m[11] *= k;
    out.m[12] *= k;
    out.m[13] *= k;
    out.m[14] *= k;
    out.m[15] *= k;
  }
  return possible;
}

Matrix &Matrix::operator=(const Matrix &o) {
  memcpy(m, o.m, sizeof(m));
  return *this;
}

Matrix Matrix::operator*(const Matrix &o) const {
  Matrix r;
  for (int c = 0; c < 4; ++c) {
    for (int i = 0; i < 4; ++i) {
      r.m[4 * c + i] =
          m[i] * o.m[4 * c] + m[4 + i] * o.m[4 * c + 1] + m[8 + i] * o.m[4 * c + 2] + m[12 + i] * o.m[4 * c + 3];
    }
  }
  return r;
}

Vec3 Matrix::operator*(const Vec3 &v) const {
  return Vec3(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12], v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
              v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}

Vec2 Matrix::operator*(const Vec2 &v) const {
  return Vec2(m[12] + (v.x * m[0] + v.y * m[4]), m[13] + (v.x * m[1] + v.y * m[5]));
}

void Matrix::Transform(const Vec2 &v, Vec2 &out) const {
  out.x = m[12] + (v.x * m[0] + v.y * m[4]);
  out.y = m[13] + (v.x * m[1] + v.y * m[5]);
}

void Matrix::TransformInto(const Vec2 &v, Vec2 &out) const { out = *this * v; }

void Matrix::SetRotation(const float &degrees) {
  float c = Cos(degrees * 3.1415927f / 180);
  float s = Sin(degrees * 3.1415927f / 180);
  m[0] = c;
  m[1] = s;
  m[4] = -s;
  m[5] = c;
}

void Matrix::Scale(const Vec2 &s) {
  m[0] = s.x * m[0];
  m[1] = s.x * m[1];
  m[2] = s.x * m[2];
  m[3] = s.x * m[3];
  m[4] = s.y * m[4];
  m[5] = s.y * m[5];
  m[6] = s.y * m[6];
  m[7] = s.y * m[7];
}

void Matrix::Translate(const Vec2 &v) {
  m[12] += v.x * m[0] + v.y * m[4];
  m[13] += v.x * m[1] + v.y * m[5];
  m[14] += v.x * m[2] + v.y * m[6];
  m[15] += v.x * m[3] + v.y * m[7];
}
