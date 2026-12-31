// The mixer of the Android sound player. CAudioStream with its eAudioStreamCommand, AddCommand, GetAudioChannel,
// ProcessSoundRingBuffer and ReadSamples, CAudioChannel, CAudioPlayer, CCallbackContext and tAudioRingBuffer are in
// the binary, the other names are ours.
#pragma once
#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>
#include <atomic>
#include <vector>
#include "sound.h"
#include "wav_data.h"

// A queue between two threads: one adds and one takes.
template <class T, size_t SIZE> class CRingBuffer {
public:
  CRingBuffer() : tail(0), head(0) {}
  bool Push(const T &item) {
    const size_t at = tail.load(std::memory_order_relaxed);
    const size_t next = Next(at);
    if (next == head.load(std::memory_order_acquire)) return false;
    items[at] = item;
    tail.store(next, std::memory_order_release);
    return true;
  }
  bool Pop(T &item) {
    const size_t at = head.load(std::memory_order_relaxed);
    if (at == tail.load(std::memory_order_acquire)) return false;
    item = items[at];
    head.store(Next(at), std::memory_order_release);
    return true;
  }
  // Takes up to `most` items and gives how many there were.
  uint32_t Read(T *to, uint32_t most) {
    size_t at = head.load(std::memory_order_relaxed);
    const size_t end = tail.load(std::memory_order_acquire);
    uint32_t count = 0;
    while (at != end && count < most) {
      to[count] = items[at];
      at = Next(at);
      ++count;
    }
    head.store(at, std::memory_order_release);
    return count;
  }

private:
  static size_t Next(size_t at) { return (at + 1) % SIZE; }

  T items[SIZE];
  std::atomic<size_t> tail;
  std::atomic<size_t> head;
};
typedef CRingBuffer<int16, 0x10000> tAudioRingBuffer;

// Plays one sound at a time.
class CAudioChannel {
public:
  enum eState { FREE = 0, PLAYING = 1, PAUSED = 2 };

  CAudioChannel() : position(0), sound(0), started(0), state(FREE) {}
  virtual ~CAudioChannel();  // 0x78e014

  void Play(CLoadedSound *next);
  bool IsFree() const { return !sound || state == FREE; }
  void Clear() {
    if (sound) {
      sound->channel = 0;
      sound = 0;
    }
    position = 0;
    started = 0;
    state = FREE;
  }

  uint32 position;      // +0x8, bytes
  CLoadedSound *sound;  // +0x10
  double started;       // +0x18, time
  eState state;         // +0x20
};

class CAudioStream {
public:
  enum eAudioStreamCommand {
    COMMAND_NONE = 0,
    COMMAND_PLAY = 1,
    COMMAND_PAUSE = 2,
    COMMAND_RESUME = 3,
    COMMAND_REWIND = 4,
    COMMAND_STOP = 5,
    COMMAND_PAUSE_ALL = 6,
    COMMAND_RESUME_ALL = 7,
    COMMAND_UNLOAD = 8
  };

  CAudioStream(uint32 channelCount, uint32 sampleRate);                // 0x78e01c, the rate in thousandths of a hertz
  virtual ~CAudioStream();                                             // 0x78e298
  void ProcessSoundRingBuffer();                                       // 0x78e3d4
  void AddCommand(class CLoadedSound *sound, eAudioStreamCommand command);  // 0x78e6ac
  void ReadSamples(tAudioRingBuffer &to, uint32 count);                // 0x78e744

private:
  struct SCommand {
    SCommand() : sound(0), command(COMMAND_NONE) {}
    SCommand(CLoadedSound *sound, eAudioStreamCommand command) : sound(sound), command(command) {}
    CLoadedSound *sound;
    eAudioStreamCommand command;
  };

  CAudioChannel *GetAudioChannel(class CLoadedSound *sound);

  std::vector<CAudioChannel *> channels;   // +0x8
  CRingBuffer<void *, 0x400> unknown20;    // never used
  CRingBuffer<SCommand, 0x400> commands;   // +0x2030
  float *mix;                              // +0x6040
  uint32 sampleRate;                       // +0x6048
  double timeStep;                         // +0x6050, half of the time between two samples
  // The volume goes down while the mix is too loud.
  float threshold;                         // +0x6058
  float ratio;                             // +0x605c
  bool limiting;                           // +0x6060
  float loudest;                           // +0x6064
  float gain;                              // +0x6068
  float lowestGain;                        // +0x606c
  float unknown6070;
  double lastLoud;                         // +0x6078, time
  double holdTime;                         // +0x6080
  float gainSpeed;                         // +0x6088
};

struct CCallbackContext;

class CAudioPlayer {
public:
  enum eState { STOPPED = 0, STARTED = 1 };

  CAudioPlayer();           // 0x78ea80
  virtual ~CAudioPlayer();  // 0x78eab8

  eState state;                         // +0x8
  int id;                               // +0xc
  SLObjectItf object;                   // +0x10
  SLPlayItf play;                       // +0x18
  void *unknown20;
  void *unknown28;
  SLVolumeItf volume;                   // +0x30
  SLAndroidSimpleBufferQueueItf queue;  // +0x38
  CCallbackContext *context;            // +0x40
};
