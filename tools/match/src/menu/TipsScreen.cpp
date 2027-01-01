// BTD5
// NEAR 0x5e6f78 _ZN11CTipsScreenC2EP19CGameSystemPointers
// NEAR 0x5e86c0 _ZN11CTipsScreen9ChooseTipEj
// MATCH 0x5e7048 _ZN11CTipsScreenD2Ev
// MATCH 0x5e704c _ZThn392_N11CTipsScreenD1Ev
// MATCH 0x5e7054 _ZN11CTipsScreenD0Ev
// MATCH 0x5e706c _ZThn392_N11CTipsScreenD0Ev
// MATCH 0x5e90dc _ZN11CTipsScreen11CreateArrowE4Vec2S0_
// MATCH 0x5e9470 _ZN11CTipsScreen6UpdateERKf
// MATCH 0x5e939c _ZN11CTipsScreen7DismissEv
// MATCH 0x5e9268 _ZN11CTipsScreen6UninitEv
// MATCH 0x5e9354 _ZN11CTipsScreen11UpdateInputERKf
// MATCH 0x5e9dbc _ZN11CTipsScreen4DrawEv
// MATCH 0x5e9dec _ZN11CTipsScreen6OnBackEv
// MATCH 0x5e9e00 _ZN11CTipsScreen7HasTipsEP19CGameSystemPointersj
// MATCH 0x5e9e34 __cxx_global_array_dtor
// MATCH 0x5e9f58 __cxx_global_array_dtor.23
// MATCH 0x5ea07c __cxx_global_array_dtor.45
// MATCH 0x5ea308 __cxx_global_array_dtor.86
// The pop-up that explains something the first time it comes up. Names are ours except the classes'.
// Init is not written yet.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../coop/popup.h"
#include "menu_systems.h"
#include "../hud/building_name.h"
#include "../hud/font.h"
#include "../hud/coloured_quad.h"
#include "../hud/events.h"
#include "../event/analytics.h"
#include "../hud/animation_system.h"
#include "../transition/transitions.h"


class CGameScreen : public CBaseScreen {
public:
  virtual ~CGameScreen();
  void Resume();  // 0x5c499c
};

class CTipsScreen : public CPopupScreenBase {
public:
  CTipsScreen(CGameSystemPointers *s);  // 0x5e6f78
  virtual ~CTipsScreen();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // only so that the class is not abstract
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void OnBack();
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();

  int ChooseTip(unsigned tips);                // 0x5e86c0, the first of them that wasn't shown
  void CreateArrow(Vec2 at, Vec2 direction);   // 0x5e90dc
  void Dismiss();                              // 0x5e939c
  static bool HasTips(CGameSystemPointers *s, unsigned tips);  // 0x5e9e00

  int tip;                          // +0x400
  CCompoundSprite *animation;       // +0x408
  CTextObject *text;                // +0x410
  CSprite *arrow;                   // +0x418
  int arrowTransition;              // +0x420
  Vec2 arrowAt, arrowDirection;     // +0x424
  bool unwrapping;                  // +0x434
  CBasePositionableObject *parcel;  // +0x438
  CCompoundSprite *opening;         // +0x440
  CSprite *firstUpgrade, *secondUpgrade;  // +0x448
  CBasePositionableObject *tower;   // +0x458
  CColouredQuad *shade;             // +0x460
  CTextObject *caption;             // +0x468
  int fadeIn, showFirst, showSecond, showTower, showCaption;  // +0x470
  unsigned long towerType;          // +0x488
};

CTipsScreen::CTipsScreen(CGameSystemPointers *s)
    : CPopupScreenBase("TipsPopup", s), animation(0), text(0), arrow(0), arrowTransition(0), unwrapping(false), parcel(0),
      opening(0), firstUpgrade(0), secondUpgrade(0), tower(0), shade(0), caption(0), fadeIn(-1), towerType(1) {
  flags |= 8;
  showFirst = showSecond = showTower = showCaption = -1;
}

#define TIP(n) \
  if ((tips & (1 << n)) && !(systems->profile->shownTips & (1 << n))) return n
#define ALWAYS(n) \
  if (tips & (1 << n)) return n

int CTipsScreen::ChooseTip(unsigned tips) {
  TIP(0);
  TIP(1);
  TIP(2);
  TIP(3);
  TIP(4);
  TIP(5);
  TIP(6);
  TIP(7);
  TIP(8);
  TIP(9);
  TIP(10);
  ALWAYS(11);
  TIP(12);
  TIP(13);
  TIP(14);
  TIP(15);
  ALWAYS(16);
  TIP(17);
  ALWAYS(18);
  TIP(19);
  return -1;
}

void CTipsScreen::CreateArrow(Vec2 at, Vec2 direction) {
  arrowAt = at;
  arrowDirection = direction;
  if (arrow) {
    delete arrow;
    arrow = 0;
  }
  arrow = new CSprite(arrowAt, systems->textures->GetSpriteInfoPtr("shared_sheet", "tip_arrow"), false);
  arrow->SetAnchors(2, 0);
  arrow->SetAngle(ToAngle(arrowDirection));
}

CTipsScreen::~CTipsScreen() {}

void CTipsScreen::Uninit() {
  CPopupScreenBase::Uninit();
  systems->transitions->DeleteTransition(arrowTransition);
  if (arrow) {
    delete arrow;
    arrow = 0;
  }
  transitions->DeleteTransition(fadeIn);
  transitions->DeleteTransition(showCaption);
  transitions->DeleteTransition(showFirst);
  transitions->DeleteTransition(showSecond);
  transitions->DeleteTransition(showTower);
  CBaseScreen *game = screens->Find("GameScreen");
  if (game) static_cast<CGameScreen *>(game)->Resume();
}

static inline float Between(float from, float to, float v) { return Lerp(from, to, Clamp((double)v, 0.0, 1.0)); }
static inline Vec2 Both(float s) { return Vec2(s, s); }

void CTipsScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (animation) animation->Update(dt);
  if (arrow) arrow->MoveTo(arrowAt + arrowDirection * -20.0f * systems->transitions->GetValue(arrowTransition));
  if (parcel) parcel->UpdateAll(dt);
  if (closeButton && text && fadeIn != -1 && (popupState != 2 || text->visible)) {
    closeButton->SetDisabled(true);
    closeButton->visible = false;
  }
  if (popupState != 2 || fadeIn == -1) return;
  CBuildingName *name;
  if (transitions->IsPaused(fadeIn)) {
    if (transitions->IsPaused(showTower)) {
      if (opening && opening->timeline->time >= 1.199999f && opening->visible) {
        transitions->Resume(fadeIn);
        static_cast<CBuildingName *>(unknown250)->SetFont(fonts->GetFont("oetztype_36"));
        name = static_cast<CBuildingName *>(unknown250);
        name->SetY(name->GetY() + 10);
        static_cast<CBuildingName *>(unknown250)->SetName(systems->towerFactory->GetFile(towerType));
        static_cast<CBuildingName *>(unknown250)->SetColour(kColourPlayer, 0);
        static_cast<CBuildingName *>(unknown250)->Reset();
        text->visible = false;
        systems->profile->UnlockTower(towerType);
        systems->events->Send(new CTowerUnlockedEvent(towerType));
        systems->profile->Save(files, true, true);
        CTracking::Get()->Send(
            CTrackingEvent("OpenParcel").Add("Tower", systems->towerFactory->Name(0, towerType)), true, 0, 2);
      } else {
        if (tip == 16 && animation && animation->timeline->state == 0 && animation->visible && opening) {
          animation->visible = false;
          opening->GetParent()->visible = true;
          opening->visible = true;
          opening->timeline->PlayToEnd(false);
          for (unsigned i = 0; i < opening->parts.size(); ++i)
            if (opening->parts[i]->spriteKind == 2)
              static_cast<CCompoundSprite *>(opening->parts[i])->timeline->PlayToEnd(false);
        }
        if (tower && tower->visible && unknown250 && static_cast<CBuildingName *>(unknown250)->IsShown() &&
            static_cast<CBuildingName *>(unknown250)->IsWaiting()) {
          static_cast<CBuildingName *>(unknown250)->Pop();
          transitions->Resume(showCaption);
        }
      }
    } else {
      {
        float value = transitions->GetValue(showFirst);
        firstUpgrade->visible = true;
        firstUpgrade->SetScale(Both(Lerp(0.0f, 1.0f, value)));
      }
      {
        float value = transitions->GetValue(showSecond);
        secondUpgrade->visible = true;
        secondUpgrade->SetScale(Both(Lerp(0.0f, 1.0f, value)));
      }
      {
        float value = transitions->GetValue(showTower);
        tower->visible = true;
        tower->SetScale(Both(Lerp(0.0f, 1.0f, value)));
      }
      if (transitions->IsOver(showTower)) {
        transitions->Pause(showFirst);
        transitions->Pause(showSecond);
        transitions->Pause(showTower);
        static_cast<CBuildingName *>(unknown250)->Open();
      }
    }
  } else {
    float v = transitions->GetValue(fadeIn);
    shade->visible = true;
    shade->SetAlpha(Between(1.0f, 0.0f, v), 4);
    opening->visible = false;
    closeButton->SetDisabled(false);
    closeButton->visible = true;
    if (transitions->IsOver(fadeIn)) {
      shade->visible = false;
      opening->visible = false;
      transitions->Pause(fadeIn);
      transitions->Resume(showFirst);
      transitions->Resume(showSecond);
      transitions->Resume(showTower);
    }
  }
  if (transitions->IsPaused(showCaption)) return;
  float v = transitions->GetValue(showCaption);
  caption->SetScale(Both(Lerp(0.0f, 1.0f, v)));
  caption->visible = true;
  if (transitions->IsOver(showCaption)) {
    transitions->Pause(showCaption);
    unwrapping = false;
  }
}

void CTipsScreen::Dismiss() {
  if (tip != 17) {
    if (tip == 16 && caption && !caption->visible) {
      unwrapping = true;
      if (animation->timeline) animation->timeline->PlayToEnd(false);
      for (unsigned i = 0; i < animation->parts.size(); ++i)
        if (animation->parts[i]->spriteKind == 2)
          static_cast<CCompoundSprite *>(animation->parts[i])->timeline->PlayToEnd(false);
      return;
    }
    systems->profile->shownTips |= 1 << tip;
  }
  ClosePopup();
}

void CTipsScreen::UpdateInput(const float &dt) {
  if (!unwrapping) {
    CPopupScreenBase::UpdateInput(dt);
    if (popupState == 2 && input->IsTouch(0, 8)) Dismiss();
  }
}

void CTipsScreen::Draw() {
  CPopupScreenBase::Draw();
  if (arrow) arrow->Draw(true);
}

void CTipsScreen::OnBack() {
  if (popupState == 2) Dismiss();
}

bool CTipsScreen::HasTips(CGameSystemPointers *s, unsigned tips) {
  if (s->mode->hidesTips) return false;
  return (tips & ~s->profile->shownTips & 0xfffff) != 0;
}
