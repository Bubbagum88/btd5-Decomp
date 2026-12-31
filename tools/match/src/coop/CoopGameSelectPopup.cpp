// The first menu of a co-op game: quick match, medals, private match, join. The class names are in the binary, member names
// are ours.
// MATCH 0x621c08 _GLOBAL__sub_I_CoopGameSelectPopup.cpp
// MATCH 0x622294 _ZN20CCoopGameSelectPopupC2EP19CGameSystemPointers
// MATCH 0x622334 _ZN20CCoopGameSelectPopupD2Ev
// MATCH 0x6223b8 _ZThn392_N20CCoopGameSelectPopupD1Ev
// MATCH 0x62243c _ZN20CCoopGameSelectPopupD0Ev
// MATCH 0x6224c8 _ZThn392_N20CCoopGameSelectPopupD0Ev
// MATCH 0x622554 _ZN20CCoopGameSelectPopup4InitEP11IScreenData
// MATCH 0x622fc4 _ZN20CCoopGameSelectPopup6UninitEv
// MATCH 0x622fc8 _ZN20CCoopGameSelectPopup6UpdateERKf
// MATCH 0x622fcc _ZN20CCoopGameSelectPopup11UpdateInputERKf
// MATCH 0x622fdc _ZN20CCoopGameSelectPopup4DrawEv
// MATCH 0x622fe0 _ZN20CCoopGameSelectPopup4ShowEv
// MATCH 0x622fe4 _ZN20CCoopGameSelectPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x623584 _ZN20CCoopGameSelectPopup16ShowNotConnectedEi
// MATCH 0x623710 _ZN20CCoopGameSelectPopup14OpenQuickMatchEi
// MATCH 0x6237b0 _ZN20CCoopGameSelectPopup13OpenTrackListEi
// MATCH 0x62384c _ZN20CCoopGameSelectPopup12OpenJoinGameEi
// MATCH 0x6238e8 _ZThn392_N20CCoopGameSelectPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6238f0 _ZN20CCoopGameSelectPopup6OnBackEv
// MATCH 0x62392c _ZN20CCoopGameSelectPopup13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x623938 _ZN20SCoopTrackSelectDataD0Ev
// MATCH 0x62393c _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv20CCoopGameSelectPopupiEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x6239ec _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv20CCoopGameSelectPopupiEEEEviE6invokeERNS1_15function_bufferEi
// MATCH 0x609a50 _ZN16SAlertScreenDataD2Ev
// MATCH 0x60a0c8 _ZN16SAlertScreenDataD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include <functional>
#include "../hud/font.h"
#include "../hud/math_helper.h"
#include "alert_screen.h"
#include "new_sash_notification.h"
#include "popup.h"
#include "transition_screen.h"

struct SCoopTrackSelectData : public IScreenData {
  SCoopTrackSelectData() : unknown8(false) {}
  bool unknown8;
};

class CCoopGameSelectPopup : public CPopupScreenBase {
public:
  CCoopGameSelectPopup(CGameSystemPointers *systems);
  virtual ~CCoopGameSelectPopup() {}
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  void ShowNotConnected(int);
  void OpenQuickMatch(int);
  void OpenTrackList(int);
  void OpenJoinGame(int);

  boost::shared_ptr<CFont> menuFont;               // +0x400
};

CCoopGameSelectPopup::CCoopGameSelectPopup(CGameSystemPointers *systems) : CPopupScreenBase("CoopGameSelectScreen", systems) {
  flags |= STOPS_INPUT;
}

void CCoopGameSelectPopup::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  menuFont = fonts->GetFont("main_menu_font");
  StartUsingAsset(CAssetBag::FONT, "main_menu_font");
  layout.columns = 2;
  layout.at = Vec2(0, 0);
  layout.cell = Vec2(165, 105);
  style.sheet = "newshared";
  style.unknown60 = 3;
  style.textAt = Vec2(0, 35);
  style.unknown14 = Vec2(0, 0);
  unknown1fc = true;
  unknown1fd = true;
  SetTitle(systems->loc->GetText(424, 0));
  AddCloseButton(1, "");
  CreateButton("QuickMatch", "newshared_button", "quick_match_icon_shared", systems->loc->GetText(425, 0), Vec2(0, 0));
  CreateButton("Medals", "newshared_button", "medals_icon_shared", systems->loc->GetText(426, 0), Vec2(0, 0));
  CMainButton *privateMatch =
      CreateButton("PrivateMatch", "newshared_button", "private_match_icon_shared", systems->loc->GetText(427, 0), Vec2(0, 0));
  CreateButton("JoinMatch", "newshared_button", "join_private_icon_shared", systems->loc->GetText(428, 0), Vec2(0, 0));
  int count = CountNewTracks("coop_tracklist.json", "_coop");
  if (count != 0) {
    CNewSashNotification *sash = new CNewSashNotification(textures, menuFont, count);
    sash->MoveTo(RoundToInteger(Vec2(25, -25)));
    sash->SetScale(0.65f, 0.65f);
    sash->ShowAfter(1);
    privateMatch->AddChild(sash);
  }
  Layout();
}

void CCoopGameSelectPopup::Uninit() { CPopupScreenBase::Uninit(); }

void CCoopGameSelectPopup::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CCoopGameSelectPopup::UpdateInput(const float &dt) {
  if (closing) return;
  CPopupScreenBase::UpdateInput(dt);
}

void CCoopGameSelectPopup::Draw() { CPopupScreenBase::Draw(); }

void CCoopGameSelectPopup::Show() { CPopupScreenBase::Show(); }

void CCoopGameSelectPopup::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "QuickMatch") {
    if (deviceInfo->GetConnection() == 0)
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopGameSelectPopup::ShowNotConnected), this));
    else
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopGameSelectPopup::OpenQuickMatch), this));
  } else if (button->name == "Medals") {
    HideAllButtons(std::bind1st(std::mem_fun(&CCoopGameSelectPopup::OpenTrackList), this));
  } else if (button->name == "JoinMatch" || button->name == "PrivateMatch") {
    if (deviceInfo->GetConnection() == 0) {
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopGameSelectPopup::ShowNotConnected), this));
    } else if (button->name == "JoinMatch") {
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopGameSelectPopup::OpenJoinGame), this));
    } else if (button->name == "PrivateMatch") {
      STransitionScreenData data;
      data.screen = CreateScreen("TrackSelectionScreen", CScreen::Instance()->device, systems);
      data.data = new SCoopTrackSelectData;
      screens->Add(new CTransitionScreen(systems), &data, 5, 0);
      HidePopup();
      AfterTransition();
    }
  } else if (button == closeButton) {
    input->Reset();
    ClosePopup();
  }
}

void CCoopGameSelectPopup::ShowNotConnected(int) {
  SAlertScreenData data;
  data.text = systems->loc->GetText(442, 0);
  data.title = systems->loc->GetText(429, 0);
  Add(CreateScreen("AlertScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CCoopGameSelectPopup::OpenQuickMatch(int) {
  Add(CreateScreen("CoopQuickMatchScreen", CScreen::Instance()->device, systems), 0, -1, 0);
}

void CCoopGameSelectPopup::OpenTrackList(int) {
  Add(CreateScreen("TrackListPopup", CScreen::Instance()->device, systems), 0, -1, 0);
}

void CCoopGameSelectPopup::OpenJoinGame(int) {
  Add(CreateScreen("CoopJoinGameScreen", CScreen::Instance()->device, systems), 0, -1, 0);
}

void CCoopGameSelectPopup::OnBack() {
  CPopupScreenBase::OnBack();
  if (popupState == 2 && children.empty()) {
    input->Reset();
    ClosePopup();
  }
}

void CCoopGameSelectPopup::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}
