// The moving pictures of a map: by layer, with an animation for each round.
// MATCH 0x55d564 _GLOBAL__sub_I_PropManager.cpp
// MATCH 0x55db44 _ZN12CPropManagerC2Ev
// MATCH 0x55db98 _ZN12CPropManagerD2Ev
// MATCH 0x55dcec _ZThn16_N12CPropManagerD1Ev
// MATCH 0x55dcf4 _ZThn32_N12CPropManagerD1Ev
// MATCH 0x55dcfc _ZThn48_N12CPropManagerD1Ev
// MATCH 0x55dd04 _ZN12CPropManagerD0Ev
// MATCH 0x55dd1c _ZThn16_N12CPropManagerD0Ev
// MATCH 0x55dd38 _ZThn32_N12CPropManagerD0Ev
// MATCH 0x55dd54 _ZThn48_N12CPropManagerD0Ev
// MATCH 0x55dd70 _ZN12CPropManager4DrawEj
// MATCH 0x55dfdc _ZN12CPropManager10SetScissorEv
// MATCH 0x55e230 _ZN12CPropManager2OnEP16CRoundEndedEventPb
// MATCH 0x55e2ac _ZN12CPropManager2OnEP14CRoundSetEventPb
// MATCH 0x55e2ec _ZThn16_N12CPropManager2OnEP14CRoundSetEventPb
// MATCH 0x55e32c _ZN12CPropManager2OnEP18CRoundStartedEventPb
// MATCH 0x55e3a4 _ZThn32_N12CPropManager2OnEP18CRoundStartedEventPb
// MATCH 0x55e41c _ZN12CPropManager4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK4Vec2
// MATCH 0x55e62c _ZN12CPropManager7LoadMapERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK4Vec2
// MATCH 0x55ea30 _ZN12CPropManager15ExtractPropInfoEv
// MATCH 0x55ec14 _ZN12CPropManager21ExtractAnimationStepsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERNS0_6vectorINS_19SRoundAnimationTimeENS4_ISA_EEEE
// MATCH 0x55edb0 _ZN12CPropManager23ExtractScissorAnimationEv
// MATCH 0x55efe4 _ZN12CPropManager6UpdateERKf
// MATCH 0x55f014 _ZN12CPropManager4FindENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x55f17c _ZN12CPropManager7SetIconENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// MATCH 0x55f378 _ZN12CPropManager5StartENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x55f3f4 _ZN12CPropManager7RestartEP15CCompoundSprite
// MATCH 0x55f484 _ZN12CPropManager4HideENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x55f4e8 _ZN12CPropManager6StopAtEf
// MATCH 0x55f56c _ZN12CPropManager2OnEP18CTowerRemovedEventPb
// MATCH 0x55fa2c _ZThn48_N12CPropManager2OnEP18CTowerRemovedEventPb
// MATCH 0x55fa34 _ZNSt6__ndk16__treeINS_12__value_typeIP7CSpritejEENS_19__map_value_compareIS3_S4_NS_4lessIS3_EELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "assert_reporter.h"
#include "file_io.h"
#include "prop_manager.h"
#include "screen.h"
#include "tower.h"

static const Vec2 kGameSize(480, 320);

void SetScissor(float x, float y, float width, float height);  // 0x8299ac
void ClearScissor();                                           // 0x829a50

CPropManager::CPropManager() : systems(0), sprite(0), betweenRounds(false) {}

CPropManager::~CPropManager() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

void CPropManager::Draw(unsigned mask) {
  if (!sprite || (mask & 16 && scissor.empty())) return;
  sprite->HasSprite();
  sprite->UpdateMatrix(false);
  CCompoundSprite *s = sprite;
  if (mask & 16) {
    SetScissor();
  } else {
    float x = sprite->GetX() - (kGameSize * 0.5f).x < 0 ? 0 : sprite->GetX() - (kGameSize * 0.5f).x;
    ::SetScissor(x, 0, kGameSize.x, CScreen::Instance()->height);
  }
  for (unsigned i = 0; i < s->parts.size(); ++i) {
    if (layers[s->parts[i]] & mask) {
      s->parts[i]->GetParent()->UpdateMatrix(false);
      s->parts[i]->Draw(true);
    }
  }
  ClearScissor();
}

void CPropManager::SetScissor() {
  if (scissor.empty()) return;
  float time = sprite->timeline->time;
  float middle = sprite->GetX() - CScreen::Instance()->width / 2;
  for (unsigned i = 0; i < scissor.size(); ++i) {
    if (time > scissor[i].time) continue;
    float left = middle + scissor[i].range.x, right = middle + scissor[i].range.y;
    float fromLeft = i > 0 ? scissor[i - 1].range.x : left;
    float fromRight = i > 0 ? scissor[i - 1].range.y : right;
    float part = i > 0 ? (time - scissor[i - 1].time) / (scissor[i].time - scissor[i - 1].time) : 1;
    float x = Clamp((double)(sprite->GetX() + Lerp(fromLeft, left, part)), 0.0, (double)CScreen::Instance()->width);
    float to = Clamp((double)(sprite->GetX() + Lerp(fromRight, right, part)), 0.0, (double)CScreen::Instance()->width);
    ::SetScissor(x, 0, to, CScreen::Instance()->height);
    return;
  }
  float x = Clamp((double)(sprite->GetX() + scissor.back().range.x), 0.0, (double)CScreen::Instance()->width);
  float to = Clamp((double)(sprite->GetX() + scissor.back().range.y), 0.0, (double)CScreen::Instance()->width);
  ::SetScissor(x, 0, to, CScreen::Instance()->height);
}

void CPropManager::On(CRoundEndedEvent *event, bool *stop) {
  betweenRounds = true;
  if (ends.empty() || !sprite) return;
  unsigned i = event->round % ends.size();
  CAnimationSystem *t = sprite->timeline;
  t->SetTime(ends[i].from, false);
  t->GoTo(ends[i].to);
}
void CPropManager::On(CRoundSetEvent *event, bool *stop) {
  if (ends.empty() || !sprite) return;
  unsigned i = event->round % ends.size();
  sprite->timeline->SetTime(ends[i].to, false);
}
void CPropManager::On(CRoundStartedEvent *event, bool *stop) {
  betweenRounds = false;
  if (starts.empty() || !sprite) return;
  unsigned i = event->round % starts.size();
  CAnimationSystem *t = sprite->timeline;
  t->SetTime(starts[i].from, false);
  t->GoTo(starts[i].to);
}

bool CPropManager::Load(const std::string &map, const Vec2 &offset) {
  bool ok = LoadMap(map, offset);
  if (ok) {
    ExtractPropInfo();
    ExtractAnimationSteps("AnimationRoundSteps", ends);
    ExtractAnimationSteps("AnimationStartRoundSteps", starts);
    ExtractScissorAnimation();
    if (systems && systems->events) {
      CObserver<CRoundEndedEvent>::Observe(systems->events);
      CObserver<CRoundStartedEvent>::Observe(systems->events);
      CObserver<CRoundSetEvent>::Observe(systems->events);
      CObserver<CTowerRemovedEvent>::Observe(systems->events);
    }
  }
  return ok;
}

const bool CPropManager::LoadMap(const std::string &map, const Vec2 &offset) {
  if (!systems) {
    NKAssertReporter::Instance().Report("Game/Objects/Maps/Props/PropManager.cpp",
                                        "const bool CPropManager::LoadMap(const std::string &, const CVec2 &)", 433,
                                        "No game system pointers");
    return false;
  }
  std::string folder = "Assets/JSON/LevelDefinitions/" + map + "/";
  if (!CArchives::Get().Find(folder)) {
    NKAssertReporter::Instance().Report("Game/Objects/Maps/Props/PropManager.cpp",
                                        "const bool CPropManager::LoadMap(const std::string &, const CVec2 &)", 442,
                                        "Prop file doesn't exist");
    return false;
  }
  SCompoundSpriteDef *def = systems->textures->GetCompoundSprite(folder, map + ".props", true);
  if (def) {
    sprite = new CCompoundSprite(Vec2(offset.x + 240, offset.y + 160), def, 0);
    for (unsigned i = 0; i < sprite->parts.size(); ++i) layers[sprite->parts[i]] = 1;
    for (unsigned i = 0; i < sprite->parts.size(); ++i)
      if (sprite->parts[i]->spriteKind == 2) Restart(static_cast<CCompoundSprite *>(sprite->parts[i]));
    return true;
  }
  return false;
}

void CPropManager::ExtractPropInfo() {
  if (!sprite) return;
  SAnimationVariable *v = sprite->timeline->Find("Layers");
  if (!v) return;
  if (v->type != SAnimationVariable::UINT_ARRAY) {
    NKAssertReporter::Instance().Report("Game/Objects/Maps/Props/PropManager.cpp", "void CPropManager::ExtractPropInfo()", 406,
                                        "Prop's layer variable is not uint array");
    return;
  }
  const SAnimationArray<unsigned> *a = static_cast<const SAnimationArray<unsigned> *>(v->value);
  for (unsigned i = 0; i < a->count - 1u; i += 2) {
    int id = a->items[i];
    unsigned layer = a->items[i + 1];
    CSprite *part = sprite->Find(id);
    if (part) layers[part] = layer;
  }
}

void CPropManager::ExtractAnimationSteps(const std::string &name, tRoundAnimationTimeVec &steps) {
  if (!sprite) return;
  SAnimationVariable *v = sprite->timeline->Find(name);
  if (!v) return;
  if (v->type != SAnimationVariable::FLOAT_ARRAY) {
    NKAssertReporter::Instance().Report(
        "Game/Objects/Maps/Props/PropManager.cpp",
        "void CPropManager::ExtractAnimationSteps(const std::string &, CPropManager::tRoundAnimationTimeVec &)", 193,
        "Prop's animation round time steps variable is not f32 array");
    return;
  }
  const SAnimationArray<float> *a = static_cast<const SAnimationArray<float> *>(v->value);
  for (unsigned i = 0; i < a->count - 1u; i += 2) {
    float from = a->items[i];
    float to = a->items[i + 1];
    steps.push_back(SRoundAnimationTime(from, to));
  }
}

void CPropManager::ExtractScissorAnimation() {
  if (!sprite) return;
  SAnimationVariable *v = sprite->timeline->Find("ScissorArea");
  if (!v) return;
  if (v->type != SAnimationVariable::FLOAT_ARRAY) {
    NKAssertReporter::Instance().Report("Game/Objects/Maps/Props/PropManager.cpp",
                                        "void CPropManager::ExtractScissorAnimation()", 221,
                                        "Prop's scissor animation variable is not f32 array");
    return;
  }
  const SAnimationArray<float> *a = static_cast<const SAnimationArray<float> *>(v->value);
  for (unsigned i = 0; i < a->count - 2u; i += 3) {
    float time = a->items[i];
    Vec2 range(a->items[i + 1], a->items[i + 2]);
    scissor.push_back(SScissorStep(time, range));
  }
}

void CPropManager::Update(const float &dt) {
  if (betweenRounds || !(systems->map->effects & 4))
    if (sprite) sprite->Update(dt);
}

CCompoundSprite *CPropManager::Find(std::string file) {
  if (sprite)
    for (size_t i = 0; i < sprite->parts.size(); ++i) {
      CSprite *part = sprite->parts[i];
      if (part && part->spriteKind == 2) {
        CCompoundSprite *s = static_cast<CCompoundSprite *>(part);
        if (s->def->path == file + s->def->folder) return s;
      }
    }
  return 0;
}

// The time of each tower in the animation of the Crucible's icons.
static inline float GetIconTime(unsigned long tower) {
  float time = 17;
  switch (tower) {
  case 1ul << 1: time = 5; break;
  case 1ul << 2: time = 16; break;
  case 1ul << 3: time = 13; break;
  case 1ul << 4: time = 4; break;
  case 1ul << 5: time = 12; break;
  case 1ul << 6: time = 3; break;
  case 1ul << 7: time = 10; break;
  case 1ul << 8: time = 8; break;
  case 1ul << 10: time = 0; break;
  case 1ul << 11: time = 15; break;
  case 1ul << 12: time = 1; break;
  case 1ul << 15: time = 11; break;
  case 1ul << 16: time = 6; break;
  case 1ul << 17: time = 14; break;
  case 1ul << 18: time = 9; break;
  case 1ul << 21: time = 7; break;
  case 1ul << 22: time = 2; break;
  }
  return time;
}

void CPropManager::SetIcon(std::string file, unsigned long tower) { SetTime(file, GetIconTime(tower)); }

void CPropManager::Start(std::string file) {
  CCompoundSprite *part = Find(file);
  if (part) {
    part->visible = true;
    Restart(part);
  }
}

void CPropManager::Restart(CCompoundSprite *part) {
  if (!part) return;
  if (part->timeline) {
    part->timeline->SetTime(0, false);
    part->timeline->Loop(false);
  }
  for (unsigned i = 0; i < part->parts.size(); ++i)
    if (part->parts[i]->spriteKind == 2) Restart(static_cast<CCompoundSprite *>(part->parts[i]));
}

void CPropManager::Hide(std::string file) {
  CCompoundSprite *part = Find(file);
  if (part) part->visible = false;
}

void CPropManager::StopAt(float time) {
  for (unsigned i = 0; i < sprite->parts.size(); ++i)
    if (sprite->parts[i]->spriteKind == 2) {
      static_cast<CCompoundSprite *>(sprite->parts[i])->timeline->state = CAnimationSystem::STOPPED;
      static_cast<CCompoundSprite *>(sprite->parts[i])->timeline->SetTime(time, false);
    }
}

// The Crucible shows on its plinths which towers were put there.
void CPropManager::On(CTowerRemovedEvent *event, bool *stop) {
  if (!event || systems->mode->map != 7 || !event->tower->onPlinth) return;
  if (event->tower->GetX() <= CScreen::Instance()->width / 2) {
    SetTime("the_crucible_plinth_icons_left.json", 17);
    SetTime("the_crucible_icons_glow_left.json", 17);
    Hide("the_crucible_left_plinth_glow.json");
  } else {
    SetTime("the_crucible_right_plinth_icons.json", 17);
    SetTime("the_crucible_icons_glow_right.json", 17);
    Hide("the_crucible_plinth_glow_right.json");
  }
}
