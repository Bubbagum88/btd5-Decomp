// The buffer that the newer network code receives into. The class, its Search and the file name are in the binary, the other names are
// ours. Every public method takes the lock, also when another one that holds it calls it: the mutex is recursive.
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <boost/thread/recursive_mutex.hpp>

bool AssertFailed(int a, const char *message, const char *file, const char *function, int line);  // 0x752920

enum eReadState { kReadNothing = 0, kReadEmpty = 1, kReadPartial = 2, kReadAll = 3 };
// What a read did, with the numbers before and after it.
struct SReadResult {
  SReadResult() : state(kReadNothing), lengthBefore(0), lengthAfter(0), positionBefore(0), positionAfter(0) {}

  eReadState state;                                 // +0x0
  size_t lengthBefore, lengthAfter;                 // +0x8
  size_t positionBefore, positionAfter;             // +0x18
};

template <typename T, size_t uCapacity> class CRingBuffer {
public:
  // How much is in it.
  size_t GetLength() {
    mutex.lock();
    size_t length = Length();
    mutex.unlock();
    return length;
  }
  // Where the next read takes from, counted from the oldest byte.
  size_t GetPosition() {
    mutex.lock();
    size_t position = Position();
    mutex.unlock();
    return position;
  }
  void Seek(size_t position) {
    mutex.lock();
    next = first;
    size_t count = std::min(position, Length());
    for (size_t i = 0; i < count; ++i) next = Next(next);
    mutex.unlock();
  }
  void Rewind() {
    mutex.lock();
    next = first;
    mutex.unlock();
  }
  bool Read(T &value) {
    mutex.lock();
    size_t end = last;
    bool more = next != end;
    if (more) {
      value = data[next];
      next = Next(next);
    }
    mutex.unlock();
    return more;
  }
  SReadResult ReadChecked(T &value) {
    SReadResult result;
    mutex.lock();
    size_t lengthBefore = Length();
    size_t positionBefore = Position();
    eReadState state = kReadEmpty;
    if (next != last) {
      value = data[next];
      next = Next(next);
      state = kReadAll;
    }
    result.state = state;
    result.lengthBefore = lengthBefore;
    result.lengthAfter = Length();
    result.positionBefore = positionBefore;
    result.positionAfter = Position();
    mutex.unlock();
    return result;
  }
  // Drops the oldest bytes. Returns how many there were to drop.
  size_t Discard(size_t count) {
    mutex.lock();
    size_t i = 0;
    for (; i < count && first != last; ++i) {
      data[first] = T();
      first = Next(first);
      if (Next(next) == first) next = first;
    }
    mutex.unlock();
    return i;
  }
  void Clear() {
    mutex.lock();
    last = first = next = 0;
    mutex.unlock();
  }
  // Where the pattern starts, from the read position on. The length if it isn't there.
  size_t Search(const T *const pattern, const size_t count) {
    mutex.lock();
    size_t start = GetPosition();
    size_t length = GetLength();
    size_t at = start;
    bool found = false;
    while (at < length && !found) {
      if (length - at < count) {
        at = length;
        break;
      }
      Seek(at);
      for (size_t i = 0; i < count; ++i) {
        T value = T();
        if (!Read(value)) AssertFailed(0, "offset < GetLength() but Read() failed - this shouldn't be possible", "./Networking/Core/Buffering/RingBuffer.h", __PRETTY_FUNCTION__, 0x139);
        if (value != pattern[i]) break;
        if (i == count - 1) found = true;
      }
      if (!found) ++at;
    }
    Seek(start);
    mutex.unlock();
    return at;
  }

private:
  static size_t Next(size_t index) { return index + 1 == uCapacity + 1 ? 0 : index + 1; }
  size_t Length() const { return first <= last ? last - first : last - first + uCapacity + 1; }
  size_t Position() const { return first <= next ? next - first : next - first + uCapacity + 1; }

  size_t last, first, next;                         // +0x0, where the next byte goes, the oldest byte, the next one to read
  T data[uCapacity + 1];                            // +0x18
  boost::recursive_mutex mutex;                     // +0x10018
};
typedef CRingBuffer<uint8_t, 65535> tPacketReceiveBuffer;
