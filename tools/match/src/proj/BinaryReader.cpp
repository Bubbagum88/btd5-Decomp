// BTD5
// MATCH 0x78eb10 _GLOBAL__sub_I_BinaryReader.cpp
// MATCH 0x78eb3c _ZN13CBinaryReaderC2EPhj
// MATCH 0x78eb54 _ZN13CBinaryReaderD2Ev
// MATCH 0x78eb58 _ZN13CBinaryReaderD0Ev
// MATCH 0x78eb5c _ZN13CBinaryReader6Read16EPv
// MATCH 0x78ebac _ZN13CBinaryReader6Read32EPv
// MATCH 0x78ec4c _ZN13CBinaryReader9ReadBytesEPvj
// MATCH 0x78eca8 _ZNK13CBinaryReader12GetRemainingEv
// MATCH 0x78ecb8 _ZN13CBinaryReader4SeekEjNS_7eOriginE
//
// Numbers of either byte order from memory. See wav_data.h for the names.
#include <boost/system/error_code.hpp>
#include "wav_data.h"
#include <string.h>

CBinaryReader::CBinaryReader(uint8 *data, uint32 position) : data(data), position(position), size(0), littleEndian(false) {}

CBinaryReader::~CBinaryReader() {}

void CBinaryReader::Read16(void *value) {
  uint8 *bytes = (uint8 *)value;
  if (littleEndian) {
    bytes[0] = data[position];
    bytes[1] = data[position + 1];
  } else {
    bytes[0] = data[position + 1];
    bytes[1] = data[position];
  }
  position += 2;
}

void CBinaryReader::Read32(void *value) {
  uint8 *bytes = (uint8 *)value;
  if (littleEndian) {
    bytes[0] = data[position];
    bytes[1] = data[position + 1];
    bytes[2] = data[position + 2];
    bytes[3] = data[position + 3];
  } else {
    bytes[0] = data[position + 3];
    bytes[1] = data[position + 2];
    bytes[2] = data[position + 1];
    bytes[3] = data[position];
  }
  position += 4;
}

bool CBinaryReader::ReadBytes(void *to, uint32 length) {
  if (length > GetRemaining()) return false;
  memcpy(to, data + position, length);
  position += length;
  return true;
}

uint32 CBinaryReader::GetRemaining() const {
  if (position > size) return 0;
  return size - position;
}

void CBinaryReader::Seek(uint32 to, eOrigin origin) {
  if (origin == FROM_START) position = to;
  else if (origin == FROM_HERE) position += to;
}
