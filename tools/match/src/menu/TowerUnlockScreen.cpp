// CTowerUnlockScreen: the pop-up for a newly unlocked tower or fourth tier. CTowerUnlockScreen is in the binary, member
// names and the data's name are ours.
// MATCH 0x5f4b64 _GLOBAL__sub_I_TowerUnlockScreen.cpp
// MATCH 0x5f56ec _ZN18CTowerUnlockScreenC2EP19CGameSystemPointers
// MATCH 0x5f5788 _ZN18CTowerUnlockScreen10LoadAssetsEv
// MATCH 0x5f5958 _ZN18CTowerUnlockScreen4InitEP11IScreenData
// MATCH 0x5f6840 _ZN18CTowerUnlockScreen13GetAvatarNameEm
// MATCH 0x5f6974 _ZN18CTowerUnlockScreen6UninitEv
// MATCH 0x5f6a14 _ZN18CTowerUnlockScreen6UpdateERKf
// MATCH 0x5f6a64 _ZN18CTowerUnlockScreen8SetStateEi
// MATCH 0x5f6ad4 _ZN18CTowerUnlockScreen4DrawEv
// MATCH 0x5f6ad8 _ZN18CTowerUnlockScreen11UpdateInputERKf
// MATCH 0x5f6adc _ZN18CTowerUnlockScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5f6af0 _ZThn392_N18CTowerUnlockScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5f6b08 _ZN18CTowerUnlockScreen6OnBackEv
// MATCH 0x5f6b54 _ZN18CTowerUnlockScreenD0Ev
// MATCH 0x5f6b6c _ZThn392_N18CTowerUnlockScreenD1Ev
// MATCH 0x5f6b74 _ZThn392_N18CTowerUnlockScreenD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../loaders/string_helper.h"
#include "../coop/popup.h"
#include "../hud/animation_system.h"
#include "../hud/button.h"
#include "../hud/colour.h"
#include "../hud/font.h"
#include "../hud/game_screen.h"
#include "../hud/input.h"
#include "../hud/math_helper.h"
#include "../hud/sprite.h"
#include "../hud/systems.h"
#include "../hud/text_object.h"

extern const CColour kColourWhite;                 // 0xb85208, name is a guess

void PlaySound(int id);                            // 0x433794

namespace PARTICLES {
class CParticle;
class CParticleModifier {
public:
  virtual ~CParticleModifier() {}
  virtual void Update(const double &dt, CParticle *particle) {}
  virtual void OnCreate(CParticle *particle) {}
  virtual void OnReuse(CParticle *particle) {}
  virtual void Unknown5() {}
};
class CFadeWithGrav : public CParticleModifier {
public:
  virtual void Update(const double &dt, CParticle *particle);  // 0x8211e4
  Vec2 gravity;                                    // +0x8
};
}

// The emitter as far as this screen sets it up; the rest is in src/proj/particles.h, whose headers can't be mixed with these.
class CParticleEmitter {
public:
  CParticleEmitter(const Vec2 &at, SSpriteInfo *info, struct SCompoundSprite *def);  // 0x81fc08
  void Update(const double &dt);                   // 0x81ff28
  __attribute__((always_inline)) void Add(PARTICLES::CParticleModifier *m) { modifiers.push_back(m); }
  void Stop() {
    isOn = false;
    duration = 0;
  }
  void Start() {
    duration = 0;
    isOn = true;
  }
  void SetDirection(const float &angle, const float &spread) {
    direction = ToRadians(angle);
    directionSpread = ToRadians(spread);
    hasDirection = true;
  }

  char pad0[0x10];
  bool isOn;                                       // +0x10
  float duration;                                  // +0x14
  char pad18[0x14];
  unsigned count;                                  // +0x2c
  char pad30[0x10];
  std::vector<PARTICLES::CParticleModifier *> modifiers;  // +0x40
  char pad58[0x18];
  Vec2 life;                                       // +0x70, value and spread
  Vec2 speed;                                      // +0x78, value and spread
  char pad80[0x38];
  float direction, directionSpread;                // +0xb8
  char padc0[0x10];
  bool hasDirection;                               // +0xd0
  char padd1[0x17];
  CBasePositionableObject *parent;                 // +0xe8
  char padf0[8];
};

// The sign with the name, the same as on the towers' buildings (src/screen/track_selection.h).
class CBuildingName : public CTextObject {
public:
  CBuildingName(boost::shared_ptr<CFont> font, class CTransitions *transitions, float unknown);  // 0x4cd734
  virtual ~CBuildingName();
  void HideLetters();                              // 0x4cd9ec, scales them to 0; name is a guess
  void Show();                                     // 0x4ce044
  void SetName(const std::string &name);           // 0x4ce2ac
  void FadeIn();                                   // 0x4ce57c
  char pad1a8[0x208 - sizeof(CTextObject)];
};

struct STowerUnlockData : public IScreenData {
  unsigned long tower;                             // +0x8, the type's flag
  int unknown10;
  unsigned level;                                  // +0x14, 3 and above: the fourth tier
};

class CTowerUnlockScreen : public CPopupScreenBase {
public:
  CTowerUnlockScreen(CGameSystemPointers *systems);  // 0x5f56ec
  virtual void LoadAssets();                       // 0x5f5788
  virtual void Init(IScreenData *data);            // 0x5f5958
  virtual void Uninit();                           // 0x5f6974
  virtual void Update(const float &dt);            // 0x5f6a14
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnBack();
  virtual void SetState(int state);                // 0x5f6a64
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  std::string GetAvatarName(unsigned long type);   // 0x5f6840, name is a guess

private:
  CBasePositionableObject *holder;                 // +0x400
  CBuildingName *name;                             // +0x408
  CParticleEmitter *emitter;                       // +0x410
  PARTICLES::CFadeWithGrav *gravity;               // +0x418
};

CTowerUnlockScreen::CTowerUnlockScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("TowerUnlockScreen", systems), holder(0), name(0), emitter(0), gravity(0) {
  flags |= STOPS_INPUT;
}

void CTowerUnlockScreen::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::eAssetType(0), "upgrades_popup");
  StartUsingAsset(CAssetBag::eAssetType(0), "InGame");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_24");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_20");
}

void CTowerUnlockScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  STowerUnlockData *unlock = static_cast<STowerUnlockData *>(data);
  boost::shared_ptr<CFont> font30 = fonts->GetFont("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> font24 = fonts->GetFont("oetztype_24");
  boost::shared_ptr<CFont> font20 = fonts->GetFont("oetztype_20");
  unknown1fd = true;
  unknown1fe = true;
  unsigned long type = systems->towerFactory->GetInfoByType(unlock->tower)->tower->type;
  // ASSUMPTION: the original has a local with an empty destructor here (the calls from here on get their own
  // landing pad). Its type is not known.
  struct SEmptyScope {
    ~SEmptyScope() {}
  } scope;
  name = new CBuildingName(font30, transitions, 0);
  name->SetName(loc->GetText(0x156, 0));
  name->MoveTo(Vec2(0, -(CScreen::Instance()->height / 2) + CScreen::Instance()->height / 10));
  name->HideLetters();
  name->SetColour(kColourGreen, 0);
  AddRow(name, 0);
  AddCloseButton(0, "Close");
  std::string folder = "Assets/JSON/UILayout/";
  holder = new CBasePositionableObject;
  holder->MoveTo(Vec2(0, 30));
  AddRow(holder, 0);
  CBasePositionableObject *flareHolder = new CBasePositionableObject;
  flareHolder->SetParent(holder);
  flareHolder->SetY(-34);
  CCompoundSprite *flare = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "spinning_flare.json", true), 0);
  flare->SetParent(flareHolder);
  flare->timeline->Loop(false);
  CBasePositionableObject *textHolder = new CBasePositionableObject;
  textHolder->SetParent(holder);
  textHolder->MoveTo(0, -120);
  CTextObject *title = 0;
  SetupFontObject(&title, textHolder, font30, Vec2(0, 0), 0, 0,
                  StringHelper::Format(loc->GetText(0x1a0, 0), systems->profile->level), kColourWhite);
  CBasePositionableObject *sparks = new CBasePositionableObject;
  sparks->SetParent(flareHolder);
  SSpriteInfo *sparkle = systems->textures->GetSpriteInfoPtr("shared_sheet", "sparkle_shared");
  if (sparkle) {
    gravity = new PARTICLES::CFadeWithGrav;
    emitter = new CParticleEmitter(Vec2(0, 0), sparkle, 0);
    emitter->count = 3;
    emitter->SetDirection(-90, 360);
    emitter->life = Vec2(0.8f, 0.3f);
    emitter->speed = Vec2(75, 20);
    emitter->Add(gravity);
    emitter->parent = sparks;
    emitter->Stop();
  }
  {
    std::string sheet = "upgrades_popup";
    std::string avatar = GetAvatarName(type);
    CSprite *icon = new CSprite(0, 0, textures->GetSpriteInfoPtr(sheet, avatar), false);
    icon->SetAnchors(0, 0);
    icon->SetParent(flareHolder);
  }
  std::string heading = "";
  std::string text;
  if (unlock->level >= 3) {
    text = loc->GetText(0x159, 0);
  } else {
    text = systems->towerFactory->GetDescription(unlock->tower);
    heading = systems->towerFactory->GetFile(unlock->tower);
  }
  CTextObject *description = 0;
  SetupFontObject(&description, holder, font20, Vec2(0, 80), 0, 3, text, CColour(255, 255, 255, 255));
  description->SetWrapWidth(CScreen::Instance()->width * 0.7f, true);
  CTextObject *towerName = 0;
  SetupFontObject(&towerName, holder, font24, Vec2(0, 65), 0, 4, heading, kColourWhite);
  towerName->SetWrapWidth(CScreen::Instance()->width * 0.7f, true);
  if (unlock->level >= 3)
    systems->profile->UnlockLevel4(unlock->tower);
  else
    systems->profile->UnlockTower(unlock->tower);
  systems->profile->Save(files, true, true);
  input->Reset();
}

std::string CTowerUnlockScreen::GetAvatarName(unsigned long type) {
  return systems->towerFactory->Name(0, type) + "_avatar";
}

void CTowerUnlockScreen::Uninit() {
  CPopupScreenBase::Uninit();
  if (gravity) {
    delete gravity;
    gravity = 0;
  }
  CGameScreen *game = static_cast<CGameScreen *>(screens->Find("GameScreen"));
  if (game) game->Resume();
}

void CTowerUnlockScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  name->Update(dt);
  if (emitter) emitter->Update(dt);
}

void CTowerUnlockScreen::SetState(int state) {
  CPopupScreenBase::SetState(state);
  if (state == 1) {
    PlaySound(10);
    name->Show();
    name->FadeIn();
    if (emitter) {
      emitter->Start();
      emitter->Update(0.4f);
    }
  }
}

void CTowerUnlockScreen::Draw() { CPopupScreenBase::Draw(); }

void CTowerUnlockScreen::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CTowerUnlockScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) ClosePopup();
}

void CTowerUnlockScreen::OnBack() {
  if (popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}
