// Base of everything placed on a map. CBasePositionableObject is in the binary, member names are ours.
#pragma once
#include "mc_min.h"

class CBasePositionableObject {
public:
  CBasePositionableObject();                // 0xb6fdbc
  virtual ~CBasePositionableObject();       // 0xb6fe94
  virtual void Draw(int pass);
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void vf25();
  virtual void vf26();
  virtual void vf27();
  virtual void vf28();
  virtual void vf29();
  virtual void vf30();
  virtual void vf31();
  virtual void vf32();
  virtual const float *GetPosition() const;  // x, y
  virtual void vf34();
  virtual void vf35();
  virtual void vf36();
  virtual void vf37();
  virtual void vf38();
  virtual void vf39();
  virtual void vf40();
  virtual void UpdateMatrix(int pass);

  // Recomputes this object's matrix and its children's before the next use.
  void MarkMoved();                         // 0xb7010c
  void UseMatrixOf(CBasePositionableObject *other);  // 0xb70508
  void SetPosition(float x_, float y_) {
    x = x_;
    y = y_;
    MarkMoved();
  }

private:
  char pad8[0xa8];
public:
  float x, y;                // +0xb0
private:
  char padb8[0x10];
};
