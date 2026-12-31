// BTD5
// MATCH 0x8788c4 __cxx_global_array_dtor
// MATCH 0x8789e8 _GLOBAL__sub_I_ByteSwap.cpp
// MATCH 0x878b48 _Z9SwapBytesPhjj
//
// Turns the bytes of each number around, on a machine whose numbers end with their low byte. File and names are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include <stdint.h>

// `size`: bytes of a number. The first byte of `size` itself tells the byte order, so this does nothing on ARM.
void SwapBytes(uint8_t *data, unsigned size, unsigned count) {
  if (*(uint8_t *)&size) return;
  for (unsigned i = 0; i < count; ++i) {
    uint8_t *number = &data[i * size];
    for (unsigned j = 0; j < size / 2; ++j) {
      uint8_t byte = number[j];
      number[j] = number[size - 1 - j];
      number[size - 1 - j] = byte;
    }
  }
}
