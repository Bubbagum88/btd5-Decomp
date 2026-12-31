// BTD5
// MATCH 0x37f970 _ZN12StringHelper6FormatIiEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x83d7e8 _ZN4utf84nextINSt6__ndk111__wrap_iterIPcEEEEjRT_S5_
// MATCH 0x83d8b8 _ZN4utf88internal13validate_nextINSt6__ndk111__wrap_iterIPcEEEENS0_9utf_errorERT_S7_Rj
// MATCH 0x85db38 __cxx_global_array_dtor
// MATCH 0x85dc5c __cxx_global_array_dtor.33
// MATCH 0x85dee8 _GLOBAL__sub_I_TransitionHelper.cpp
// MATCH 0x85e308 _ZN17CTransitionHelperC2EP12CTransitionsRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEP13CEventManager
// MATCH 0x85e3a0 _ZNSt6__ndk16vectorI18eTransitionContentNS_9allocatorIS1_EEED2Ev
// MATCH 0x85e3b8 _ZNSt6__ndk16vectorIP16STransitionGroupNS_9allocatorIS2_EEED2Ev
// MATCH 0x85e3d0 _ZN17CTransitionHelperD2Ev
// MATCH 0x85e564 _ZN17CTransitionHelper3AddEi18eTransitionContentPvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEffffRK16STransitionRangeSD_bb15TRANSITION_TYPEb
// MATCH 0x85e858 _ZN17CTransitionHelper9FindGroupEib
// MATCH 0x85ea14 _ZN17CTransitionHelper6RemoveEi
// MATCH 0x85eb88 _ZN17CTransitionHelper14AddSpriteAlphaEiP7CSpriteffb15TRANSITION_TYPEb
// MATCH 0x85ec1c _ZN17CTransitionHelper8AddScaleEiP23CBasePositionableObjectff4Vec2S2_15TRANSITION_TYPEb
// MATCH 0x85ecbc _ZN17CTransitionHelper7AddShowEiP23CBasePositionableObjectf
// MATCH 0x85ed44 _ZN17CTransitionHelper5StartEifb
// MATCH 0x85f128 _ZN17CTransitionHelper7ProcessERK8GameTime
// MATCH 0x860038 _Z13SetAlphaOfAllP23CBasePositionableObjectRKf
// MATCH 0x8600e0 _ZN38CTransitionHelperEvent_TransitionEndedD0Ev

#include <string.h>
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/easing_names.h"
#include "../constants/empty_string.h"
#include "transition_helper.h"
#include <utf8.h>
#include "assert_reporter.h"
#include "coloured_object.h"
#include "sprite.h"
#include "string_helper.h"
#include "text_object.h"

// The HUD's class, as far as it is needed here.
class CBaseButton {
public:
#define SLOT(n) virtual void Unknown##n();
  SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15)
#undef SLOT
  virtual void SetDisabled(bool on);               // 0x757e80
};

// Counts twice: the value is an expression.
#define AtLeast0(v) ((v) >= 0 ? (v) : 0)

static inline Vec2 operator/(const Vec2 &a, const Vec2 &b) { return Vec2(a.x / b.x, a.y / b.y); }
static inline Vec2 Mix(const Vec2 &a, const Vec2 &b, float t) { return a * (1 - t) + b * t; }
static inline SFloatColour operator*(const SFloatColour &c, float k) {
  SFloatColour r;
  r.r = c.r * k;
  r.g = c.g * k;
  r.b = c.b * k;
  r.a = c.a * k;
  return r;
}
static inline SFloatColour operator+(const SFloatColour &a, const SFloatColour &b) {
  SFloatColour r;
  r.r = a.r + b.r;
  r.g = a.g + b.g;
  r.b = a.b + b.b;
  r.a = a.a + b.a;
  return r;
}
static inline SFloatColour Mix(const SFloatColour &a, const SFloatColour &b, float t) { return a * (1 - t) + b * t; }

CTransitionHelper::CTransitionHelper(CTransitions *t, const std::string &n, CEventManager *e) : transitions(t), events(e), unknown28(0) {
  name = n;
}

CTransitionHelper::~CTransitionHelper() {
  for (std::vector<STransitionGroup *>::iterator i = groups.begin(); i != groups.end();) {
    for (std::vector<STransitionCell *>::iterator j = (*i)->cells.begin(); j != (*i)->cells.end();) {
      if ((*j)->running) transitions->DeleteTransition((*j)->id);
      delete *j;
      j = (*i)->cells.erase(j);
    }
    delete *i;
    i = groups.erase(i);
  }
}

int CTransitionHelper::Add(int group, eTransitionContent content, void *target, const std::string &format, float from, float to, float seconds,
          float delay, const STransitionRange &first, const STransitionRange &last, bool withChildren,
                           bool loop, TRANSITION_TYPE curve, bool setAtStart) {
  int index = FindGroup(group, true);
  if (index == -1) return 0;
  STransitionCell *cell = new STransitionCell();
  cell->content = content;
  cell->curve = curve;
  cell->seconds = seconds;
  cell->delay = delay;
  cell->group = group;
  cell->from = from;
  cell->to = to;
  cell->first = first;
  cell->last = last;
  cell->setAtStart = setAtStart;
  cell->withChildren = withChildren;
  switch (content) {
    case CONTENT_SPRITE_ALPHA:
    case CONTENT_SPRITE_SCALE:
    case CONTENT_SPRITE_SIZE:
    case CONTENT_ANIMATION:
      cell->sprite = (CSprite *)target;
      cell->loop = loop;
      break;
    case CONTENT_QUAD_ALPHA:
    case CONTENT_QUAD_COLOUR:
      cell->quad = (CColouredQuad *)target;
      break;
    case CONTENT_TEXT_TYPED:
    case CONTENT_TEXT_ALPHA:
    case CONTENT_TEXT_TINT:
    case CONTENT_TEXT_TYPED_AFTER:
    case CONTENT_TEXT_NUMBER:
      cell->text = (CTextObject *)target;
      cell->format = format;
      break;
    case CONTENT_QUAD_SIZE:
    case CONTENT_POSITION:
    case CONTENT_SCALE:
    case CONTENT_ANGLE:
    case CONTENT_SHOW:
    case CONTENT_HIDE:
      cell->object = (CBasePositionableObject *)target;
      break;
    case CONTENT_FLOAT:
      cell->value = (float *)target;
      break;
    case CONTENT_BUTTON_ON:
    case CONTENT_BUTTON_OFF:
      cell->button = (CBaseButton *)target;
      break;
    default:
      break;
  }
  groups.at(index)->cells.push_back(cell);
  return groups.at(index)->cells.size() - 1;
}

int CTransitionHelper::FindGroup(int id, bool create) {
  if (id == -1) return -1;
  int found = -1;
  for (size_t i = 0; i < groups.size(); ++i)
    if (groups[i]->id == id) found = i;
  if (found == -1 && create) {
    STransitionGroup *group = new STransitionGroup(id);
    groups.push_back(group);
    found = groups.size() - 1;
  }
  return found;
}

void CTransitionHelper::Remove(int group) {
  int index = FindGroup(group, false);
  if (index == -1) return;
  std::vector<STransitionCell *> &cells = groups.at(index)->cells;
  for (std::vector<STransitionCell *>::iterator i = cells.begin(), end = cells.end(); i != end; ++i) {
    if ((*i)->running) transitions->DeleteTransition((*i)->id);
    if (*i) {
      delete *i;
      *i = 0;
    }
  }
  groups.at(index)->cells.clear();
  delete groups.at(index);
  groups.erase(groups.begin() + index);
}

int CTransitionHelper::AddSpriteAlpha(int group, CSprite *sprite, float seconds, float delay, bool withChildren, TRANSITION_TYPE curve,
                                      bool setAtStart) {
  return Add(group, CONTENT_SPRITE_ALPHA, sprite, "", 0, 1, seconds, delay, STransitionRange(), STransitionRange(), withChildren, false,
             curve, setAtStart);
}

void CTransitionHelper::AddScale(int group, CBasePositionableObject *object, float seconds, float delay, Vec2 first, Vec2 last,
                                 TRANSITION_TYPE curve, bool setAtStart) {
  Add(group, CONTENT_SCALE, object, "", 0, 1, seconds, delay, first, last, false, false, curve, setAtStart);
}

void CTransitionHelper::AddShow(int group, CBasePositionableObject *object, float delay) {
  Add(group, CONTENT_SHOW, object, "", 0, 0, 0, delay, STransitionRange(), STransitionRange(), false, false, TRANSITION_LINEAR, true);
}

void CTransitionHelper::Start(int group, float speed, bool) {
  for (size_t i = 0; i < groups.size(); ++i) {
    if (groups[i]->id != group) continue;
    groups[i]->left = 0;
    groups.at(i)->active = true;
    for (size_t j = 0; j < groups.at(i)->cells.size(); ++j) {
      STransitionCell *cell = groups[i]->cells[j];
      if (cell->running) {
        ++groups[i]->left;
        continue;
      }
      cell->id = transitions->Create(cell->from, cell->to, cell->seconds * speed, cell->curve, 0, true);
      cell->running = true;
      transitions->SetDelay(cell->id, cell->delay * speed, 1);
      ++groups.at(i)->left;
      if (!cell->setAtStart) continue;
      switch (cell->content) {
        case CONTENT_NONE:
        case CONTENT_ANIMATION:
        case CONTENT_SHOW:
        case CONTENT_HIDE:
          break;
        case CONTENT_SPRITE_ALPHA:
          if (cell->withChildren)
            cell->sprite->SetAllAlphas(cell->from, 4);
          else
            cell->sprite->SetAlpha(cell->from, 4);
          break;
        case CONTENT_SPRITE_SCALE:
          cell->sprite->SetScale(cell->first.AsVec2());
          cell->sprite->visible = true;
          break;
        case CONTENT_SPRITE_SIZE:
          cell->sprite->SetScale(cell->first.AsVec2() / cell->sprite->size);
          cell->sprite->visible = true;
          break;
        case CONTENT_QUAD_SIZE:
          dynamic_cast<CColouredQuad *>(cell->object)->SetSize(cell->first.AsVec2());
          break;
        case CONTENT_QUAD_ALPHA:
          cell->quad->SetAlpha(cell->from, 4);
          break;
        case CONTENT_QUAD_COLOUR:
          cell->quad->SetColour(cell->first.AsColour(), 4);
          break;
        case CONTENT_POSITION:
          cell->object->MoveTo(cell->first.AsVec2());
          break;
        case CONTENT_TEXT_TYPED:
          cell->text->SetText("");
          break;
        case CONTENT_TEXT_ALPHA:
          cell->text->SetAlpha(cell->from);
          break;
        case CONTENT_TEXT_TINT:
          cell->text->SetTint(cell->first.AsColour());
          break;
        case CONTENT_TEXT_TYPED_AFTER:
          cell->text->SetText(cell->format);
          break;
        case CONTENT_FLOAT:
          *cell->value = cell->from;
          break;
        case CONTENT_BUTTON_ON:
          cell->button->SetDisabled(false);
          break;
        case CONTENT_BUTTON_OFF:
          cell->button->SetDisabled(true);
          break;
        case CONTENT_SCALE:
          cell->object->SetScale(cell->first.AsVec2());
          break;
        case CONTENT_ANGLE:
          cell->object->SetAngle(cell->from);
          break;
        default:
          NKAssertReporter::Instance().Report("Utilities/TransitionHelper.cpp", __PRETTY_FUNCTION__, 649,
                                               "Unhandled transition cell content type: %d.", cell->content);
      }
    }
  }
}

void CTransitionHelper::Process(const GameTime &) {
  for (size_t i = 0; i < groups.size(); ++i) {
    STransitionGroup *group = groups[i];
    if (group->over) {
      if (group->remove) {
        Remove(group->id);
        continue;
      }
      if (group->loops == -1 || group->loops > ++group->plays) Start(group->id, 1, false);
    }
    group->over = false;
    if (!group->active) continue;
    for (size_t j = 0; j < group->cells.size(); ++j) {
      STransitionCell *cell = group->cells[j];
      if (!cell->running || transitions->IsDelayed(cell->id)) continue;
      TRANS_ID id = cell->id;
      float t = transitions->GetValue(id);
      bool over = transitions->IsDone(id) || transitions->IsOver(id);
      bool running = transitions->IsRunning(id);
      eTransitionContent content = cell->content;
      if (over && --group->left <= 0) group->over = true;
      if (!over && !running) continue;
      switch (content) {
        case CONTENT_NONE:
          break;
        case CONTENT_SPRITE_ALPHA:
          if (cell->withChildren)
            cell->sprite->SetAllAlphas(t, 4);
          else
            cell->sprite->SetAlpha(t, 4);
          break;
        case CONTENT_SPRITE_SCALE:
          cell->sprite->SetScale(Mix(cell->first.AsVec2(), cell->last.AsVec2(), t));
          break;
        case CONTENT_SPRITE_SIZE:
          cell->sprite->SetScale(Mix(cell->first.AsVec2(), cell->last.AsVec2(), t) / cell->sprite->size);
          break;
        case CONTENT_QUAD_SIZE:
          cell->object->SetSize(Mix(cell->first.AsVec2(), cell->last.AsVec2(), t));
          break;
        case CONTENT_QUAD_ALPHA:
          cell->quad->SetAlpha(t, 4);
          break;
        case CONTENT_QUAD_COLOUR:
          cell->quad->SetColour(Mix(cell->first.AsColour(), cell->last.AsColour(), t), 4);
          break;
        case CONTENT_POSITION:
          cell->object->MoveTo(Mix(cell->first.AsVec2(), cell->last.AsVec2(), t));
          break;
        case CONTENT_TEXT_ALPHA:
          cell->text->SetAlpha(t);
          break;
        case CONTENT_TEXT_TINT:
          cell->text->SetTint(Mix(cell->first.AsColour(), cell->last.AsColour(), t));
          break;
        case CONTENT_TEXT_TYPED_AFTER:
          if (over) cell->text->SetText(cell->format);
        case CONTENT_TEXT_TYPED: {
          unsigned length = AtLeast0(utf8::distance(cell->format.begin(), cell->format.end()));
          std::string::iterator end = cell->format.begin();
          unsigned n = t * length;
          while (end != cell->format.end() && n > 0) { --n; utf8::advance(end, 1, cell->format.end()); }
          std::string shown(cell->format.begin(), end);
          cell->text->SetText(shown);
          break;
        }
        case CONTENT_ANIMATION:
          if (over) {
            CCompoundSprite *sprite = (CCompoundSprite *)cell->sprite;
            sprite->visible = true;
            if (cell->loop) {
              sprite->timeline->Loop(true);
            } else {
              sprite->timeline->SetTime(0, false);
              sprite->timeline->PlayToEnd(true);
            }
          }
          break;
        case CONTENT_TEXT_NUMBER:
          cell->text->SetText(StringHelper::Format(cell->format, (int)t));
          break;
        case CONTENT_TEXT_TIME:
          cell->text->SetText(StringHelper::Format(cell->format, StringHelper::Format("%02d", (int)t / 60).c_str(),
                                                   StringHelper::Format("%02d", (int)t % 60).c_str()));
          break;
        case CONTENT_FLOAT:
          *cell->value = t;
          break;
        case CONTENT_BUTTON_ON:
          cell->button->SetDisabled(false);
          break;
        case CONTENT_BUTTON_OFF:
          cell->button->SetDisabled(true);
          break;
        case CONTENT_SCALE:
          cell->object->SetScale(Mix(cell->first.AsVec2(), cell->last.AsVec2(), t));
          break;
        case CONTENT_ANGLE:
          cell->object->SetAngle(t);
          break;
        case CONTENT_SHOW:
          if (over) cell->object->visible = true;
          break;
        case CONTENT_HIDE:
          if (over) cell->object->visible = false;
          break;
        default:
          NKAssertReporter::Instance().Report("Utilities/TransitionHelper.cpp", __PRETTY_FUNCTION__, 906, "Unhandled content type: %d.",
                                               content);
      }
      if (over) {
        transitions->DeleteTransition(id);
        cell->running = false;
      }
    }
    if (group->over) {
      group->active = false;
      if (events) events->Send(new CTransitionHelperEvent_TransitionEnded(this, group->id));
    }
  }
}

void SetAlphaOfAll(CBasePositionableObject *object, const float &alpha) {
  if (!object) return;
  if (CSprite *sprite = dynamic_cast<CSprite *>(object))
    sprite->SetAlpha(alpha, 4);
  else if (CTextObject *text = dynamic_cast<CTextObject *>(object))
    text->SetAlpha(alpha);
  for (auto i = object->GetChildren().begin(); i != object->GetChildren().end(); ++i) SetAlphaOfAll(&*i, alpha);
}
