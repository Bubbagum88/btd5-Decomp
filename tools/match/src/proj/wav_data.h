// Sound data. CBinaryReader, CWAVData and its ReadWAV and SetGain are in the binary, the other names are ours.
#pragma once
#include <stdint.h>

typedef uint8_t uint8;
typedef int16_t int16;
typedef uint16_t uint16;
typedef int32_t int32;
typedef uint32_t uint32;

// Reads numbers of either byte order from memory.
class CBinaryReader {
public:
  enum eOrigin { FROM_START = 0, FROM_HERE = 1 };

  CBinaryReader(uint8 *data, uint32 position);         // 0x78eb3c
  virtual ~CBinaryReader();                            // 0x78eb54
  void Read16(void *value);                            // 0x78eb5c
  void Read32(void *value);                            // 0x78ebac
  bool ReadBytes(void *to, uint32 length);             // 0x78ec4c
  uint32 GetRemaining() const;                         // 0x78eca8
  void Seek(uint32 to, eOrigin origin);                // 0x78ecb8

  uint8 *data;        // +0x8
  uint32 position;    // +0x10
  uint32 size;        // +0x14
  bool littleEndian;  // +0x18
};

enum eWAVFormat { WAV_NONE, WAV_PCM, WAV_FLOAT = 3 };

class CWAVData {
public:
  CWAVData();                           // 0x87abf0
  virtual ~CWAVData();                  // 0x87ac2c
  bool ReadWAV(CBinaryReader &reader);  // 0x87ac84, turns the samples into floats
  void SetGain(float gain);             // 0x87b454

  int32 formatSize;      // +0x8
  int16 format;          // +0xc, 1 = whole numbers, 3 = floats
  eWAVFormat audioFormat;  // +0x10
  uint16 channels;       // +0x14
  int32 sampleRate;      // +0x18
  int32 bytesPerSecond;  // +0x1c
  int16 blockAlign;      // +0x20
  int16 bits;            // +0x22
  int32 riff;            // +0x24
  int32 riffSize;        // +0x28
  int32 riffType;        // +0x2c
  int32 size;            // +0x30, bytes
  uint8 *data;           // +0x38
  bool isFloat;          // +0x40
  float gain;            // +0x44
};
