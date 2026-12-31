// CLanguageScreen: the list of languages. CLanguageScreen, CLanguageScrollerItem and CDynamicScrollerDelegate are in the
// binary, the other names are ours.
// MATCH 0x675640 _GLOBAL__sub_I_LanguageScreen.cpp
// MATCH 0x675ccc _Z11GetFlagNameRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x676a0c _ZN15CLanguageScreenC2EP19CGameSystemPointers
// MATCH 0x676ac0 _ZN15CLanguageScreenD2Ev
// MATCH 0x676afc _ZThn392_N15CLanguageScreenD1Ev
// MATCH 0x676b3c _ZN15CLanguageScreenD0Ev
// MATCH 0x676b80 _ZThn392_N15CLanguageScreenD0Ev
// MATCH 0x676bc8 _ZN15CLanguageScreen6OnBackEv
// MATCH 0x676c14 _ZN15CLanguageScreen4DrawEv
// MATCH 0x676c18 _ZN15CLanguageScreen5CloseEv
// MATCH 0x676c1c _ZN15CLanguageScreen4InitEP11IScreenData
// MATCH 0x6775e0 _ZN15CLanguageScreen11UpdateInputERKf
// MATCH 0x677628 _ZN15CLanguageScreen6UpdateERKf
// MATCH 0x677658 _ZN15CLanguageScreen4ShowEv
// MATCH 0x67765c _ZN15CLanguageScreen6UninitEv
// MATCH 0x6776a4 _ZN15CLanguageScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x677978 _ZThn392_N15CLanguageScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x677980 _ZN15CLanguageScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x677984 _ZThn1024_N15CLanguageScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x677988 _ZN15CLanguageScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x67798c _ZThn1024_N15CLanguageScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x677990 _ZN15CLanguageScreen11OnDoubleTapEP16CDynamicScrolleri
// MATCH 0x677994 _ZThn1024_N15CLanguageScreen11OnDoubleTapEP16CDynamicScrolleri
// MATCH 0x677998 _ZN15CLanguageScreen9OnDragOutEP16CDynamicScrolleri
// MATCH 0x67799c _ZThn1024_N15CLanguageScreen9OnDragOutEP16CDynamicScrolleri
// MATCH 0x6779a0 _ZN15CLanguageScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6779a4 _ZThn1024_N15CLanguageScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6779a8 _ZN21CLanguageScrollerItemD0Ev
// MATCH 0x6779c0 _ZN21CLanguageScrollerItem4DrawEb
// MATCH 0x677a28 _ZN21CLanguageScrollerItem6UpdateERKf
// MATCH 0x677a2c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSJ_IJEEEEEENS_4pairINS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEbEERKT_DpOT0_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../coop/popup.h"
#include "../hud/button.h"
#include "../hud/dynamic_scroller.h"
#include "../hud/font.h"
#include "../hud/renderable.h"
#include "../hud/text_object.h"
#include "../hud/systems.h"
#include "menu_systems.h"
#include "transition_screen.h"

// Only its first member is needed here.
struct SLanguage {
  std::string code;
};

// The sprite of a language's flag in the sheet "languages_selection".
std::string GetFlagName(const std::string &code) {
  std::map<std::string, std::string> flags;
  flags["ar"] = "language_arabic";
  flags["zh_hans"] = "language_chinese_simplified";
  flags["zh_hant"] = "language_chinese_traditional";
  flags["da"] = "language_danish";
  flags["en"] = "language_english";
  flags["fi"] = "language_finnish";
  flags["fr"] = "language_french";
  flags["de"] = "language_german";
  flags["it"] = "language_italian";
  flags["ja"] = "language_japanese";
  flags["ko"] = "language_korean";
  flags["no"] = "language_norwegian";
  flags["pt-br"] = "language_brazilian_portuguese";
  flags["ru"] = "language_russian";
  flags["es"] = "language_spanish";
  flags["sv"] = "language_swedish";
  flags["tr"] = "language_turkish";
  return flags[code];
}

// An entry of the list: draws its button only inside the list.
class CLanguageScrollerItem : public CBaseScrollerItem {
public:
  virtual void Draw(bool withChildren) {           // 0x6779c0
    Vec3 at = parent->GetTotalPosition();
    Vec2 size = parent->GetScaledSize();
    SetScissor(at.x - size.x * 0.5f, at.y - size.y * 0.5f, size.x, size.y);
    CBasePositionableObject::Draw(withChildren);
    ClearScissor();
  }
  virtual void Update(const float &dt) {}          // 0x677a28
};

class CLanguageScreen : public CPopupScreenBase, public CDynamicScrollerDelegate {
public:
  CLanguageScreen(CGameSystemPointers *systems);   // 0x676a0c
  virtual ~CLanguageScreen();                      // 0x676ac0
  virtual void Init(IScreenData *data);            // 0x676c1c
  virtual void Uninit();                           // 0x67765c
  virtual void Show();                             // 0x677658
  virtual void Close();                            // 0x676c18
  virtual void OnBack();                           // 0x676bc8
  virtual void Update(const float &dt);            // 0x677628
  virtual void UpdateInput(const float &dt);       // 0x6775e0
  virtual void Draw();                             // 0x676c14
  virtual void OnMiddle(CDynamicScroller *scroller, int item) {}
  virtual void OnTap(CDynamicScroller *scroller, int item) {}
  virtual void OnDoubleTap(CDynamicScroller *scroller, int item) {}
  virtual void OnDragOut(CDynamicScroller *scroller, int item) {}
  virtual void OnTouch(CDynamicScroller *scroller, int item) {}
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6776a4

private:
  bool changed;                                    // +0x408, the fonts are set again when it closes
  std::map<std::string, std::string> languages;    // +0x410, by code
  CDynamicScroller *scroller;                      // +0x428
};

CLanguageScreen::CLanguageScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("LanguageScreen", systems), changed(false), scroller(0) {
  flags |= STOPS_INPUT;
}

CLanguageScreen::~CLanguageScreen() {}

void CLanguageScreen::OnBack() {
  if (popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CLanguageScreen::Draw() { CPopupScreenBase::Draw(); }

void CLanguageScreen::Close() { CBaseScreen::Close(); }

void CLanguageScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(0), "languages_selection");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_44");
  unknown1fc = true;
  unknown1fd = true;
  layout.columns = 3;
  layout.cell = Vec2(150, 50);
  layout.at = Vec2(0, 30);
  style.sheet = "newshared";
  style.iconSheet = "languages_selection";
  style.textAt = Vec2(20, 0);
  style.colour = kColourButton;
  style.font = font;
  CTextObject *title = SetTitle(0xba);
  AddCloseButton(0, "LanguageClose");
  scroller = new CDynamicScroller(
      this, Vec2(0, 0), RoundToInteger(Vec2(CScreen::Instance()->width, (CScreen::Instance()->height / 2 - title->GetY()) * 0.8f)));
  scroller->snaps = false;
  scroller->SetDirection(Vec2(0, scroller->GetScaledHeight() / 5.5f));
  Vec2 margin(-2.25f, 0.5f);
  scroller->SetLimit(CDynamicScroller::LIMIT_ITEMS, margin);
  scroller->wheelPicksItem = true;
  scroller->AddDelegate(this);
  layout.at.y = title->GetY() + scroller->halfSize.y + 30;
  languages = loc->GetLanguages();
  int current = 0;
  int i = 0;
  for (std::map<std::string, std::string>::iterator it = languages.begin(); it != languages.end(); ++it, i++) {
    CMainButton *button = new CMainButton(input, this, it->first, "", textures->GetSpriteInfoPtr(style.sheet, "newshared_button_wide"),
                                          textures->GetSpriteInfoPtr(style.iconSheet, GetFlagName(it->first)), style);
    CLanguageScrollerItem *item = new CLanguageScrollerItem;
    scroller->Add(item);
    button->SetParent(item);
    if (loc->language->code == it->first) current = i;
  }
  scroller->ScrollTo(-current);
  scroller->Place();
  scroller->UpdateMatrix(false);
  AddRow(scroller, unknown228);
  Layout();
}

void CLanguageScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (popupState == 2) scroller->UpdateInput(dt);
}

void CLanguageScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  scroller->Update(dt);
}

void CLanguageScreen::Show() { CPopupScreenBase::Show(); }

void CLanguageScreen::Uninit() {
  CPopupScreenBase::Uninit();
  if (changed) fonts->SetFonts(loc->GetFonts(0));
}

void CLanguageScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) {
    ClosePopup();
    return;
  }
  for (std::map<std::string, std::string>::iterator it = languages.begin(); it != languages.end(); ++it) {
    if (button->name == it->first.c_str()) {
      const std::string &old = loc->language->code;
      if (old != "en") loc->UnloadLanguage(old, true);
      loc->LoadLanguage(it->first, true);
      loc->SetLanguage(it->first, true);
      changed = true;
      AfterTransition();
      systems->profile->SetLanguage(it->first);
      systems->profile->Save(files, true, true);
      STransitionScreenData data;
      data.screen = CreateScreen("MainMenuScreen", CScreen::Instance()->device, systems);
      screens->Add(new CTransitionScreen(systems), &data, 5, 0);
    }
  }
}
