// The clock and keyframes of an animated sprite. CAnimationSystem, tKeyframeVector and the names of Add and
// GetTimelineChangeFlags are in the binary, the rest is ours.
#pragma once
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "colour.h"
#include "vec2.h"

class CCompoundSprite;
class CSprite;

// What a keyframe sets.
enum EKeyframeFlags { CHANGES_ANCHORS = 0x8, CHANGES_COLOUR = 0x10, CHANGES_ONLY_VISIBLE = 0x20 };

struct SKeyframeValues {
  // Between two keyframes, nothing but the visibility if `from` is hidden.
  void SetBetween(const SKeyframeValues &from, const SKeyframeValues &to, const float &t);  // 0x74c6e8
  Vec2 position, scale;
  float angle;               // +0x10
  int anchorX, anchorY;
  CColour colour;            // +0x1c
  bool visible;              // +0x20
  unsigned char flags;       // EKeyframeFlags
};
struct SKeyframe {
  virtual ~SKeyframe() {}
  float time;                // +0x8
  unsigned index;            // +0xc, in its timeline, -1 = not known
  SKeyframeValues values;    // +0x10
};
typedef std::vector<SKeyframe *> tKeyframeVector;

struct STimedEvent {
  std::string type, name;
};
// A named value of an animation.
struct SCustomVariable {
  enum EType { NONE, FLOAT, UNSIGNED, INT, POINT, UNSIGNEDS, FLOATS };
  template <class T> struct SArray {
    SArray(const std::vector<T> &from) {
      unsigned n = from.size();
      values = new T[n];
      memcpy(values, from.data(), n * sizeof(T));
      count = n;
    }
    T *values;
    int count;
  };
  std::string name;
  int type;                  // +0x18, EType
  union {                    // +0x20
    float f;
    unsigned u;
    int i;
    Vec2 *point;
    SArray<unsigned> *unsigneds;
    SArray<float> *floats;
  };
};

class CAnimationSystem {
public:
  enum EState { STOPPED, PLAYING, LOOPING, STATE_3, PLAYING_TO, PLAYING_BACK_TO, LOOPING_PART };

  CAnimationSystem(CCompoundSprite *owner);                              // 0x74b8a0
  CAnimationSystem(const CAnimationSystem &other, CCompoundSprite *owner);  // 0x74b978
  ~CAnimationSystem();                                                   // 0x74bae4
  void Update(const float &dt);                                          // 0x74bb30
  void SetTime(const float &time, bool children);                        // 0x74bcf4
  void SetSpeed(float speed, bool children);                             // 0x74be5c
  void Add(unsigned part, tKeyframeVector *keys);                        // 0x74becc
  void AddEvent(const float &time, STimedEvent *event);                  // 0x74c1a4
  void AddVariable(SCustomVariable *v);                                 // 0x74c298
  void Play(bool once);                                                  // 0x74c800
  void GoTo(float time);                                                 // 0x74c83c, plays until then
  void PlayToEnd(bool children);                                         // 0x74c854
  void LoopChildren(bool withTheirs);                                    // 0x74c8dc
  void Loop(bool children);                                              // 0x74c940
  void StopAll();                                                        // 0x74c9ac
  void PlayToStart(float speed, bool children);                          // 0x74ca0c
  SCustomVariable *Find(const std::string &name);                        // 0x74cacc
  const SKeyframe *GetFirstFrame() const;                                // 0x74cbac, the first after the start
  unsigned GetTimelineChangeFlags(unsigned part) const;                  // 0x74cc68

  void GoToEnd() {
    SetTime(0, false);
    GoTo(length - 0.005f);
  }
  void Rewind() { SetTime(0, false); }
  void Stop() {
    SetTime(0, false);
    state = STOPPED;
  }
  bool IsPlaying() const { return state >= PLAYING && state <= PLAYING_BACK_TO; }

  float length, time, speed, lastTime;
private:
  struct SSpan {
    SSpan() : from(0), to(0) {}
    SKeyframe *from, *to;
  };
  void Apply(CSprite *part, const tKeyframeVector &keys, SSpan &span);  // 0x74c3a8

  std::map<unsigned, tKeyframeVector *> timelines;  // +0x10, by part
  std::map<float, STimedEvent *> events;            // +0x28
  std::vector<SCustomVariable *> variables;         // +0x40
  std::vector<SSpan> spans;                         // +0x58, the current keyframes of each timeline
public:
  int state;                                        // +0x70
private:
  float target;                                     // +0x74
  float loopStart, loopEnd;                         // +0x78
  CCompoundSprite *owner;                           // +0x80
  SKeyframeValues current;                          // +0x88
};
