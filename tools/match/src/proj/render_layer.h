// The part of the renderer that isn't of a graphics library. CRenderLayer and CShaderManager are in the binary, the rest of the names is ours.
#pragma once
#include "matrix.h"

struct CShader {
  char pad0[0x20];
  size_t id;                                       // +0x20, hash of its name
};
class CShaderManager {
public:
  CShader *GetShader(size_t id);                   // 0x830298
  bool UseShader(size_t id);                       // name in the binary
  void Apply(CShader *shader);                     // 0x831794
};

class CRenderLayer {
public:
  CRenderLayer();                                  // 0x826428
  virtual ~CRenderLayer();                         // 0x826490
  virtual void Unknown2() = 0;
  virtual void Unknown3() = 0;
  virtual void Unknown4() = 0;
  virtual bool SetShader(const size_t &id);        // 0x8264bc
  virtual void Unknown6() = 0;
  virtual void PrepareShader(CShader *shader) = 0;
  virtual void Unknown8() = 0;
  virtual void Unknown9() = 0;
  virtual void Unknown10() = 0;
  virtual void Unknown11() = 0;
  virtual void Unknown12() = 0;
  virtual void Unknown13() = 0;
  virtual void Unknown14() = 0;
  virtual void Unknown15() = 0;
  virtual void Unknown16() = 0;
  virtual void Unknown17() = 0;
  virtual void Unknown18() = 0;
  virtual void Unknown19() = 0;
  void ApplyShader();                              // 0x82658c

protected:
  size_t unknown8;
  Matrix view;                                     // +0x10
  CMatrixStack model, projection;                  // +0x50, +0xb0
  CShaderManager *shaders;                         // +0x110
  CShader *shader;
  size_t unknown120;
  int unknown128;
};
