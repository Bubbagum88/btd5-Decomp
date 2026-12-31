// BTD5
// MATCH 0x87a990 __cxx_global_array_dtor
// MATCH 0x87aab4 _GLOBAL__sub_I_WAVData.cpp
// MATCH 0x87abf0 _ZN8CWAVDataC2Ev
// MATCH 0x87ac2c _ZN8CWAVDataD2Ev
// MATCH 0x87ac58 _ZN8CWAVDataD0Ev
// MATCH 0x87ac84 _ZN8CWAVData7ReadWAVER13CBinaryReader
// MATCH 0x87b25c _ZN12StringHelper6FormatI10eWAVFormatEENSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEES8_T_
// MATCH 0x87b454 _ZN8CWAVData7SetGainEf
// MATCH 0x87b500 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEE10eWAVFormatEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x87b504 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEE10eWAVFormatEEvRNS3_13basic_ostreamIT_T0_EEPKv
//
// Reads WAV files. See wav_data.h for the names.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "wav_data.h"
#include "assert_reporter.h"
#include "events.h"
#include "string_helper.h"

CWAVData::CWAVData()
    : formatSize(0), format(0), audioFormat(WAV_NONE), channels(0), sampleRate(0), bytesPerSecond(0), blockAlign(0), bits(0), riff(0),
      riffSize(0), riffType(0), size(0), data(0), isFloat(false), gain(1) {}

CWAVData::~CWAVData() {
  if (data) {
    delete[] data;
    data = 0;
  }
}

static inline void ToFloats(const int16 *from, float *to, int32 size) {
  for (uint32 i = 0; i < size / 2; ++i) to[i] = from[i] / 32768.f;
}
static inline void ToFloats(const uint8 *from, float *to, uint32 count) {
  for (uint32 i = 0; i < count; ++i) to[i] = ((from[i] << 8) - 32768) / 32768.f;
}

bool CWAVData::ReadWAV(CBinaryReader &reader) {
  reader.littleEndian = true;
  int32 chunk = 0;
  while (true) {
    reader.Read32(&chunk);
    if (chunk == 0x20746d66) {  // "fmt "
      reader.Read32(&formatSize);
      reader.Read16(&format);
      audioFormat = (eWAVFormat)format;
      reader.Read16(&channels);
      reader.Read32(&sampleRate);
      reader.Read32(&bytesPerSecond);
      reader.Read16(&blockAlign);
      reader.Read16(&bits);
      if (formatSize == 18) {
        int32 extra = 0;
        reader.Read32(&extra);
        reader.Seek(extra, CBinaryReader::FROM_HERE);
      }
      if (channels != 1 && channels != 2) {
        LogProblem(0, "Android audio system does not currently support anything other than mono/stereo.", "Audio/WAVData.cpp",
                   __PRETTY_FUNCTION__, 0x67);
        return false;
      }
      if (sampleRate != 22050) {
        LogProblem(0, "Android audio system does not currently support samplerate other than 22,050 hz.", "Audio/WAVData.cpp",
                   __PRETTY_FUNCTION__, 0x6c);
        return false;
      }
    } else if (chunk == 0x46464952) {  // "RIFF"
      riff = chunk;
      reader.Read32(&riffSize);
      reader.Read32(&riffType);
    } else if (chunk == 0x61746164) {  // "data"
      reader.Read32(&size);
      if (data) {
        delete[] data;
        data = 0;
      }
      data = new uint8[size];
      if (!reader.ReadBytes(data, size)) {
        NKAssertReporter::Instance().Report("Audio/WAVData.cpp", __PRETTY_FUNCTION__, 0x89,
                                            "Failed to read %d bytes of wav data @ offset %d with %d bytes remaining.", size,
                                            reader.position, reader.GetRemaining());
        return true;
      }
      if (audioFormat == WAV_PCM) {
        if (bits == 8) {
          float *to = new float[size * 4];
          ToFloats(data, to, size);
          delete[] data;
          size = size * 4;
          data = (uint8 *)to;
          blockAlign = 4;
          bits = 32;
          isFloat = true;
        } else if (bits == 16) {
          int16 *from = (int16 *)data;
          float *to = new float[size * 2];
          ToFloats(from, to, size);
          delete[] data;
          size = size * 2;
          data = (uint8 *)to;
          blockAlign = 4;
          bits = 32;
          isFloat = true;
        }
      } else if (audioFormat == WAV_FLOAT) {
        isFloat = true;
      } else {
        LogProblem(0, StringHelper::Format("Unhandled WAV format: %d.", audioFormat).c_str(), "Audio/WAVData.cpp", __PRETTY_FUNCTION__,
                   0xa3);
      }
      return true;
    } else {
      int32 length = 0;
      reader.Read32(&length);
      reader.Seek(length, CBinaryReader::FROM_HERE);
    }
  }
}

void CWAVData::SetGain(float gain) {
  if (!isFloat)
    LogProblem(0, "Setting gain not implemented for non-float data.", "Audio/WAVData.cpp", __PRETTY_FUNCTION__, 0x17c);
  float *samples = (float *)data;
  uint32 count = size;
  for (uint32 i = 0; i < count; ++i) samples[i] *= 0.5f;  // not the value that it is given
}
