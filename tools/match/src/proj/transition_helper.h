// Animated values in groups: each one changes a sprite, a text or another object while it runs. CTransitionHelper, its event, Start and
// Process are in the binary, the other names are ours.
#pragma once
#include <string>
#include <vector>
#include "colour.h"
#include "events.h"
#include "transitions.h"
#include "vec2.h"

class CSprite;
class CTextObject;
class CColouredQuad;
class CBaseButton;
class CBasePositionableObject;
class CTransitionHelper;
struct GameTime;

class CTransitionHelperEvent_TransitionEnded : public IEvent {
public:
  CTransitionHelperEvent_TransitionEnded(CTransitionHelper *h, int g) : helper(h), group(g) {}
  virtual ~CTransitionHelperEvent_TransitionEnded() {}
  CTransitionHelper *helper;                       // +0x8
  int group;                                       // +0x10
};

enum eTransitionContent {
  CONTENT_NONE,
  CONTENT_SPRITE_ALPHA,
  CONTENT_SPRITE_SCALE,
  CONTENT_SPRITE_SIZE,
  CONTENT_QUAD_SIZE,
  CONTENT_QUAD_ALPHA,
  CONTENT_QUAD_COLOUR,
  CONTENT_POSITION,
  CONTENT_TEXT_TYPED,                              // appears letter by letter
  CONTENT_TEXT_ALPHA,
  CONTENT_TEXT_TINT,
  CONTENT_TEXT_TYPED_AFTER,
  CONTENT_ANIMATION,                               // starts at the end
  CONTENT_TEXT_NUMBER,
  CONTENT_TEXT_TIME,                               // minutes and seconds
  CONTENT_FLOAT,
  CONTENT_BUTTON_ON,
  CONTENT_BUTTON_OFF,
  CONTENT_SCALE,
  CONTENT_ANGLE,
  CONTENT_SHOW,
  CONTENT_HIDE
};

// Two or four numbers that go along with the animated value.
struct STransitionRange {
  STransitionRange() : r(0), g(0), b(0), a(0) {}
  STransitionRange(const Vec2 &v) : r(v.x), g(v.y), b(0), a(0) {}
  const Vec2 &AsVec2() const { return *(const Vec2 *)this; }
  const SFloatColour &AsColour() const { return *(const SFloatColour *)this; }
  float r, g, b, a;
};

struct STransitionCell {
  STransitionCell()
      : id(-1), running(false), loop(false), format(""), unknown60(""), sprite(0), unknown80(0), text(0), object(0), quad(0), button(0), value(0) {}
  TRANS_ID id;
  TRANSITION_TYPE curve;                           // +0x4
  int group;                                       // +0x8
  bool running;                                    // +0xc
  bool withChildren;                               // +0xd
  bool loop;                                       // +0xe
  bool setAtStart;                                 // +0xf
  float seconds;                                   // +0x10
  float delay;                                     // +0x14
  float from, to;                                  // +0x18
  STransitionRange first, last;                    // +0x20
  eTransitionContent content;                      // +0x40
  std::string format;                              // +0x48
  std::string unknown60;                           // +0x60
  CSprite *sprite;                                 // +0x78
  void *unknown80;
  CTextObject *text;                               // +0x88
  CBasePositionableObject *object;                 // +0x90
  CColouredQuad *quad;                             // +0x98
  CBaseButton *button;                             // +0xa0
  float *value;                                    // +0xa8
};

struct STransitionGroup {
  STransitionGroup(int i) : id(i), left(0), active(false), over(false), remove(false), plays(0), loops(0) {}
  int id;
  int left;                                        // +0x4, cells that still run
  bool active;                                     // +0x8
  bool over;                                       // +0x9
  bool remove;                                     // +0xa, goes when it is over
  int plays;                                       // +0xc
  int loops;                                       // +0x10, -1 is for ever
  std::vector<STransitionCell *> cells;            // +0x18
};

class CTransitionHelper {
public:
  CTransitionHelper(CTransitions *transitions, const std::string &name, CEventManager *events);  // 0x85e308
  ~CTransitionHelper();                            // 0x85e3d0
  int Add(int group, eTransitionContent content, void *target, const std::string &format, float from, float to, float seconds,
          float delay, const STransitionRange &first, const STransitionRange &last, bool withChildren, bool loop,
          TRANSITION_TYPE curve, bool setAtStart);   // 0x85e564
  int FindGroup(int id, bool create);              // 0x85e858, -1 when there is none
  void Remove(int group);                          // 0x85ea14
  int AddSpriteAlpha(int group, CSprite *sprite, float seconds, float delay, bool withChildren, TRANSITION_TYPE curve, bool setAtStart);  // 0x85eb88
  void AddScale(int group, CBasePositionableObject *object, float seconds, float delay, Vec2 first, Vec2 last, TRANSITION_TYPE curve,
                bool setAtStart);                  // 0x85ec1c
  void AddShow(int group, CBasePositionableObject *object, float delay);   // 0x85ecbc
  void Start(int group, float speed, bool unused);   // 0x85ed44, speed scales the times
  void Process(const GameTime &time);              // 0x85f128

private:
  std::string name;
  CTransitions *transitions;                       // +0x18
  CEventManager *events;                           // +0x20
  int unknown28;
  std::vector<STransitionGroup *> groups;          // +0x30
  std::vector<eTransitionContent> unknown48;  // not int, unsigned or float, never filled
};
void SetAlphaOfAll(CBasePositionableObject *object, const float &alpha);   // 0x860038
