// BTD5
// MATCH 0x7da070 _ZN12CMatrixStackC2Ev
// MATCH 0x7da0cc _ZN12CMatrixStackD2Ev
// MATCH 0x7da0f0 _ZN12CMatrixStackD0Ev
// MATCH 0x7da120 _ZN12CMatrixStack4PushEv
// MATCH 0x7da170 _ZN12CMatrixStack3PopEv
// MATCH 0x7da1a4 _ZN12CMatrixStack3GetEv
// MATCH 0x7da1ac _ZNSt6__ndk16vectorI6MatrixNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// The matrices of nested objects.
#include "matrix.h"

CMatrixStack::CMatrixStack() : current(true) {}

CMatrixStack::~CMatrixStack() {}

void CMatrixStack::Push() { stack.push_back(current); }

void CMatrixStack::Pop() {
  if (!stack.empty()) {
    current = stack.back();
    stack.pop_back();
  }
}

Matrix &CMatrixStack::Get() { return current; }
