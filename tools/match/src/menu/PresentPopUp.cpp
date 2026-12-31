// CPresentPopUp: the parcel that opens into a new tower once enough of it has been earned. CPresentPopUp is in the binary,
// member names are ours.
// NEAR  0x6a7f64 _ZN13CPresentPopUpC2EP19CGameSystemPointers
// NEAR  0x6a8074 _ZN13CPresentPopUp4InitEP11IScreenData
// NEAR  0x6a92f4 _ZN13CPresentPopUp6UpdateERKf
// Init: the original's stack frame is 16 bytes smaller and it is 24 bytes longer (how the avatar's name is held).
// Update: the original builds the analytics strings out of line (it treats that block as rarely run).
// Name is called out of line in Update and inlined in Init, so it is only declared here and Init has its body below.
// ASSUMPTION: what made the call cold in the original isn't known.
// MATCH 0x6a7a18 _GLOBAL__sub_I_PresentPopUp.cpp
// MATCH 0x6a8030 _ZN13CPresentPopUpD2Ev
// MATCH 0x6a8034 _ZThn392_N13CPresentPopUpD1Ev
// MATCH 0x6a803c _ZN13CPresentPopUpD0Ev
// MATCH 0x6a8054 _ZThn392_N13CPresentPopUpD0Ev
// MATCH 0x6a92e4 _ZN13CPresentPopUp11UpdateInputERKf
// MATCH 0x6a9a88 _ZN13CPresentPopUp6UninitEv
// MATCH 0x6a9ad4 _ZN13CPresentPopUp6OnBackEv
// MATCH 0x6a9b20 _ZN13CPresentPopUp8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6a9b4c _ZThn392_N13CPresentPopUp8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6a9b7c _ZN13CPresentPopUp8SetStateEi
#define FLAG_NAME_DECL_ONLY
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../loaders/string_helper.h"
#include "../event/analytics.h"
#include "../coop/popup.h"
#include "../hud/animation_system.h"
#include "../hud/button.h"
#include "../hud/colour.h"
#include "../hud/coloured_quad.h"
#include "../hud/events.h"
#include "../hud/font.h"
#include "../hud/input.h"
#include "../hud/math_helper.h"
#include "../hud/screen.h"
#include "../hud/sprite.h"
#include "../hud/systems.h"
#include "../hud/text_object.h"
#include "../transition/transitions.h"

std::string FormatNumber(int number, const std::string &separator);  // 0x83d148
// The sign with the name, the same as on the towers' buildings (src/screen/track_selection.h).
class CBuildingName : public CTextObject {
public:
  virtual ~CBuildingName();
  void HideLetters();                              // 0x4cd9ec
  void Show();                                     // 0x4ce044
  void SetName(const std::string &name);           // 0x4ce2ac
  bool IsShown();                                  // 0x4cd92c
  void FadeIn();                                   // 0x4ce57c
  bool IsFading() const { return !transitions.empty() && transitions[0] != -1; }
  char pad1a8[0x1e8 - sizeof(CTextObject)];
  std::vector<TRANS_ID> transitions;               // +0x1e8
};

// The body of CFlagStringConvertor::Name, for Init.
static inline std::string InlinedName(const CFlagStringConvertor &names, unsigned category, unsigned long value) {
  const CFlagStringConvertor::tCategory *c = names.GetCategoryPtr(category);
  if (!c) return "";
  int i = -1;
  switch (c->kind) {
  case CFlagStringConvertor::kFlags:
    while (value) {
      ++i;
      value >>= 1;
    }
    break;
  case CFlagStringConvertor::kNumbers: i = value; break;
  }
  if (i < 0 || (size_t)i >= c->names.size()) return "INVALID";
  return c->names[i];
}

static inline void ScaleBoth(CBasePositionableObject *object, float s) { object->SetScale(Vec2(s, s)); }

class CPresentPopUp : public CPopupScreenBase {
public:
  CPresentPopUp(CGameSystemPointers *systems);     // 0x6a7f64
  virtual ~CPresentPopUp();                        // 0x6a8030
  virtual void Init(IScreenData *data);            // 0x6a8074
  virtual void UpdateInput(const float &dt);       // 0x6a92e4
  virtual void Update(const float &dt);            // 0x6a92f4
  virtual void Uninit();                           // 0x6a9a88
  virtual void OnBack();                           // 0x6a9ad4
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6a9b20
  virtual void SetState(int state);                // 0x6a9b7c

private:
  CCompoundSprite *parcel;                         // +0x400
  CSprite *leftIcon;                               // +0x408
  CSprite *rightIcon;                              // +0x410
  CBasePositionableObject *prize;                  // +0x418
  CColouredQuad *flash;                            // +0x420
  CTextObject *description;                        // +0x428
  TRANS_ID flashTime;                              // +0x430
  TRANS_ID leftTime;                               // +0x434
  TRANS_ID rightTime;                              // +0x438
  TRANS_ID prizeTime;                              // +0x43c
  TRANS_ID textTime;                               // +0x440
  unsigned long tower;                             // +0x448, the type's flag
  bool opening;                                    // +0x450
};

CPresentPopUp::CPresentPopUp(CGameSystemPointers *systems)
    : CPopupScreenBase("PresentPopUp", systems), parcel(0), leftIcon(0), rightIcon(0), prize(0), flash(0), description(0),
      flashTime(-1), tower(1), opening(false) {
  flags |= STOPS_INPUT;
  leftTime = -1;
  textTime = -1;
  rightTime = -1;
  prizeTime = -1;
}

CPresentPopUp::~CPresentPopUp() {}

void CPresentPopUp::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  tower = 0x800000;
  STowerInfo *info = systems->towerFactory->GetInfoByType(0x800000);
  unsigned earned = systems->profile->GetTowerPops(tower);
  unsigned needed = info->popsNeeded;
  int left = 0;
  if (earned <= needed) left = needed - earned;
  boost::shared_ptr<CFont> font20 = fonts->GetFont("oetztype_20");
  boost::shared_ptr<CFont> font36 = fonts->GetFont("oetztype_36");
  if (needed <= earned) {
    StartUsingAsset(CAssetBag::eAssetType(0), "upgrades_popup");
    StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_20");
    StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_36");
  }
  unknown1fc = true;
  unknown1fd = true;
  style.sheet = "newshared";
  AddCloseButton(0, "");
  CBasePositionableObject *holder = new CBasePositionableObject;
  std::string folder = "Assets/JSON/UILayout/";
  if (needed > earned) {
    CCompoundSprite *tag = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "shared_tag.json", true), 0);
    tag->SetParent(holder);
    boost::shared_ptr<CFont> font30 = fonts->GetFont("oetztype_30");
    CTextObject *text = new CTextObject(
        Vec2(0, 0), font30,
        left == 1 ? loc->GetText(0x3c, 0)
                  : StringHelper::Format(loc->GetText(0x3b, 0).c_str(), FormatNumber(left, loc->GetText(2, 0)).c_str()));
    text->SetWrapWidth(tag->GetScaledWidth() * 0.6f, true);
    text->MoveTo(Vec2(20, 0));
    text->SetColour(CColour(0x53, 0, 0, 255), 0);
    text->SetParent(tag);
    text->SetAngle(5);
    AddRow(holder, 0);
  } else {
    CBasePositionableObject *parcelHolder = new CBasePositionableObject;
    parcel = new CCompoundSprite(Vec2(0, 82), textures->GetCompoundSprite(folder, "present_opening_complete.json", true), 0);
    parcel->SetParent(parcelHolder);
    AddRow(parcelHolder, 0);
    CBasePositionableObject *inside = new CBasePositionableObject;
    inside->visible = true;
    inside->SetParent(parcelHolder);
    CSprite *icon;
    {
      std::string sheet = "upgrades_popup";
      std::string sprite = "upgrades_ice_flow_thumb";
      icon = new CSprite(-120, 10, textures->GetSpriteInfoPtr(sheet, sprite), false);
      icon->SetAnchors(0, 0);
      icon->SetParent(inside);
    }
    leftIcon = icon;
    {
      std::string sheet = "upgrades_popup";
      std::string sprite = "upgrades_challenger_deep_thumb";
      icon = new CSprite(120, 10, textures->GetSpriteInfoPtr(sheet, sprite), false);
      icon->SetAnchors(0, 0);
      icon->SetParent(inside);
    }
    rightIcon = icon;
    CBasePositionableObject *flareHolder = new CBasePositionableObject;
    flareHolder->SetParent(inside);
    prize = flareHolder;
    CCompoundSprite *flare = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "spinning_flare.json", true), 0);
    flare->SetParent(flareHolder);
    flare->timeline->Loop(false);
    CSprite *avatar;
    {
      unsigned long type = tower;
      std::string sheet = "upgrades_popup";
      std::string name = InlinedName(*systems->towerFactory, 0, type);
      std::string avatarName = std::move(name) + "_avatar";
      avatar = new CSprite(0, 0, textures->GetSpriteInfoPtr(sheet, avatarName), false);
      avatar->SetAnchors(0, 0);
      avatar->SetParent(flareHolder);
    }
    avatar->SetScale(Vec2(1.5f, 1.5f));
    std::string towerName = systems->towerFactory->GetFile(tower);
    std::string towerText = systems->towerFactory->GetDescription(tower);
    SetupFontObject(&description, flareHolder, font20, Vec2(0, 80), 0, 0, towerText, CColour(255, 255, 255, 255));
    description->SetWrapWidth(CScreen::Instance()->width / 1.5f, true);
    description->visible = false;
    SetTitle("");
    static_cast<CTextObject *>(unknown250)->SetFont(font36);
    flash = new CColouredQuad(Vec2(0, 0), Vec2(CScreen::Instance()->unknown44[0], CScreen::Instance()->unknown44[1]));
    flash->SetParent(content);
    flash->visible = false;
  }
  Layout();
  flashTime = transitions->Create(0, true);
  transitions->AddStep(flashTime, 0, 0.2f, 1, 0.3f, TRANSITION_TYPE(0));
  transitions->Restart(flashTime);
  transitions->Pause(flashTime);
  {
  // ASSUMPTION: a local with an empty destructor, or something like it: these calls have their own landing pad.
  struct SEmptyScope {
    ~SEmptyScope() {}
  } scope;
  leftTime = transitions->Create(0, true);
  transitions->AddStep(leftTime, 0, 0, 1, 0, TRANSITION_TYPE(6));
  transitions->AddStep(leftTime, 0, 1, 1, 0.3f, TRANSITION_TYPE(6));
  transitions->Restart(leftTime);
  transitions->Pause(leftTime);
  if (leftIcon) leftIcon->visible = false;
  rightTime = transitions->Create(0, true);
  transitions->AddStep(rightTime, 0, 0, 1, 0.3f, TRANSITION_TYPE(6));
  transitions->AddStep(rightTime, 0, 1, 1, 0.3f, TRANSITION_TYPE(6));
  transitions->Restart(rightTime);
  transitions->Pause(rightTime);
  if (rightIcon) rightIcon->visible = false;
  prizeTime = transitions->Create(0, true);
  transitions->AddStep(prizeTime, 0, 0, 1, 0.6f, TRANSITION_TYPE(6));
  transitions->AddStep(prizeTime, 0, 1, 1, 0.3f, TRANSITION_TYPE(6));
  transitions->Restart(prizeTime);
  transitions->Pause(prizeTime);
  if (prize) prize->visible = false;
  }
  textTime = transitions->Create(0, true);
  transitions->AddStep(textTime, 0, 1, 1, 0.2f, TRANSITION_TYPE(6));
  transitions->Restart(textTime);
  transitions->Pause(textTime);
}

void CPresentPopUp::UpdateInput(const float &dt) {
  if (!opening) CPopupScreenBase::UpdateInput(dt);
}

void CPresentPopUp::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (closeButton && parcel && (popupState != 2 || parcel->visible)) {
    closeButton->SetDisabled(true);
    closeButton->visible = false;
  }
  if (popupState != 2) return;
  if (transitions->IsPaused(flashTime)) {
    if (transitions->IsPaused(prizeTime)) {
      if (parcel && parcel->timeline->time >= 1.199999f && parcel->visible) {
        transitions->Resume(flashTime);
        CBuildingName *name = static_cast<CBuildingName *>(unknown250);
        name->SetY(name->GetY() + 10);
        static_cast<CBuildingName *>(unknown250)->SetName(systems->towerFactory->GetFile(tower));
        static_cast<CBuildingName *>(unknown250)->SetColour(titleColour, 0);
        static_cast<CBuildingName *>(unknown250)->HideLetters();
        systems->profile->UnlockTower(tower);
        systems->events->Send(new CTowerUnlockedEvent(tower));
        systems->profile->Save(files, true, true);
        CTracking::Get()->Send(CTrackingEvent("OpenParcel").Add("Tower", systems->towerFactory->Name(0, tower)), true, 0, 2);
      } else if (prize && prize->visible && unknown250 && static_cast<CBuildingName *>(unknown250)->IsShown() &&
                 !static_cast<CBuildingName *>(unknown250)->IsFading()) {
        static_cast<CBuildingName *>(unknown250)->FadeIn();
        transitions->Resume(textTime);
      }
    } else {
      float time = transitions->GetValue(leftTime);
      leftIcon->visible = true;
      ScaleBoth(leftIcon, Lerp(0, 1, time));
      time = transitions->GetValue(rightTime);
      rightIcon->visible = true;
      ScaleBoth(rightIcon, Lerp(0, 1, time));
      time = transitions->GetValue(prizeTime);
      prize->visible = true;
      ScaleBoth(prize, Lerp(0, 1, time));
      if (transitions->IsOver(prizeTime)) {
        transitions->Pause(leftTime);
        transitions->Pause(rightTime);
        transitions->Pause(prizeTime);
        static_cast<CBuildingName *>(unknown250)->Show();
      }
    }
  } else {
    double time = transitions->GetValue(flashTime);
    flash->visible = true;
    flash->SetAlpha(Lerp(1, 0, Clamp(time, 0, 1)), CColouredQuad::ALL);
    parcel->visible = false;
    closeButton->SetDisabled(false);
    closeButton->visible = true;
    if (transitions->IsOver(flashTime)) {
      flash->visible = false;
      parcel->visible = false;
      transitions->Pause(flashTime);
      transitions->Resume(leftTime);
      transitions->Resume(rightTime);
      transitions->Resume(prizeTime);
    }
  }
  if (!transitions->IsPaused(textTime)) {
    float time = transitions->GetValue(textTime);
    ScaleBoth(description, Lerp(0, 1, time));
    description->visible = true;
    if (transitions->IsOver(textTime)) {
      transitions->Pause(textTime);
      opening = false;
    }
  }
}

void CPresentPopUp::Uninit() {
  CPopupScreenBase::Uninit();
  transitions->DeleteTransition(flashTime);
  transitions->DeleteTransition(textTime);
  transitions->DeleteTransition(leftTime);
  transitions->DeleteTransition(rightTime);
  transitions->DeleteTransition(prizeTime);
}

void CPresentPopUp::OnBack() {
  if (!opening) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CPresentPopUp::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) {
    ClosePopup();
    input->Reset();
  }
}

void CPresentPopUp::SetState(int state) {
  if (state == 2 && popupState != 2 && parcel) {
    opening = true;
    parcel->timeline->PlayToEnd(false);
    for (unsigned i = 0; i < parcel->parts.size(); i++) {
      CSprite *part = parcel->parts[i];
      if (part->spriteKind == 2) static_cast<CCompoundSprite *>(part)->timeline->PlayToEnd(false);
    }
  }
  CPopupScreenBase::SetState(state);
}
