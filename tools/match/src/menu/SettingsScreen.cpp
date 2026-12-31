// The settings: music, sounds, cloud save, control scheme, language and the version. The class name and the texts are in the
// binary, the other names are ours. The class name C_GameMusicManager is a guess too.
// MATCH 0x6b1c04 _GLOBAL__sub_I_SettingsScreen.cpp
// MATCH 0x6b278c _ZN15CSettingsScreenC2EP19CGameSystemPointers
// MATCH 0x6b2838 _ZN5boost6detail18sp_counted_impl_pdIPNS_2io18basic_altstringbufIcNSt6__ndk111char_traitsIcEENS4_9allocatorIcEEEENS2_22basic_oaltstringstreamIcS6_S8_E5No_OpEED0Ev
// MATCH 0x6b283c _ZThn392_N15CSettingsScreenD1Ev
// MATCH 0x6b2844 _ZN15CSettingsScreenD0Ev
// MATCH 0x6b285c _ZThn392_N15CSettingsScreenD0Ev
// MATCH 0x6b2878 _ZN15CSettingsScreen4DrawEv
// MATCH 0x6b287c _ZN15CSettingsScreen5CloseEv
// MATCH 0x6b2900 _ZN15CSettingsScreen10LoadAssetsEv
// MATCH 0x6b29d8 _ZN15CSettingsScreen4InitEP11IScreenData
// MATCH 0x6b4234 _ZN12StringHelper6FormatIJPKcccEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
// MATCH 0x6b4478 _ZN15CSettingsScreen11UpdateInputERKf
// MATCH 0x6b44d0 _ZN15CSettingsScreen6UpdateERKf
// MATCH 0x6b46c8 _ZN15CSettingsScreen4ShowEv
// MATCH 0x6b474c _ZN15CSettingsScreen6UninitEv
// MATCH 0x6b4750 _ZN15CSettingsScreen6OnBackEv
// MATCH 0x6b47a8 _ZN15CSettingsScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6b4c1c _ZN15CSettingsScreen12ShowSaveDataEi
// MATCH 0x6b4cb8 _ZN15CSettingsScreen13ShowLanguagesEi
// MATCH 0x6b4d94 _ZThn392_N15CSettingsScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6b4d9c _ZN15CSettingsScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6b4da8 _ZN19SLanguageScreenDataD0Ev
// MATCH 0x6b4dac _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv15CSettingsScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x6b4e5c _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv15CSettingsScreeniEEEEviE6invokeERNS1_15function_bufferEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include <functional>
#include "../bloon/string_helper.h"
#include "../coop/popup.h"
#include "../hud/font.h"
#include "menu_systems.h"

struct SLanguageScreenData : public IScreenData {
  SLanguageScreenData(Vec2 a) : at(a) {}
  Vec2 at;                                         // where the button is on the screen
};

std::string GetStoreName();                        // 0x8b4710, "gplay"
std::string GetBuildSuffix();                      // 0x8b4730, empty
std::string GetLanguageSprite(const SLanguage *language);  // 0x675ccc

class CSettingsScreen : public CPopupScreenBase {
public:
  CSettingsScreen(CGameSystemPointers *systems);
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void Close();
  virtual void OnBack();
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  void ShowSaveData(int);
  void ShowLanguages(int);

  bool isWindowed;                                 // +0x400, of the picture on the button
  CToggleButton *music, *sounds;                   // +0x408
  CMainButton *cloud;                              // +0x418
  CMainButton *windowButton;                       // +0x420, never made on Android
  CToggleButton *everyplay;                        // +0x428
  CSpriteButton *control;                          // +0x430
  CTextObject *controlText;                        // +0x438
  CMainButton *language;                           // +0x440
  CBasePositionableObject *languageRow, *controlRow;  // +0x448
};

CSettingsScreen::CSettingsScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("SettingsScreen", systems), isWindowed(false), music(0), sounds(0), cloud(0), windowButton(0), everyplay(0),
      control(0), controlText(0), language(0), languageRow(0), controlRow(0) {
  flags |= STOPS_INPUT;
}

void CSettingsScreen::Draw() { CPopupScreenBase::Draw(); }

void CSettingsScreen::Close() {
  CPopupScreenBase::Close();
  static_cast<CMenuUnderPopup *>(screens->FindFromSelf("MainMenuScreen"))->OnPopupClosed();
}

void CSettingsScreen::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::TEXTURE, "languages_selection");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30");
}

void CSettingsScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30");
  unknown1fc = true;
  unknown1fd = true;
  layout.columns = 5;
  layout.at = Vec2(0, -64);
  layout.cell = Vec2(85, 0);
  style.sheet = "newshared";
  style.iconSheet = "shared_sheet";
  CTextObject *title = SetTitle(181);
  AddCloseButton(0, "");
  music = new CToggleButton(input, this, "Audio", textures->GetSpriteInfoPtr("newshared", "newshared_button"),
                            textures->GetSpriteInfoPtr("shared_sheet", "music"),
                            textures->GetSpriteInfoPtr("shared_sheet", "stroke"), true, Vec2(0, 0), Vec2(0, 0));
  music->SetOn(C_GameMusicManager::Instance()->IsOn());
  AddRow(music, unknown228);
  sounds = new CToggleButton(input, this, "SFX", textures->GetSpriteInfoPtr("newshared", "newshared_button"),
                             textures->GetSpriteInfoPtr("shared_sheet", "sound"),
                             textures->GetSpriteInfoPtr("shared_sheet", "stroke"), true, Vec2(0, 0), Vec2(0, 0));
  sounds->SetOn(C_GameSFXManager::Instance()->IsOn());
  AddRow(sounds, unknown228);
  cloud = CreateButton("Cloud", "newshared_button", "cloud", "", Vec2(0, 0));
  if (systems->recorder->IsAvailable()) {
    everyplay = new CToggleButton(input, this, "Everyplay", textures->GetSpriteInfoPtr("newshared", "newshared_button"),
                                  textures->GetSpriteInfoPtr("shared_sheet", "camera_icon"),
                                  textures->GetSpriteInfoPtr("shared_sheet", "stroke"), true, Vec2(0, 0), Vec2(0, 0));
    AddRow(everyplay, unknown228);
  }

  controlRow = new CBasePositionableObject;
  controlRow->MoveTo(RoundToInteger(Vec2(0, layout.at.y + 50)));
  control = new CSpriteButton(input, "Control", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_button_wider"), true);
  control->AddDelegate(SButtonDelegate(15, SButtonEvent::CLICKED, this));
  control->MoveTo(Vec2(0, 33));
  control->SetParent(controlRow);
  CTextObject *controlTitle = new CTextObject(Vec2(0, 0), font, systems->loc->GetText(183, 0));
  controlTitle->SetColour(kColourPlayer, 0);
  controlTitle->SetParent(controlRow);
  AddOnTop(controlRow, content, true, true);
  int scheme = systems->profile->GetInputMode();
  unsigned text = scheme == 1 ? 185 : scheme == 2 ? 3173 : 184;
  controlText = new CTextObject(Vec2(0, 0), font, loc->GetText(text, 0));
  controlText->MoveTo(RoundToInteger(Vec2(0, -2)));
  controlText->SetParent(control);

  languageRow = new CBasePositionableObject;
  languageRow->MoveTo(0, layout.at.y + 115);
  language = new CMainButton(input, this, "Language", "", textures->GetSpriteInfoPtr("newshared", "newshared_button_wider"),
                             textures->GetSpriteInfoPtr("languages_selection", GetLanguageSprite(loc->language)), style);
  language->MoveTo(0, 33);
  language->SetParent(languageRow);
  CTextObject *languageTitle = new CTextObject(Vec2(0, 0), font, systems->loc->GetText(186, 0));
  languageTitle->SetColour(kColourPlayer, 0);
  languageTitle->SetParent(languageRow);
  AddOnTop(languageRow, content, true, true);

  std::string version = StringHelper::Format<const char *, char, char>("%s %c%c", deviceInfo->GetVersion().c_str(),
                                                                       GetStoreName().c_str()[0], GetBuildSuffix().c_str()[0]);
  std::string versionLine = StringHelper::Format<const char *>(systems->loc->GetText(187, 0).c_str(), version.c_str()).c_str();
  versionLine += StringHelper::Format<const char *>(" (%s)", "22593");
  CTextObject *versionText = new CTextObject(Vec2(-35, 130), font, versionLine);
  versionText->SetAnchors(1, 0);
  versionText->SetWrapWidth(0, true);
  versionText->SetParent(content);
  AddOnTop(versionText, 0, true, true);
  CSprite *copyright = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "copyright"), false);
  copyright->SetParent(content);
  copyright->MoveTo(Vec2(-60, 130));
  AddOnTop(copyright, 0, true, true);
  Layout();
}

void CSettingsScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (language) {
    static_cast<CSprite *>(language)->Update(dt);
    language->UpdateTouches(dt);
  }
}

void CSettingsScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (windowButton) {
    bool full = deviceInfo->isFullScreen;
    if (isWindowed != !full) {
      isWindowed = !full;
      std::string icon = full ? "full_screen_icon_shared" : "windowed_icon_shared";
      windowButton->SetIcon(textures->GetSpriteInfoPtr("shared_sheet", icon));
    }
  }
  if (cloud) {
    if (systems->cloudSave->IsUsable()) {
      cloud->SetAllColours(kColourButton, ALL_CORNERS);
      if (cloud->IsDisabled()) cloud->SetDisabled(false);
    } else {
      cloud->SetAllColours(kColourOff, ALL_CORNERS);
      cloud->SetDisabled(true);
    }
  }
  if (everyplay) everyplay->SetOn(systems->recorder->IsAvailable());
}

void CSettingsScreen::Show() {
  CPopupScreenBase::Show();
  static_cast<CMenuUnderPopup *>(screens->FindFromSelf("MainMenuScreen"))->OnPopupOpened();
}

void CSettingsScreen::Uninit() { CPopupScreenBase::Uninit(); }

void CSettingsScreen::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CSettingsScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "Audio") {
    bool on = !C_GameMusicManager::Instance()->IsOn();
    music->SetOn(on);
    C_GameMusicManager::Instance()->SetOn(on);
  } else if (button->name == "SFX") {
    bool on = !C_GameSFXManager::Instance()->IsOn();
    sounds->SetOn(on);
    C_GameSFXManager::Instance()->SetOn(on);
  } else if (button->name == "Cloud" && systems->cloudSave->IsUsable()) {
    HideAllButtons(std::bind1st(std::mem_fun(&CSettingsScreen::ShowSaveData), this));
  } else if (button->name == "Control") {
    systems->profile->GetInputMode();
    int scheme = systems->profile->ToggleInputMode();
    systems->profile->Save(files, true, true);
    unsigned text = scheme == 1 ? 185 : scheme == 2 ? 3173 : 184;
    controlText->SetText(loc->GetText(text, 0));
  } else if (button->name == "Language") {
    HideAllButtons(std::bind1st(std::mem_fun(&CSettingsScreen::ShowLanguages), this));
  } else if (button == closeButton) {
    ClosePopup();
    input->Reset();
  } else if (button->name == "Everyplay") {
    systems->recorder->SetAvailable(!systems->recorder->IsAvailable());
    CPlayerProfile *profile = systems->profile;
    profile->everyplayOn = systems->recorder->IsAvailable();
  }
}

void CSettingsScreen::ShowSaveData(int) { Add(CreateScreen("SaveDataScreen", CScreen::Instance()->device, systems), 0, -1, 0); }

void CSettingsScreen::ShowLanguages(int) {
  SLanguageScreenData *data = new SLanguageScreenData(language->GetScreenPosition());
  Add(CreateScreen("LanguageScreen", CScreen::Instance()->device, systems), data, -1, 0);
}

void CSettingsScreen::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}
