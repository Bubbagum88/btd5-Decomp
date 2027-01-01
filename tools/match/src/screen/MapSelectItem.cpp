// BTD5
// NEAR 0x4edd54 _ZN14CMapSelectItem17CreateCollectibleEv
// NEAR 0x4ef920 _ZN14CMapSelectItem6UpdateERKf
// NEAR 0x4f06c8 _ZN14CMapSelectItem18SetPreferredMonkeyEPK20SPreferredMonkeyInfo
// NEAR 0x4f22f4 _ZN14CMapSelectItem13SetMonkeyTeamEPK15SMonkeyTeamInfo
// MATCH 0x4ee7ec _ZN14CMapSelectItemD2Ev
// NEAR 0x4edbc8 _ZN14CMapSelectItem10SetMasteryEi
// MATCH 0x4f03e0 _ZN14CMapSelectItem9ShakeLockERKf
// MATCH 0x4ee6dc _ZN10STrackInfoD2Ev
// MATCH 0x4ed994 _ZN10STrackInfoC2ERKS_
// MATCH 0x4ee9f8 _ZN14CMapSelectItem21UpdateCollectibleTimeEv
// MATCH 0x4eedbc _ZN14CMapSelectItem9SetLockedEP19CGameSystemPointersbb
// MATCH 0x4ef16c _ZN14CMapSelectItem8ShowFadeEv
// MATCH 0x4ef180 _ZN14CMapSelectItem13SetUnlockTextENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4ef190 _ZN14CMapSelectItem8SetTitleEP7CSprite
// MATCH 0x4ef1a4 _ZN14CMapSelectItem8SetMedalEi
// MATCH 0x4ef39c _ZN14CMapSelectItem11StartUnlockEv
// NEAR 0x4ef3f0 _ZN14CMapSelectItem4RockEf
// MATCH 0x4ef624 _ZN14CMapSelectItem10HideMedalsEv
// MATCH 0x4ef688 _ZN14CMapSelectItem8AddMedalEi
// MATCH 0x4ef764 _ZN13SMapItemParts4DrawEb
// MATCH 0x4ef85c _ZN14CMapSelectItem11UpdateMarksEv
// MATCH 0x4ef878 _ZN14CMapSelectItem11IsUnlockingEv
// MATCH 0x4ef918 _ZN14CMapSelectItem7SetGlowEP15CCompoundSprite
// MATCH 0x4f0504 _ZN14CMapSelectItem11OnLockedTapEv
// MATCH 0x4f050c _ZN14CMapSelectItem5IsNewEv
// MATCH 0x4f052c _ZN14CMapSelectItem10PlayUnlockEv
// MATCH 0x4f05b8 _ZN14CMapSelectItem14SetCollectibleEb
// MATCH 0x4f0660 _ZN14CMapSelectItem7SetHuntEb
// MATCH 0x4f1644 _ZN14CMapSelectItem11SetCrucibleEPK13SCrucibleInfob
// MATCH 0x4f1c9c _ZN14CMapSelectItem12SetMixNMatchEPK14SMixNMatchInfob
// MATCH 0x4f2f00 __cxx_global_array_dtor
// MATCH 0x4f3024 __cxx_global_array_dtor.23
// MATCH 0x4f3148 __cxx_global_array_dtor.45
// The smaller functions of a map on the track selection screen. Names are ours except the class's.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"
#include "particles.h"
#include "flag_string_convertor.h"

// A thing that can be started and stopped. The class isn't traced.
class CMarkEffect {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
  V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31)
  V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
  virtual void Start();
  V(49)
  virtual void Stop();
#undef V
};

class CMarkParticles {
public:
  bool IsFinished();  // 0x8206cc
  void Draw();        // 0x82074c
};

struct SMapTransitions {
  void SetStep(int id, float from, float to, float seconds, int curve, int unknown, bool replaces);  // 0x8628f0
};

struct SHuntButton {
  char pad0[0x18];
  bool visible;
  char pad19[0xd0 - 0x19];
  bool enabled;  // +0xd0
};

class CPlayerProfileV1 {
public:
  bool GivesCollectibles(const std::string &track);   // 0x4a8928, name is a guess
  bool HasHunt(const std::string &track);             // 0x4a9194, name is a guess
  bool HasViewedScreenHelp(const std::string &id) const;  // 0x475d20
  char pad0[0x508];
  long collectibleStart, collectibleEnd;                  // +0x508, seconds, names are guesses
};

// What the cards need of the systems.
// The specialty buildings, as far as this file goes.
struct SItemBuilding {
  char pad0[0x48];
  std::string name;                                // +0x48, of its picture's file; name is a guess
};
class CSpecialtyBuildings {
public:
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual SItemBuilding *Find(std::string id);     // slot 3, name is a guess
};

// One of the three events that can lock a map, as far as this file goes.
class CItemEvent {
public:
  std::string GetRunningId() const;                // 0x406cd8, 0x43b8f8, 0x41bda4
};
// The sparks of a medal, as far as Update goes.
struct SItemSparks {
  void Update(const double &dt);                   // 0x81ff28
  char pad0[0x10];
  bool emitting;                                   // +0x10, names are guesses
  int count;                                       // +0x14
  char pad18[4];
  float x, y;                                      // +0x1c
};
// A picture's alpha, the slot before the one with a name.
class CFadeSprite {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
  V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31)
  V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
  V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55) V(56) V(57) V(58) V(59) V(60) V(61)
#undef V
  virtual void SetFade(float alpha, int channels);  // slot 62, name is a guess
};

static inline float EaseBack(float t) {
  if (t * 0.5f < 1.0f) return t * t * (t * 3.5949095f + -2.5949095f);
  t += -2.0f;
  return t * t * (t * 3.5949095f + 2.5949095f) + 2.0f;
}

static inline bool IsRunning(const char *event, const std::string &id) {
  return reinterpret_cast<const CItemEvent *>(event)->GetRunningId() == id;
}

struct SItemSystems {
  char pad0[0x28];
  class CFontManager *fonts;                       // +0x28
  char pad30[0xb8 - 0x30];
  class CLoc *loc;                                 // +0xb8
  char padc0[0x138 - 0xc0];
  CTowerFactory *towerFactory;                     // +0x138
  char pad140[0x168 - 0x140];
  CSpecialtyBuildings *buildings;                  // +0x168
  char pad170[0x180 - 0x170];
  CPlayerProfileV1 *profile;                       // +0x180
  char pad188[0x1e8 - 0x188];
  CTheCrucibleManager *crucible;                   // +0x1e8
  CMixNMatchManager *mixNMatch;                    // +0x1f0
  char *Event(int at) const { return *(char *const *)((const char *)this + at); }
};

// The members that the shared header keeps as padding.
struct SMapItemParts : public CBaseScrollerItem {
  float darkness;                                  // +0xe8
  char padec[4];
  CMarkParticles *particles;                       // +0xf0
  char padf8[0x100 - 0xf8];
  SItemSystems *systems;                           // +0x100
  float shakeTime, shakeLength;                    // +0x108, of the lock's picture after a tap; names are guesses
  float shakeSpeed, shakeMax, shakeMin;            // +0x110
  bool shakeRising;                                // +0x11c
  bool unlockPending;                              // +0x11d
  CTransitions *transitions;                       // +0x120
  char pad128[8];
  int unlockTransition;                            // +0x130
  std::vector<CSprite *> shown;                    // +0x138
  CSprite *ribbons[6];                             // +0x150
  CSprite *more[6];                                // +0x180
  char pad1b0[0x1e0 - 0x1b0];
  CSprite *medals[2][6];                           // +0x1e0
  CCompoundSprite *animation;                      // +0x240
  CSprite *lockSprite;                             // +0x248
  CSprite *unknown250;
  CSprite *medalBar;                               // +0x258
  CBasePositionableObject *markParent;              // +0x260
  CMarkEffect *firstEffect, *secondEffect;         // +0x268
  CSprite *firstMark, *secondMark;                 // +0x278
  CTextObject *collectibleLabel;                   // +0x288
  SSpriteInfo *collectibleIcon;                    // +0x290
  int collectibleTransition;                       // +0x298
  std::string huntName;                            // +0x2a0, the file of the hunt's picture, name is a guess
  CMarkEffect *huntEffect;                         // +0x2b8
  CSprite *huntSprite;                             // +0x2c0
  SHuntButton *huntButton;                         // +0x2c8
  CBasePositionableObject *preferred, *preferredTop;  // +0x2d0, the banners of today's events, names are guesses
  CBasePositionableObject *crucibleBanner, *crucibleTop;  // +0x2e0
  CBasePositionableObject *mixBanner, *mixTop;        // +0x2f0
  CBasePositionableObject *teamBanner, *teamTop;      // +0x300
  CSprite *fade;                                   // +0x310
  CSprite *glow;                                   // +0x318
  CSprite *glowTop;                                // +0x320
  CSprite *mark;                                   // +0x328
  CTextObject *unlockLabel;                        // +0x330
  int newTransition;                               // +0x338
  char pad33c[0x340 - 0x33c];
  CBasePositionableObject *lockPicture;            // +0x340, name is a guess
  CSprite *title;                                  // +0x348
  char pad350[0x380 - 0x350];
  std::string trackName;                           // +0x380, name is a guess
  char pad398[0x44c - 0x398];
  bool locked;                                     // +0x44c
  char pad44d[3];
  bool hasCollectible, hasHunt;                    // +0x450, names are guesses
  bool timedCollectible;                           // +0x452, name is a guess
  bool hasTeam, hasPreferred;                      // +0x453, names are guesses
  char pad455[0x4b0 - 0x455];
  int medalSet, shownMedalSet;                     // +0x4b0

  virtual void Draw(bool withChildren);
  static void Turn(CSprite *s, float by) {
    *(float *)((char *)s + 0xbc) += by;
    s->MarkMoved();
  }
  // Takes a colour and does nothing with it here.
  static void NoColour(CColour) {}
  void TintSprite(CColour colour) { unknown250->SetAllColours(colour, 4); }
  static float Less(float v, float by) { return v - by; }
  float HalfWidth() const { return lockSprite->half.x * lockSprite->scale.x; }
  float HalfHeight() const { return lockSprite->half.y * lockSprite->scale.y; }
  static float GetAngle(const CSprite *s) { return *(const float *)((const char *)s + 0xbc); }

  static float Clamp(float v, float low, float high) {
    if (v < low) return low;
    if (v > high) return high;
    return v;
  }
  CGameSystemPointers *systems2() const { return reinterpret_cast<CGameSystemPointers *>(systems); }
  void Remember(const int &set) { shownMedalSet = set; }
  void HideOne(int i) {
    if (medals[shownMedalSet][i]) medals[shownMedalSet][i]->visible = false;
  }
  void RockOne(int i, float by) {
    if (medals[medalSet][i] && medals[medalSet][i]->visible) ribbons[i]->SetAngle(Clamp(GetAngle(ribbons[i]) + by, -45, 45));
  }

  CSprite *GetMedal(int medal) {
    switch (medal) {
    case 1: return medals[medalSet][1];
    case 4: return medals[medalSet][2];
    case 8: return medals[medalSet][3];
    case 16: return medals[medalSet][0];
    case 32: return medals[medalSet][4];
    case 64: return medals[medalSet][5];
    }
    return 0;
  }
};

#define PARTS() static_cast<SMapItemParts *>(static_cast<CBaseScrollerItem *>(this))

STrackInfo::STrackInfo(const STrackInfo &o) = default;
STrackInfo::~STrackInfo() = default;

CMapSelectItem::~CMapSelectItem() {
  transitions->DeleteTransition(collectibleTransition);
  transitions->DeleteTransition(unlockTransition);
  transitions->DeleteTransition(newTransition);
#define REMOVE(p) \
  if (p) {        \
    delete p;     \
    p = 0;        \
  }
  REMOVE(huntButton)
  REMOVE(glowPoint)
  REMOVE(animation)
  REMOVE(unknown128)
  REMOVE(unknown250)
  REMOVE(medalBar)
  REMOVE(firstMark)
  REMOVE(secondMark)
#undef REMOVE
}

void CMapSelectItem::SetMastery(int on) {
  PARTS()->medalSet = on;
  if (PARTS()->shownMedalSet != -1 && PARTS()->shownMedalSet != on) {
    PARTS()->HideOne(0);
    PARTS()->HideOne(1);
    PARTS()->HideOne(2);
    PARTS()->HideOne(3);
    PARTS()->HideOne(4);
    PARTS()->HideOne(5);
  }
  PARTS()->Remember(PARTS()->medalSet);
#define BANNER(banner, top)                                                                \
  if (PARTS()->banner) PARTS()->banner->visible = !PARTS()->locked && !PARTS()->medalSet;  \
  if (PARTS()->top) PARTS()->top->visible = !PARTS()->banner->visible;
  BANNER(preferred, preferredTop)
  BANNER(crucibleBanner, crucibleTop)
  BANNER(mixBanner, mixTop)
  BANNER(teamBanner, teamTop)
#undef BANNER
}

void CMapSelectItem::ShakeLock(const float &dt) {
  CSprite *lock = static_cast<CSprite *>(PARTS()->lockPicture);
  if (!lock) return;
  PARTS()->shakeTime += dt;
  if (PARTS()->shakeTime < PARTS()->shakeLength) {
    if (!PARTS()->shakeRising) {
      if (SMapItemParts::GetAngle(lock) <= PARTS()->shakeMin) {
        PARTS()->shakeRising = true;
      } else {
        SMapItemParts::Turn(lock, -(PARTS()->shakeSpeed * dt));
      }
    } else if (SMapItemParts::GetAngle(lock) >= PARTS()->shakeMax) {
      PARTS()->shakeRising = false;
    } else {
      SMapItemParts::Turn(lock, PARTS()->shakeSpeed * dt);
    }
  } else if (SMapItemParts::GetAngle(lock) > 0) {
    SMapItemParts::Turn(lock, -(PARTS()->shakeSpeed * dt));
    if (SMapItemParts::GetAngle(static_cast<CSprite *>(PARTS()->lockPicture)) < 0)
      static_cast<CSprite *>(PARTS()->lockPicture)->SetAngle(0);
  } else if (SMapItemParts::GetAngle(lock) < 0) {
    SMapItemParts::Turn(lock, PARTS()->shakeSpeed * dt);
    if (SMapItemParts::GetAngle(static_cast<CSprite *>(PARTS()->lockPicture)) > 0)
      static_cast<CSprite *>(PARTS()->lockPicture)->SetAngle(0);
  }
}

void CMapSelectItem::UpdateCollectibleTime() {
  CTextObject *label = PARTS()->collectibleLabel;
  if (!label || !PARTS()->timedCollectible) return;
  CPlayerProfileV1 *profile = PARTS()->systems->profile;
  long now = serverClock.time / 1000;
  if (profile->collectibleStart > now) {
    int left = profile->collectibleStart - now;
    std::string text = StringHelper::Format(
        PARTS()->systems->loc->GetText(0xbae, 0), PARTS()->systems->loc->GetClockText(left).c_str());
    PARTS()->collectibleLabel->SetText(text);
    PARTS()->collectibleLabel->visible = true;
    PARTS()->secondEffect->Start();
    PARTS()->secondMark->SetAlpha(0.1f, 4);
    PARTS()->firstMark->SetAlpha(0.5f, 4);
    if (PARTS()->transitions->IsMoving(PARTS()->collectibleTransition)) {
      PARTS()->transitions->Restart(PARTS()->collectibleTransition);
      PARTS()->transitions->Pause(PARTS()->collectibleTransition);
    }
  } else {
    long end = profile->collectibleEnd;
    PARTS()->secondMark->SetAlpha(1.0f, 4);
    PARTS()->firstMark->SetAlpha(1.0f, 4);
    if (!PARTS()->transitions->IsMoving(PARTS()->collectibleTransition)) {
      PARTS()->transitions->Restart(PARTS()->collectibleTransition);
      PARTS()->transitions->Resume(PARTS()->collectibleTransition);
    }
    if (end) {
      int left = end - now;
      std::string text = StringHelper::Format(
          PARTS()->systems->loc->GetText(0xbad, 0),
          PARTS()->systems->loc->GetClockText(left > 0 ? (unsigned)left : 0).c_str());
      PARTS()->collectibleLabel->SetText(text);
      PARTS()->collectibleLabel->visible = true;
      PARTS()->secondEffect->Start();
    } else {
      PARTS()->collectibleLabel->visible = false;
      PARTS()->secondEffect->Stop();
    }
  }
}

void CMapSelectItem::SetLocked(CGameSystemPointers *systems, bool locked, bool hides) {
  PARTS()->locked = locked;
  PARTS()->unlockLabel->visible = locked;
  PARTS()->lockPicture->visible = locked;
  if (locked) {
    if (PARTS()->lockSprite) PARTS()->lockSprite->SetRGBA(175, 175, 175, 255, 4);
    PARTS()->animation->SetRGB(175, 175, 175, 4);
    PARTS()->TintSprite(CColour(175, 175, 175, 255));
    SMapItemParts::NoColour(CColour(175, 175, 175, 255));
    if (hides && PARTS()->fade) PARTS()->fade->visible = true;
  } else {
    if (PARTS()->lockSprite) PARTS()->lockSprite->SetRGBA(255, 255, 255, 255, 4);
    if (PARTS()->animation) PARTS()->animation->SetRGB(255, 255, 255, 4);
    PARTS()->TintSprite(CColour(255, 255, 255, 255));
    SMapItemParts::NoColour(CColour(255, 255, 255, 255));
    if (hides) {
      bool seen = reinterpret_cast<SItemSystems *>(systems)->profile->HasViewedScreenHelp(PARTS()->trackName + "_fade");
      if (!seen && PARTS()->fade) PARTS()->fade->visible = true;
    }
  }
#define BANNER(banner, top)                                                                \
  if (PARTS()->banner) PARTS()->banner->visible = !PARTS()->locked && !PARTS()->medalSet;  \
  if (PARTS()->top) PARTS()->top->visible = !PARTS()->banner->visible;
  BANNER(preferred, preferredTop)
  BANNER(crucibleBanner, crucibleTop)
  BANNER(mixBanner, mixTop)
  BANNER(teamBanner, teamTop)
#undef BANNER
}

void CMapSelectItem::ShowFade() {
  if (PARTS()->fade) PARTS()->fade->visible = true;
}

void CMapSelectItem::SetUnlockText(std::string text) { PARTS()->unlockLabel->SetText(text); }

void CMapSelectItem::SetTitle(CSprite *bar) {
  PARTS()->title = bar;
  bar->SetParent(this);
}

void CMapSelectItem::SetMedal(int medal) {
  CSprite *sprite = PARTS()->GetMedal(medal);
  if (sprite) sprite->SetScale(0.0f, 0.0f);
  PARTS()->shown.push_back(sprite);
}

void CMapSelectItem::StartUnlock() {
  reinterpret_cast<SMapTransitions *>(PARTS()->transitions)->SetStep(PARTS()->unlockTransition, 0, 0, 0.5f, 0, 0, true);
  PARTS()->transitions->AddStep(PARTS()->unlockTransition, 0, 1.5f, 0.15f, 2);
}

void CMapSelectItem::Rock(float by) {
  PARTS()->RockOne(0, by);
  PARTS()->RockOne(1, by);
  PARTS()->RockOne(2, by);
  PARTS()->RockOne(3, by);
  PARTS()->RockOne(4, by);
  PARTS()->RockOne(5, by);
}

void CMapSelectItem::HideMedals() {
  for (int i = 0; i < 6; ++i) PARTS()->ribbons[i]->visible = false;
  for (int i = 0; i < 6; ++i) PARTS()->more[i]->visible = false;
}

void CMapSelectItem::AddMedal(int medal) {
  CSprite *sprite = PARTS()->GetMedal(medal);
  if (sprite) sprite->visible = true;
}

void SMapItemParts::Draw(bool withChildren) {
  vf41(0);
  if (isShown) {
    if (animation && animation->sheet) animation->visible = animation->sheet->state == 3;
    if (lockSprite && animation) lockSprite->visible = !animation->visible;
    if (glowTop) glowTop->Draw(withChildren);
    if (glow) glow->Draw(true);
    if (title) title->Draw(true);
    if (unlockLabel) unlockLabel->Draw(true);
  }
  particles->Draw();
  if (mark) mark->Draw(true);
}

void CMapSelectItem::UpdateMarks() {
  if (PARTS()->mark) PARTS()->mark->Draw(true);
}

bool CMapSelectItem::IsUnlocking() {
  if (PARTS()->unlockPending && PARTS()->transitions->IsOver(PARTS()->unlockTransition) && !PARTS()->particles->IsFinished()) {
    PARTS()->unlockPending = false;
    return true;
  }
  return false;
}

void CMapSelectItem::SetGlow(CCompoundSprite *g) { PARTS()->glow = g; }

void CMapSelectItem::OnLockedTap() { PARTS()->shakeTime = 0; }

bool CMapSelectItem::IsNew() { return PARTS()->fade && PARTS()->fade->visible; }

void CMapSelectItem::PlayUnlock() {
  if (PARTS()->fade && PARTS()->fade->visible && PARTS()->transitions->IsPaused(PARTS()->newTransition))
    PARTS()->transitions->Resume(PARTS()->newTransition);
}

void CMapSelectItem::SetCollectible(bool on) {
  if (PARTS()->collectibleTransition != -1) {
    PARTS()->transitions->Restart(PARTS()->collectibleTransition);
    if (on)
      PARTS()->transitions->Resume(PARTS()->collectibleTransition);
    else
      PARTS()->transitions->Pause(PARTS()->collectibleTransition);
  }
  if (PARTS()->firstEffect) {
    if (on)
      PARTS()->firstEffect->Start();
    else {
      PARTS()->firstEffect->Stop();
      PARTS()->secondEffect->Stop();
    }
  }
  if (PARTS()->firstMark) {
    PARTS()->firstMark->visible = on;
    PARTS()->secondMark->visible = on;
  }
}

void CMapSelectItem::SetHunt(bool on) {
  if (PARTS()->huntEffect) {
    if (on)
      PARTS()->huntEffect->Start();
    else
      PARTS()->huntEffect->Stop();
  }
  if (PARTS()->huntSprite) PARTS()->huntSprite->visible = on & 1;
  if (PARTS()->huntButton) {
    PARTS()->huntButton->enabled = on & 1;
    PARTS()->huntButton->visible = on & 1;
  }
}

void CMapSelectItem::SetCrucible(const SCrucibleInfo *info, bool done) {
  PARTS()->crucibleBanner->DeleteChildren();
  PARTS()->crucibleTop->DeleteChildren();
  if (!info) return;
  PARTS()->teamBanner->DeleteChildren();
  PARTS()->teamTop->DeleteChildren();
  PARTS()->hasPreferred = false;
  PARTS()->preferred->DeleteChildren();
  PARTS()->preferredTop->DeleteChildren();
  PARTS()->hasTeam = false;
  PARTS()->mixBanner->DeleteChildren();
  PARTS()->mixTop->DeleteChildren();
  boost::shared_ptr<CFont> font = PARTS()->systems->fonts->Get("oetztype_22_black_stroke");
  CColouredQuad *quad = new CColouredQuad(Vec2(0, PARTS()->HalfHeight() * -0.5f),
                                          Vec2(PARTS()->HalfWidth() * 2 - 10, PARTS()->HalfHeight() * 0.25f));
  quad->SetColour(CColour(0, 0, 0, 50), 4);
  quad->SetParent(PARTS()->crucibleBanner);
  CTextObject *text = new CTextObject(Vec2(0, 0), font, "");
  text->SetParent(quad);
  if (!done) {
    text->SetText(StringHelper::Format(PARTS()->systems->loc->GetText(0xc9e, 0),
                                       PARTS()->systems->crucible->GetTimeText("cycle").c_str()));
    CColouredQuad *below = new CColouredQuad(Vec2(0, PARTS()->HalfHeight() * 3 * 0.25f),
                                             Vec2(PARTS()->HalfWidth() * 2 - 10, SMapItemParts::Less(PARTS()->HalfHeight() * 0.5f, 10)));
    below->SetColour(CColour(0, 0, 0, 50), 4);
    below->SetParent(PARTS()->crucibleBanner);
    PARTS()->systems->crucible->SetupRewards(
        PARTS()->HalfWidth(), PARTS()->HalfHeight(),
        PARTS()->crucibleBanner);
  } else {
    text->SetText(StringHelper::Format(PARTS()->systems->loc->GetText(0xca1, 0),
                                       PARTS()->systems->crucible->GetTimeText("cycle").c_str()));
  }
}

void CMapSelectItem::SetMixNMatch(const SMixNMatchInfo *info, bool done) {
  PARTS()->mixBanner->DeleteChildren();
  PARTS()->mixTop->DeleteChildren();
  if (!info) return;
  PARTS()->teamBanner->DeleteChildren();
  PARTS()->teamTop->DeleteChildren();
  PARTS()->hasPreferred = false;
  PARTS()->preferred->DeleteChildren();
  PARTS()->preferredTop->DeleteChildren();
  PARTS()->hasTeam = false;
  PARTS()->crucibleBanner->DeleteChildren();
  PARTS()->crucibleTop->DeleteChildren();
  boost::shared_ptr<CFont> font = PARTS()->systems->fonts->Get("oetztype_22_black_stroke");
  CColouredQuad *quad = new CColouredQuad(Vec2(0, PARTS()->HalfHeight() * -0.5f),
                                          Vec2(PARTS()->HalfWidth() * 2 - 10, PARTS()->HalfHeight() * 0.25f));
  quad->SetColour(CColour(0, 0, 0, 50), 4);
  quad->SetParent(PARTS()->mixBanner);
  CTextObject *text = new CTextObject(Vec2(0, 0), font, "");
  text->SetParent(quad);
  if (!done) {
    text->SetText(StringHelper::Format(PARTS()->systems->loc->GetText(0xc9e, 0),
                                       PARTS()->systems->mixNMatch->GetTimeText("cycle").c_str()));
    CColouredQuad *below = new CColouredQuad(Vec2(0, PARTS()->HalfHeight() * 3 * 0.25f),
                                             Vec2(PARTS()->HalfWidth() * 2 - 10, SMapItemParts::Less(PARTS()->HalfHeight() * 0.5f, 10)));
    below->SetColour(CColour(0, 0, 0, 50), 4);
    below->SetParent(PARTS()->mixBanner);
    PARTS()->systems->mixNMatch->SetupRewards(
        PARTS()->HalfWidth(), PARTS()->HalfHeight(),
        PARTS()->mixBanner);
  } else {
    text->SetText(StringHelper::Format(PARTS()->systems->loc->GetText(0xca1, 0),
                                       PARTS()->systems->mixNMatch->GetTimeText("cycle").c_str()));
  }
}

static inline float Half(float v) { return v * 0.5f; }
static inline float From(float by, float of) { return of - by; }
static inline float Add(float a, float b) { return a + b; }
static inline Vec2 Place(float w, float sw, float h, float sh) {
  float a = w * 0.5f, b = sw / -3.0f, c = h * -0.5f, d = sh / 3.0f;
  return Vec2(Add(a, b), Add(d, c));
}

void CMapSelectItem::CreateCollectible() {
  CTextureManager *textures = PARTS()->systems2()->textures;
  bool gives = PARTS()->systems->profile->GivesCollectibles(PARTS()->trackName);
  if (gives && !PARTS()->hasCollectible) {
    CPoppingObject *first = new CPoppingObject(PARTS()->systems2(), 0, 6, 1, 0.2f);
    PARTS()->firstEffect = (CMarkEffect *)first;
    first->SetParent(PARTS()->markParent);
    PARTS()->secondMark = new CCompoundSprite(
        Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "spinning_flare.json", true), 0);
    static_cast<CCompoundSprite *>(PARTS()->secondMark)->timeline->Loop(false);
    PARTS()->secondMark->SetParent((CBasePositionableObject *)PARTS()->firstEffect);
    PARTS()->secondMark->visible = false;
    PARTS()->secondMark->SetScale(0.65f, 0.65f);
    CSprite *icon = new CSprite(Vec2(0, 0), PARTS()->collectibleIcon, false);
    PARTS()->firstMark = icon;
    icon->SetParent((CBasePositionableObject *)PARTS()->firstEffect);
    PARTS()->firstMark->visible = false;
    float x = Half(PARTS()->animation->GetScaledWidth()) - PARTS()->firstMark->GetScaledWidth() / 3.0f;
    float y = From(Half(PARTS()->animation->GetScaledHeight()), PARTS()->firstMark->GetScaledHeight() / 3.0f);
    ((CBasePositionableObject *)PARTS()->firstEffect)->SetPosition(Vec2(x, y));
    CPoppingObject *second = new CPoppingObject(PARTS()->systems2(), 0, 6, 1, 0.2f);
    PARTS()->secondEffect = (CMarkEffect *)second;
    second->SetParent(PARTS()->markParent);
    ((CBasePositionableObject *)PARTS()->secondEffect)->SetPosition(Vec2(0, y + 20.0f));
    boost::shared_ptr<CFont> font = PARTS()->systems2()->fonts->Get("oetztype_20_black_stroke");
    PARTS()->collectibleLabel = new CTextObject(Vec2(0, 0), font, "");
    PARTS()->collectibleLabel->SetParent((CBasePositionableObject *)PARTS()->secondEffect);
    PARTS()->collectibleTransition = PARTS()->transitions->Create(0, true);
    PARTS()->transitions->AddStep(PARTS()->collectibleTransition, 1.0f, 1.4f, 1, 0.1f, 3);
    PARTS()->transitions->AddStep(PARTS()->collectibleTransition, 1.4f, 1.0f, 1, 0.1f, 3);
    PARTS()->transitions->AddStep(PARTS()->collectibleTransition, 1.0f, 1.0f, 1, 0.05f, 3);
    PARTS()->transitions->AddStep(PARTS()->collectibleTransition, 1.0f, 1.2f, 1, 0.05f, 3);
    PARTS()->transitions->AddStep(PARTS()->collectibleTransition, 1.2f, 1.0f, 1, 0.05f, 3);
    PARTS()->transitions->AddStep(PARTS()->collectibleTransition, 1.0f, 1.0f, 1, 1.5f, 0);
    PARTS()->transitions->Restart(PARTS()->collectibleTransition);
    PARTS()->transitions->Pause(PARTS()->collectibleTransition);
  }
  PARTS()->hasCollectible = gives;
  if (PARTS()->huntName != "") {
    bool hunt = PARTS()->systems->profile->HasHunt(PARTS()->trackName);
    if (hunt && !PARTS()->hasHunt) {
      CPoppingObject *popping = new CPoppingObject(PARTS()->systems2(), 0, 6, 1, 0.2f);
      PARTS()->huntEffect = (CMarkEffect *)popping;
      popping->SetParent(PARTS()->markParent);
      CBossTrailEmitter *sparks =
          new CBossTrailEmitter(PARTS()->systems2(), 0.1f, 12.0f, 22.0f, 0.4f, 1.0f, 1.0f);
      PARTS()->huntButton = (SHuntButton *)sparks;
      sparks->AddSprite(PARTS()->systems2()->textures->GetSpriteInfoPtr("bloonhunt_sheet", "golden_bloon_glow"));
      ((CBossTrailEmitter *)PARTS()->huntButton)
          ->AddSprite(PARTS()->systems2()->textures->GetSpriteInfoPtr("bloonhunt_sheet", "golden_bloon_sparkle"));
      ((CBossTrailEmitter *)PARTS()->huntButton)->SetPosition(-5.0f, 30.0f);
      ((CBossTrailEmitter *)PARTS()->huntButton)->SetParent((CBasePositionableObject *)PARTS()->huntEffect);
      std::string folder = "Assets/JSON/UILayout/";
      CCompoundSprite *picture =
          new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, PARTS()->huntName, true), 0);
      PARTS()->huntSprite = picture;
      picture->LoopFrom(0);
      PARTS()->huntSprite->SetParent((CBasePositionableObject *)PARTS()->huntEffect);
      PARTS()->huntSprite->visible = false;
      ((CBossTrailEmitter *)PARTS()->huntButton)->visible = false;
      Vec2 at = Place(PARTS()->animation->GetScaledWidth(), PARTS()->huntSprite->GetScaledWidth(),
                      PARTS()->animation->GetScaledHeight(), PARTS()->huntSprite->GetScaledHeight());
      ((CBasePositionableObject *)PARTS()->huntEffect)->SetPosition(at);
    }
    PARTS()->hasHunt = hunt;
  }
  if (PARTS()->hasCollectible && PARTS()->hasHunt) {
    float x = -(Half(PARTS()->animation->GetScaledWidth()) - PARTS()->huntSprite->GetScaledWidth() / 3.0f);
    float y = From(Half(PARTS()->animation->GetScaledHeight()), PARTS()->huntSprite->GetScaledHeight() / 3.0f);
    ((CBasePositionableObject *)PARTS()->huntEffect)->SetPosition(Vec2(x, y));
  }
}

void CMapSelectItem::SetMonkeyTeam(const SMonkeyTeamInfo *info) {
  PARTS()->teamBanner->DeleteChildren();
  PARTS()->teamTop->DeleteChildren();
  PARTS()->hasPreferred = false;
  if (!info) return;
  PARTS()->preferred->DeleteChildren();
  PARTS()->preferredTop->DeleteChildren();
  PARTS()->hasTeam = false;
  CTextureManager *textures = PARTS()->systems2()->textures;
  CSprite *box = new CSprite(Vec2(116, -74), textures->GetSpriteInfoPtr("newshared", "challenge_monkey_icon"), false);
  box->SetParent(PARTS()->teamTop);
  boost::shared_ptr<CFont> font = PARTS()->systems->fonts->Get("oetztype_22_black_stroke");
  CLoc *loc = PARTS()->systems->loc;
  CBasePositionableObject *holder = new CBasePositionableObject();
  std::string file = "challenge_monkey_banner_small.json";
  float bannerX, nameX, holderX;
  if (info->towers.size() >= 4) {
    file = "challenge_monkey_banner_large.json";
    bannerX = -78;
    nameX = 28;
    holderX = 106;
  } else {
    bannerX = -62;
    nameX = 32;
    holderX = 90;
  }
  CCompoundSprite *banner = new CCompoundSprite(
      Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/Challenge Monkey/", file, true), 0);
  banner->SetX(bannerX);
  banner->SetParent(PARTS()->teamBanner);
  CTextObject *text = new CTextObject(Vec2(0, -34), font, loc->GetText(0xbdd, 0));
  text->SetColour(CColour::kGold, 0);
  text->SetScale(1, 1);
  text->SetAnchor(0, 4);
  text->SetParent(PARTS()->teamBanner);
  holder->SetPosition(Vec2(holderX, -9));
  holder->SetParent(banner);
  CTextObject *second = new CTextObject(Vec2(0, 21), font, loc->GetText(0xbdf, 0));
  second->SetScale(0.75f, 0.75f);
  second->SetAnchor(0, 4);
  second->SetParent(holder);
  CTextObject *third = new CTextObject(Vec2(0, 22), font,
                                       StringHelper::Format(loc->GetText(0xbdb, 0), (int)roundf(info->unknown5c)));
  third->SetColour(CColour::kGold, 0);
  third->SetScale(0.75f, 0.75f);
  third->SetAnchor(0, 3);
  third->SetParent(holder);
  float last = (unsigned)(info->towers.size() - 1);
  unsigned i = 0;
  for (std::vector<std::string>::const_iterator it = info->towers.begin(); it != info->towers.end(); ++it, ++i) {
    CSprite *back = new CSprite(Vec2(nameX * (i + last * -0.5f), 0),
                                textures->GetSpriteInfoPtr("newshared", "preferred_monkey_box"), false);
    back->SetParent(holder);
    SSpriteInfo *sprite = 0;
    if (textures->HasSprite("basic_avatars", *it + "_avatar")) {
      sprite = textures->GetSpriteInfoPtr("basic_avatars", *it + "_avatar");
    } else {
      unsigned long type = reinterpret_cast<CFlagStringConvertor *>(
                               reinterpret_cast<char *>(PARTS()->systems->towerFactory) + 0x80)
                               ->Find(0, *it);
      CTowerFactory::Info *tower = PARTS()->systems->towerFactory->GetInfoByType(type);
      if (tower) {
        std::string icon = tower->avatar;
        if (icon != "") sprite = textures->GetSpriteInfoPtr("special_agent_hut_avatars_icons", icon);
      }
    }
    CSprite *avatar = new CSprite(Vec2(0, 0), sprite, false);
    avatar->SetParent(back);
    Vec2 room = back->GetScaledSize();
    Vec2 got = avatar->GetScaledSize();
    float x = (room.x + 2) / got.x, y = (room.y + 2) / got.y;
    float scale = x < y ? x : y;
    avatar->SetScale(scale, scale);
  }
}

static inline Vec2 Past(Vec2 v, float by) { return Vec2(v.x + by, v.y + by); }

void CMapSelectItem::SetPreferredMonkey(const SPreferredMonkeyInfo *info) {
  PARTS()->preferred->DeleteChildren();
  PARTS()->preferredTop->DeleteChildren();
  PARTS()->hasTeam = false;
  if (!info) return;
  PARTS()->teamBanner->DeleteChildren();
  PARTS()->teamTop->DeleteChildren();
  PARTS()->hasPreferred = false;
  CTextureManager *textures = PARTS()->systems2()->textures;
  CSprite *box = new CSprite(Vec2(116, -74), textures->GetSpriteInfoPtr("newshared", "preferred_monkey_icon"), false);
  box->SetParent(PARTS()->preferredTop);
  boost::shared_ptr<CFont> font = PARTS()->systems->fonts->Get("oetztype_22_black_stroke");
  CLoc *loc = PARTS()->systems->loc;
  CBasePositionableObject *holder = new CBasePositionableObject();
  CBasePositionableObject *bonusHolder = new CBasePositionableObject();
  std::string file;
  SItemBuilding *building = 0;
  if (!info->building.empty()) building = PARTS()->systems->buildings->Find(info->building);
  float bannerX, holderX, bonusX;
  if (building) {
    if (info->towers.size() >= 3) {
      file = "preferred_monkey_banner_large_bonus.json";
      bannerX = -85;
      holderX = 81;
      bonusX = 168;
    } else {
      file = "preferred_monkey_banner_small_bonus.json";
      bannerX = -68;
      holderX = 65;
      bonusX = 135;
    }
  } else {
    bonusX = 0;
    if (info->towers.size() >= 3) {
      file = "preferred_monkey_banner_large.json";
      bannerX = -72;
      holderX = 85;
    } else {
      file = "preferred_monkey_banner_small.json";
      bannerX = -42;
      holderX = 68;
    }
  }
  CCompoundSprite *banner = new CCompoundSprite(
      Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/Preferred Monkey/", file, true), 0);
  banner->SetX(bannerX);
  banner->SetParent(PARTS()->preferred);
  CTextObject *text = new CTextObject(Vec2(0, -34), font, loc->GetText(0xbd6, 0));
  text->SetColour(CColour::kGold, 0);
  text->SetScale(1, 1);
  text->SetAnchor(0, 4);
  text->SetParent(PARTS()->preferred);
  holder->SetPosition(Vec2(holderX, -5));
  bonusHolder->SetPosition(Vec2(bonusX, 10));
  holder->SetParent(banner);
  bonusHolder->SetParent(banner);
  CTextObject *second = new CTextObject(Vec2(0, 15), font,
                                        StringHelper::Format(loc->GetText(0xbdb, 0), (int)roundf(info->unknown78)));
  second->SetColour(CColour::kGold, 0);
  second->SetScale(0.75f, 0.75f);
  second->SetAnchor(0, 3);
  second->SetParent(holder);
  float last = (unsigned)(info->towers.size() - 1);
  unsigned i = 0;
  for (std::map<std::string, int>::const_iterator it = info->towers.begin(); it != info->towers.end(); ++it, ++i) {
    CSprite *back = new CSprite(Vec2((i + last * -0.5f) * 29, 0),
                                textures->GetSpriteInfoPtr("newshared", "preferred_monkey_box"), false);
    back->SetParent(holder);
    CSprite *avatar = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("basic_avatars", it->first + "_avatar"), false);
    avatar->SetParent(back);
    Vec2 room = back->GetScaledSize();
    Vec2 got = avatar->GetScaledSize();
    float x = (room.x + 2) / got.x, y = (room.y + 2) / got.y;
    float scale = x < y ? x : y;
    avatar->SetScale(scale, scale);
    if ((unsigned)it->second >= 2) {
      CTextObject *count = new CTextObject(Past(Vec2(back->half.x * back->scale.x, back->half.y * back->scale.y), 2),
                                           font, StringHelper::Format("x%d", (unsigned)it->second));
      count->SetScale(0.85f, 0.85f);
      count->SetAnchor(2, 4);
      count->SetParent(back);
    }
  }
  if (building) {
    CCompoundSprite *spin = new CCompoundSprite(
        Vec2(0, -10), textures->GetCompoundSprite("Assets/JSON/UILayout/", "spinning_flare.json", true), 0);
    spin->timeline->Loop(false);
    spin->SetParent(bonusHolder);
    spin->visible = true;
    spin->SetScale(0.45f, 0.45f);
    CCompoundSprite *picture = new CCompoundSprite(
        Vec2(0, 0),
        textures->GetCompoundSprite("Assets/JSON/UILayout/Specialty Buildings/", building->name + ".json", true), 0);
    picture->SetParent(bonusHolder);
    picture->SetScale(0.25f, 0.25f);
    CTextObject *bonus = new CTextObject(
        Vec2(0, 6), font, StringHelper::Format(loc->GetText(0xbdc, 0), (int)roundf(info->unknown7c * 100)));
    bonus->SetColour(CColour::kGold, 0);
    bonus->SetScale(0.65f, 0.65f);
    bonus->SetAnchor(0, 3);
    bonus->SetParent(bonusHolder);
    bonus->SetWrap(58 / bonus->scale.x, true);
  }
}

void CMapSelectItem::Update(const float &dt) {
  CTransitions *t = PARTS()->transitions;
  if (t->IsMoving(unlockTransition)) {
    float size = PARTS()->transitions->Value(unlockTransition) * 0.75f;
    for (size_t i = 0; i < shown.size(); ++i)
      if (shown[i]) shown[i]->SetScale(size, size);
  } else if (PARTS()->transitions->IsDone(unlockTransition)) {
    if (PARTS()->unlockPending) {
      shown.clear();
    } else if (PARTS()->transitions->Value(unlockTransition) == 1.5f) {
      reinterpret_cast<SMapTransitions *>(PARTS()->transitions)->SetStep(unlockTransition, 1.5f, 1.0f, 0.1f, 3, 0, true);
      PARTS()->unlockPending = true;
      for (size_t i = 0; i < shown.size(); ++i) {
        if (shown[i]) {
          SItemSparks *sparks = reinterpret_cast<SItemSparks *>(PARTS()->particles);
          Vec3 at = shown[i]->GetTotalPosition();
          sparks->x = at.x;
          sparks->y = at.y;
          SItemSparks *on = reinterpret_cast<SItemSparks *>(PARTS()->particles);
          const double step = 0.4f;
          on->emitting = true;
          on->count = 0;
          reinterpret_cast<SItemSparks *>(PARTS()->particles)->Update(step);
          SItemSparks *off = reinterpret_cast<SItemSparks *>(PARTS()->particles);
          off->emitting = false;
          off->count = 0;
        }
      }
    }
  }
  if (PARTS()->fade && !PARTS()->transitions->IsPaused(PARTS()->newTransition)) {
    reinterpret_cast<CFadeSprite *>(PARTS()->fade)
        ->SetFade(Lerp(1.0f, 0.0f, PARTS()->transitions->Value(PARTS()->newTransition)), 4);
    if (PARTS()->transitions->IsOver(PARTS()->newTransition)) {
      PARTS()->transitions->Pause(PARTS()->newTransition);
      PARTS()->fade->visible = false;
    }
  }
  reinterpret_cast<SItemSparks *>(PARTS()->particles)->Update(dt);
  CBasePositionableObject *extra = *reinterpret_cast<CBasePositionableObject **>(reinterpret_cast<char *>(this) + 0x4a8);
  if (extra) extra->Update(dt);
  for (int i = 0; i < 6; ++i) PARTS()->ribbons[i]->SetAngle(SMapItemParts::GetAngle(PARTS()->ribbons[i]) * 0.65f);
  float dx = scroller->GetTotalPosition().x - GetTotalPosition().x;
  float grow = EaseBack(PARTS()->darkness) * 0.05f + 1.0f;
  float scale = grow * Lerp(1.0f, 0.5f, (float)(Abs((double)dx) / (double)*(int *)CScreen::Instance()));
  SetScale(scale, scale);
  if (PARTS()->title) {
    PARTS()->title->Update(dt);
    PARTS()->title->SetAlpha(1.0f - PARTS()->darkness, 4);
    CSprite *title = PARTS()->title;
    for (CBasePositionableObject::Children::iterator it = title->children.begin(); it != title->children.end(); ++it) {
      CTextObject *label = dynamic_cast<CTextObject *>(&*it);
      if (label) label->SetAlpha(1.0f - PARTS()->darkness);
    }
  }
  if (PARTS()->markParent) PARTS()->markParent->UpdateAll(dt);
  if (PARTS()->hasCollectible && PARTS()->firstMark->visible) {
    float mark = PARTS()->transitions->Value(PARTS()->collectibleTransition);
    PARTS()->firstMark->SetScale(mark, mark);
    if (PARTS()->transitions->IsOver(PARTS()->collectibleTransition)) {
      PARTS()->transitions->Restart(PARTS()->collectibleTransition);
      PARTS()->transitions->Resume(PARTS()->collectibleTransition);
    }
    UpdateCollectibleTime();
  }
  if (!bloonvasionId.empty() && !PARTS()->lockPicture->visible && !PARTS()->systems->Event(0x1e0)[0x58]) {
    if (IsRunning(PARTS()->systems->Event(0x1e0), bloonvasionId)) {
      SetLocked(PARTS()->systems2(), true, false);
      std::string text = PARTS()->systems->loc->GetText(0x146, 0);
      PARTS()->unlockLabel->SetText(text);
    }
  }
  if (!crucibleId.empty() && !PARTS()->lockPicture->visible && !PARTS()->systems->Event(0x1e8)[0x41]) {
    if (IsRunning(PARTS()->systems->Event(0x1e8), crucibleId)) {
      SetLocked(PARTS()->systems2(), true, false);
      std::string text = PARTS()->systems->loc->GetText(0x146, 0);
      PARTS()->unlockLabel->SetText(text);
    }
  }
  if (!mixNMatchId.empty() && !PARTS()->lockPicture->visible && !PARTS()->systems->Event(0x1f0)[0x41]) {
    if (IsRunning(PARTS()->systems->Event(0x1f0), mixNMatchId)) {
      SetLocked(PARTS()->systems2(), true, false);
      std::string text = PARTS()->systems->loc->GetText(0x146, 0);
      PARTS()->unlockLabel->SetText(text);
    }
  }
  ShakeLock(dt);
}
