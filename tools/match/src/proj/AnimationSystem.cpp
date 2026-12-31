// BTD5
// MATCH 0x74bcf4 _ZN16CAnimationSystem7SetTimeERKfb
// MATCH 0x74c3a8 _ZN16CAnimationSystem5ApplyEP7CSpriteRKNSt6__ndk16vectorIP9SKeyframeNS2_9allocatorIS5_EEEERNS_5SSpanE
// MATCH 0x74c298 _ZN16CAnimationSystem8AddTrackEP15SAnimationTrack
// MATCH 0x74c83c _ZN16CAnimationSystem4GoToEf
// MATCH 0x74cbac _ZNK16CAnimationSystem13GetFirstFrameEv
// MATCH 0x74cc68 _ZNK16CAnimationSystem22GetTimelineChangeFlagsEj
// MATCH 0x74d658 _ZNSt6__ndk16vectorIP15SAnimationTrackNS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x74cebc _ZNSt6__ndk16__treeINS_12__value_typeIfP11STimedEventEENS_19__map_value_compareIfS4_NS_4lessIfEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// MATCH 0x74422c _ZNSt6__ndk16__treeINS_12__value_typeIjPNS_6vectorIP9SKeyframeNS_9allocatorIS4_EEEEEENS_19__map_value_compareIjS9_NS_4lessIjEELb1EEENS5_IS9_EEE7destroyEPNS_11__tree_nodeIS9_PvEE
// MATCH 0x36c170 _ZNSt6__ndk127__tree_balance_after_insertIPNS_16__tree_node_baseIPvEEEEvT_S5_
// MATCH 0x74b8a0 _ZN16CAnimationSystemC2EP15CCompoundSprite
// MATCH 0x74b978 _ZN16CAnimationSystemC2ERKS_P15CCompoundSprite
// MATCH 0x74bae4 _ZN16CAnimationSystemD2Ev
// MATCH 0x74bb30 _ZN16CAnimationSystem6UpdateERKf
// MATCH 0x74be5c _ZN16CAnimationSystem8SetSpeedEfb
// MATCH 0x74becc _ZN16CAnimationSystem3AddEjPNSt6__ndk16vectorIP9SKeyframeNS0_9allocatorIS3_EEEE
// MATCH 0x74c1a4 _ZN16CAnimationSystem8AddEventERKfP11STimedEvent
// MATCH 0x74c6e8 _ZN15SKeyframeValues10SetBetweenERKS_S1_RKf
// MATCH 0x74c800 _ZN16CAnimationSystem4PlayEb
// MATCH 0x74c854 _ZN16CAnimationSystem9PlayToEndEb
// MATCH 0x74c8dc _ZN16CAnimationSystem12LoopChildrenEb
// MATCH 0x74c940 _ZN16CAnimationSystem4LoopEb
// MATCH 0x74c9ac _ZN16CAnimationSystem7StopAllEv
// MATCH 0x74ca0c _ZN16CAnimationSystem11PlayToStartEfb
// MATCH 0x74cacc _ZN16CAnimationSystem4FindERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x74cd4c _ZNSt6__ndk16vectorIN16CAnimationSystem5SSpanENS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x74cef8 _ZNSt6__ndk16__treeINS_12__value_typeIjPNS_6vectorIP9SKeyframeNS_9allocatorIS4_EEEEEENS_19__map_value_compareIjS9_NS_4lessIjEELb1EEENS5_IS9_EEE14__assign_multiINS_21__tree_const_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEEEEvT_SN_
// MATCH 0x74d2a8 _ZNSt6__ndk16__treeINS_12__value_typeIfP11STimedEventEENS_19__map_value_compareIfS4_NS_4lessIfEELb1EEENS_9allocatorIS4_EEE14__assign_multiINS_21__tree_const_iteratorIS4_PNS_11__tree_nodeIS4_PvEElEEEEvT_SJ_
// MATCH 0x74b740 _GLOBAL__sub_I_AnimationSystem.cpp
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "sprite.h"
#include <cfloat>
#include <cmath>

extern bool reportsTimelines;              // 0xb6a630
float Floor(const float &x);               // 0x821dc0

CAnimationSystem::CAnimationSystem(CCompoundSprite *o)
    : length(20), time(0.00001f), speed(1), lastTime(-1), loopStart(0), loopEnd(20) {
  state = STOPPED;
  owner = o;
}

CAnimationSystem::CAnimationSystem(const CAnimationSystem &other, CCompoundSprite *o) {
  *this = other;
  owner = o;
}

CAnimationSystem::~CAnimationSystem() {}

void CAnimationSystem::Update(const float &dt) {
  float old = time;
  switch (state) {
  case PLAYING:
    time += dt * speed;
    if (time >= length) {
      time = length;
      state = STOPPED;
      owner->OnEnded();
    }
    SetTime(time, false);
    break;
  case LOOPING:
    time += dt * speed;
    SetTime(time, false);
    owner->OnLooped();
    break;
  case STATE_3:
    break;
  case PLAYING_TO:
    time += dt * speed;
    if (time >= target) {
      time = target;
      state = STOPPED;
      owner->OnEnded();
    }
    SetTime(time, false);
    break;
  case PLAYING_BACK_TO:
    time += dt * speed;
    if (time <= target) {
      time = target;
      state = STOPPED;
      speed = 1;
      owner->OnEnded();
    }
    SetTime(time, false);
    break;
  case LOOPING_PART: {
    time += dt * speed;
    float part = loopEnd - loopStart;
    time -= floorf((time - loopStart) / part) * part;
    SetTime(time, false);
    break;
  }
  }
  for (std::map<float, STimedEvent *>::iterator i = events.begin(); i != events.end(); ++i) {
    if (i->first > old && i->first <= time) owner->OnTimedEvent(*i->second);
  }
}

void CAnimationSystem::SetTime(const float &to, bool children) {
  float t = to, n = length;
  if (t != n) n = t - Floor(t / length) * length;
  time = n;
  if (time != lastTime) {
    unsigned n = 0;
    for (std::map<unsigned, tKeyframeVector *>::iterator i = timelines.begin(); i != timelines.end(); ++i) {
      Apply(owner->GetPart(i->first), *i->second, spans[n]);
      n++;
    }
    lastTime = time;
    if (children) {
      CCompoundSprite *o = owner;
      for (unsigned i = 0; i < o->parts.size(); i++) {
        if (o->parts[i]->spriteKind == 2) static_cast<CCompoundSprite *>(o->parts[i])->timeline->SetTime(to, true);
      }
    }
  }
}

void CAnimationSystem::SetSpeed(float s, bool children) {
  speed = s;
  if (children) {
    CCompoundSprite *o = owner;
    for (unsigned i = 0; i < o->parts.size(); i++) {
      if (o->parts[i]->spriteKind == 2) static_cast<CCompoundSprite *>(o->parts[i])->timeline->SetSpeed(speed, true);
    }
  }
}

void CAnimationSystem::Add(unsigned part, tKeyframeVector *keys) {
  std::map<unsigned, tKeyframeVector *>::iterator i = timelines.find(part);
  if (i != timelines.end()) {
    if (reportsTimelines) {
      NKAssertReporter::Instance().Report("Graphics/Objects/AnimationSystem.cpp",
                                          "void CAnimationSystem::Add(uint32, tKeyframeVector *)", 198,
                                          "Timeline with id '%d' already exists.  Sizes: old[%d] / new[%d].", part,
                                          i->second->size(), keys->size());
    }
    if (keys->size() > i->second->size()) timelines.insert(std::make_pair(part, keys));
  } else {
    timelines.insert(std::make_pair(part, keys));
  }
  spans.push_back(SSpan());
}

void CAnimationSystem::AddEvent(const float &at, STimedEvent *event) { events.insert(std::make_pair(at, event)); }

void CAnimationSystem::AddTrack(SAnimationTrack *track) { tracks.push_back(track); }

static inline void Show(CSprite *part, const SKeyframeValues &v, unsigned char flags) {
  part->visible = v.visible;
  if (flags && v.visible) {
    part->MoveTo(v.position);
    part->SetAngle(v.angle);
    part->SetScale(v.scale);
    if (flags & CHANGES_ANCHORS) part->SetAnchors(v.anchorX, v.anchorY);
    if (flags & CHANGES_COLOUR) part->SetColour(v.colour, ALL_CORNERS);
  }
}

void CAnimationSystem::Apply(CSprite *part, const tKeyframeVector &keys, SSpan &span) {
  unsigned n = keys.size();
  if (n == 0) return;
  unsigned char flags = keys[0]->values.flags;
  if (!flags) return;
  unsigned first = -1;
  SKeyframe *from = span.from, *to = span.to;
  if (from) {
    if (to) {
    if (time < from->time) {
      first = 0;
    } else if (time >= to->time) {
      if (to->index == keys.size() - 1) {
        span.from = to;
        span.to = 0;
      } else {
        first = from->index;
      }
    }
    } else {
    if (time < from->time) first = 0;
    }
  } else if (to) {
    if (time > to->time) first = 0;
  } else {
    first = 0;
  }
  if (first != -1) {
    span.from = 0;
    span.to = 0;
    for (unsigned i = first; i < n; i++) {
      SKeyframe *k = keys[i];
      float at = k->time;
      if (at <= time) span.from = k;
      if (at >= time) {
        span.to = k;
        break;
      }
    }
  }
  if (flags == CHANGES_ONLY_VISIBLE && span.from) {
    part->visible = span.from->values.visible;
  } else if (span.to && span.from) {
    if (span.to == span.from) {
    Show(part, span.to->values, span.to->values.flags);
    } else {
    float t = (time - span.from->time) / (span.to->time - span.from->time);
    current.SetBetween(span.from->values, span.to->values, t);
    Show(part, current, span.to->values.flags);
    }
  } else if (span.to) {
    Show(part, span.to->values, span.to->values.flags);
  } else if (span.from) {
    Show(part, span.from->values, span.from->values.flags);
  }
}

void SKeyframeValues::SetBetween(const SKeyframeValues &from, const SKeyframeValues &to, const float &t) {
  visible = from.visible;
  if (!visible) return;
  position = from.position + (to.position - from.position) * t;
  angle = from.angle + (to.angle - from.angle) * t;
  scale = from.scale + (to.scale - from.scale) * t;
  if (from.colour.colour.value == to.colour.colour.value) {
    colour = from.colour;
  } else {
    colour.colour.r = (int)(from.colour.colour.r + (to.colour.colour.r - from.colour.colour.r) * t);
    colour.colour.g = (int)(from.colour.colour.g + (to.colour.colour.g - from.colour.colour.g) * t);
    colour.colour.b = (int)(from.colour.colour.b + (to.colour.colour.b - from.colour.colour.b) * t);
    colour.colour.a = (int)(from.colour.colour.a + (to.colour.colour.a - from.colour.colour.a) * t);
  }
  anchorX = from.anchorX;
  anchorY = from.anchorY;
}

void CAnimationSystem::Play(bool once) {
  if (once) {
    target = length - FLT_EPSILON;
    time = FLT_EPSILON;
    speed = 1;
    state = PLAYING_TO;
  } else {
    state = PLAYING;
  }
}

void CAnimationSystem::GoTo(float t) {
  target = t;
  speed = 1;
  state = PLAYING_TO;
}

void CAnimationSystem::PlayToEnd(bool children) {
  target = length - FLT_EPSILON;
  speed = 1;
  state = PLAYING_TO;
  if (children) {
    CCompoundSprite *o = owner;
    for (unsigned i = 0; i < o->parts.size(); i++) {
      if (o->parts[i]->spriteKind == 2) static_cast<CCompoundSprite *>(o->parts[i])->timeline->PlayToEnd(true);
    }
  }
}

void CAnimationSystem::LoopChildren(bool withTheirs) {
  CCompoundSprite *o = owner;
  for (unsigned i = 0; i < o->parts.size(); i++) {
    if (o->parts[i]->spriteKind == 2) static_cast<CCompoundSprite *>(o->parts[i])->timeline->Loop(withTheirs);
  }
}

void CAnimationSystem::Loop(bool children) {
  state = LOOPING;
  if (children) {
    CCompoundSprite *o = owner;
    for (unsigned i = 0; i < o->parts.size(); i++) {
      if (o->parts[i]->spriteKind == 2) static_cast<CCompoundSprite *>(o->parts[i])->timeline->Loop(true);
    }
  }
}

void CAnimationSystem::StopAll() {
  state = STOPPED;
  CCompoundSprite *o = owner;
  for (unsigned i = 0; i < o->parts.size(); i++) {
    if (o->parts[i]->spriteKind == 2) static_cast<CCompoundSprite *>(o->parts[i])->timeline->StopAll();
  }
}

void CAnimationSystem::PlayToStart(float s, bool children) {
  speed = s;
  state = PLAYING_BACK_TO;
  SetTime(time - 0.005f, false);
  target = 0.005f;
  if (children) {
    CCompoundSprite *o = owner;
    for (unsigned i = 0; i < o->parts.size(); i++) {
      if (o->parts[i]->spriteKind == 2) static_cast<CCompoundSprite *>(o->parts[i])->timeline->PlayToStart(s, true);
    }
  }
}

SAnimationTrack *CAnimationSystem::Find(const std::string &name) {
  for (unsigned i = 0, n = tracks.size(); i < n; ++i) {
    SAnimationTrack *t = tracks[i];
    if (t->name == name) return t;
  }
  return 0;
}

const SKeyframe *CAnimationSystem::GetFirstFrame() const {
  const SKeyframe *first = 0;
  float best = 1e37f;
  for (std::map<unsigned, tKeyframeVector *>::const_iterator i = timelines.begin(); i != timelines.end(); ++i) {
    for (tKeyframeVector::const_iterator e = i->second->end(), k = i->second->begin(); k != e; ++k) {
      if ((*k)->time >= 0.001f) {
        if ((*k)->time < best) {
          best = (*k)->time;
          first = *k;
        }
        break;
      }
    }
  }
  return first;
}

unsigned CAnimationSystem::GetTimelineChangeFlags(unsigned part) const {
  for (std::map<unsigned, tKeyframeVector *>::const_iterator i = timelines.begin(); i != timelines.end(); ++i) {
    if (i->first == part) return i->second->size() ? (*i->second)[0]->values.flags : 0;
  }
  if (reportsTimelines) {
    NKAssertReporter::Instance().Report(
        "Graphics/Objects/AnimationSystem.cpp", "uint32 CAnimationSystem::GetTimelineChangeFlags(uint32)", 690,
        "No timeline found for id '%d', may indicate that json is mangled (duplicate timeline ids).", part);
  }
  return -1;
}
