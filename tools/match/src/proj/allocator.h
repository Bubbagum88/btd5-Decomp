// Hands out memory of one block in order. CLinearAllocator is in the binary, the rest of the names is ours.
#pragma once
#include <cstddef>

class CLinearAllocator {
public:
  CLinearAllocator(void *memory, size_t size);              // 0x829034
  virtual ~CLinearAllocator();                              // 0x829098
  virtual void *Allocate(size_t size, size_t alignment);    // 0x829048
  virtual void Free(void *);                                // 0x82908c
  void Reset();                                             // 0x829090
private:
  void *memory;
  size_t size, used;
};
