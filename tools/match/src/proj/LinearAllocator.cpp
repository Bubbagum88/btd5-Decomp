// BTD5
// NEAR  0x829048 _ZN16CLinearAllocator8AllocateEmm
// MATCH 0x82908c _ZN16CLinearAllocator4FreeEPv
// MATCH 0x829098 _ZN16CLinearAllocatorD2Ev
// MATCH 0x82909c _ZN16CLinearAllocatorD0Ev
#include "allocator.h"

CLinearAllocator::CLinearAllocator(void *memory_, size_t size_) : memory(memory_), size(size_), used(0) {}

void *CLinearAllocator::Allocate(size_t bytes, size_t alignment) {
  char *next = (char *)memory + used;
  size_t over = (size_t)next & (alignment - 1);
  size_t padding = over ? alignment - over : 0;
  size_t after = used + bytes + padding;
  if (after > size) return 0;
  used = after;
  return next + padding;
}

void CLinearAllocator::Free(void *) {}

void CLinearAllocator::Reset() { used = 0; }

CLinearAllocator::~CLinearAllocator() {}
