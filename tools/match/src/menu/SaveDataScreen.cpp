// CSaveDataScreen: which of the two saved games to keep, the one in the cloud or the one on the device. The class name is in the
// binary, member and helper names are ours. Fill (0x6ae848) and UpdateButtons (0x6afcac) are not written yet.
// NEAR 0x6ad9e4 _ZN15CSaveDataScreenC2EP19CGameSystemPointers (order of the stores)
// NEAR 0x6aff7c _ZN15CSaveDataScreen11UpdateInputERKf
// NEAR 0x6b02a8 _ZN15CSaveDataScreen6UpdateERKf (the original holds one value less in a register)
// MATCH 0x6ad358 _GLOBAL__sub_I_SaveDataScreen.cpp
// MATCH 0x6adb30 _ZN15CSaveDataScreenD2Ev
// MATCH 0x6adb34 _ZThn392_N15CSaveDataScreenD1Ev
// MATCH 0x6adb3c _ZThn1024_N15CSaveDataScreenD1Ev
// MATCH 0x6adb44 _ZN15CSaveDataScreenD0Ev
// MATCH 0x6adb5c _ZThn392_N15CSaveDataScreenD0Ev
// MATCH 0x6adb78 _ZThn1024_N15CSaveDataScreenD0Ev
// MATCH 0x6adb94 _ZN15CSaveDataScreen4DrawEv
// MATCH 0x6adb98 _ZN15CSaveDataScreen10LoadAssetsEv
// MATCH 0x6adcdc _ZN15CSaveDataScreen4InitEP11IScreenData
// MATCH 0x6b049c _ZN15CSaveDataScreen8TransferEii
// NEAR  0x6b0600 _ZN17ITransitionLoader6DeleteEv
// MATCH 0x6b0604 _ZN15CSaveDataScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6b09d0 _ZN15CSaveDataScreen7ConfirmEi
// MATCH 0x6b0d1c _ZThn392_N15CSaveDataScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6b10ec _ZN15CSaveDataScreen9HasLoadedEv
// MATCH 0x6b10fc _ZThn1024_N15CSaveDataScreen9HasLoadedEv
// MATCH 0x6b110c _ZN15CSaveDataScreen16OnTransitionDoneEv
// MATCH 0x6b1144 _ZThn1024_N15CSaveDataScreen16OnTransitionDoneEv
// MATCH 0x6b1188 _ZN15CSaveDataScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6b11a8 _ZN15CSaveDataScreen6OnBackEv
// MATCH 0x6b1204 _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv15CSaveDataScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x6b12b4 _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv15CSaveDataScreeniEEEEviE6invokeERNS1_15function_bufferEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include <functional>
#include "../coop/popup.h"
#include "../bloon/string_helper.h"
#include "../hud/events.h"
#include "transition_screen.h"

// Saves in a cloud (src/menu/cloud_save.h).
class CCloudSaveSystem {
public:
  virtual ~CCloudSaveSystem();
  virtual void GetFileName();
  virtual void SignIn(void *user);
  virtual void IsAvailable();
  virtual void Synchronise();
  virtual void Upload();
  virtual bool IsBusy();
  virtual void Download();
  bool isSignedIn, isReady;                        // +0x8
  char pada[0x1e];
  bool hasCloudFile;                               // +0x28
  int error;                                       // +0x2c
};
std::string FormatNumber(const std::string &number, const std::string &separator);  // 0x83ceec
// The parts of CPlayServicesInterface used here (src/online/play_services.h).
class CAchievementScoreInterface {
public:
  virtual ~CAchievementScoreInterface() {}
#define V(n) virtual void score##n() = 0;
  V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
  V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42)
  V(43) V(44) V(45) V(46) V(47) V(48) V(49) V(50) V(51) V(52) V(53) V(54)
  virtual bool IsLoggedIn() = 0;                   // slot 55
  V(56) V(57) V(58) V(59)
#undef V
  virtual std::string GetPlayerId() = 0;           // slot 60, name is a guess
};
class CPlayServicesInterface : public CAchievementScoreInterface {
public:
  virtual void play0();
};
class CDailyQuestManager {
public:
  void Load(int kind);                             // 0x4100c0, names are guesses
  void ResetQuests();                              // 0x410d08
};
class CPlayerProfileV1 {
public:
  CPlayerProfileV1();                              // 0x474008
  ~CPlayerProfileV1();                             // 0x474f60
  bool Save(CBaseFileIO *files, bool updateTime, bool updateQuests);  // 0x48ab5c
  bool Load(CBaseFileIO *files, bool reset);       // 0x47db6c
  void LoadFromCloud(bool replace);                // 0x4a521c
  void SaveToCloud();                              // 0x4a5350
  CGameSystemPointers *systems;
  char pad8[0x19f - 8];
  bool unknown19f;
  char pad1a0[0x3d0 - 0x1a0];
  std::string fileName;                            // +0x3d0
  char pad3e8[0x708 - 0x3e8];
};
class CCloudProfileLoadedEvent : public IEvent {};  // name is a guess, vtable 0xb22b98

static inline CPlayerProfileV1 *Profile(CGameSystemPointers *s) { return reinterpret_cast<CPlayerProfileV1 *>(s->profile); }

struct SConfirmationScreenData : public IScreenData {
  SConfirmationScreenData(IButtonDelegate *d, std::string a, std::string b)
      : delegate(d), title(b), text(a), unknown40(0), offset(0, 0), unknown4c(0, 0) {}
  virtual ~SConfirmationScreenData() {}            // 0x59a314
  IButtonDelegate *delegate;
  std::string title, text;                         // +0x10
  int unknown40;
  Vec2 offset, unknown4c;
};

// Name is ours; inlined, the Vec2's lifetime ends inside it.
static inline void Mirror(CSpriteButton *b) { static_cast<CSprite &>(*b).SetScale(Vec2(-1, 1)); }

class CSaveDataScreen : public CPopupScreenBase, public ITransitionLoader {
public:
  enum State { IDLE, UPLOAD, DOWNLOAD, WORKING, WAITING };  // names are guesses

  CSaveDataScreen(CGameSystemPointers *systems);   // 0x6ad9e4
  virtual void LoadAssets();                       // 0x6adb98
  virtual void Init(IScreenData *data);            // 0x6adcdc
  virtual void OnBack();                           // 0x6b11a8
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x6b1188
  virtual void Update(const float &dt);            // 0x6b02a8
  virtual void UpdateInput(const float &dt);       // 0x6aff7c
  virtual void Draw();                             // 0x6adb94
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6b0604
  virtual bool HasLoaded();                        // 0x6b10ec
  virtual void OnTransitionDone();                 // 0x6b110c

  void Fill(int side);                             // 0x6ae848
  void UpdateButtons();                            // 0x6afcac
  void Refresh();                                  // 0x6b0f9c
  void Transfer(int download, int upload);       // 0x6b049c
  void Confirm(int);                               // 0x6b09d0
  void Restore(int which);                         // 0x6b0bb8

  struct SSide {
    SSide() : known(false) {}
    bool known;
    char pad1[0x27];
  };

  int textId, titleId;                             // +0x408, of the question
  CBasePositionableObject *holder;                 // +0x410
  CBasePositionableObject *panels[2];              // +0x418
  Vec2 home[2];                                    // +0x428
  CSpriteButton *buttons[2];                       // +0x438, upload and download, which is which is a guess
  CBasePositionableObject *targets[2];             // +0x448
  CBasePositionableObject *cards[2];               // +0x458, the two that can be dragged
  CTextObject *player;                             // +0x468, the Google player's number
  SSide sides[2];                                  // +0x470
  CSpriteButton *restore[2];                       // +0x4c0
  int action;                                      // +0x4d0, a State that waits for yes
  int restoreChoice;                               // +0x4d4, 2 = none
  int dragging;                                    // +0x4d8, -1 = none
  float timer;                                     // +0x4dc
  int state;                                       // +0x4e0
  bool done;                                       // +0x4e4
};

CSaveDataScreen::CSaveDataScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("SaveDataScreen", systems), holder(0), panels(), buttons(), targets(), cards(), player(0), restore(),
      action(0), restoreChoice(2), dragging(-1), timer(0), state(IDLE), done(false) {
  flags |= STOPS_INPUT;
  CCloudSaveSystem *cloud = systems->cloudSave;
  if (!(cloud->isSignedIn && cloud->isReady && cloud->hasCloudFile && cloud->error == 0)) {
    timer = 0;
    state = WAITING;
    systems->cloudSave->Download();
  }
}

void CSaveDataScreen::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::eAssetType(0), "icloud_popup");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_22_grey_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_30_black_stroke");
}

void CSaveDataScreen::Draw() { CPopupScreenBase::Draw(); }

void CSaveDataScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  unknown1fc = true;
  unknown1fd = true;
  unknown2a0 = textures->GetSpriteInfoPtr("newshared", "newshared_button");
  SSpriteInfo *icon = textures->GetSpriteInfoPtr("shared_sheet", "back_icon_shared");
  const std::string folder = "Assets/JSON/UILayout/";
  panels[0] = new CCompoundSprite(Vec2(), textures->GetCompoundSprite(folder, "wooden_card_icloud.json", true), 0);
  panels[0]->SetX(-120);
  AddOnTop(panels[0], 0, true, 1);
  panels[1] = new CCompoundSprite(Vec2(), textures->GetCompoundSprite(folder, "wooden_card_icloud.json", true), 0);
  panels[1]->SetX(120);
  AddOnTop(panels[1], 0, true, 1);
  holder = new CBasePositionableObject();
  holder->SetY(-10);
  holder->SetParent(content);
  buttons[1] = new CSpriteButton(input, "Upload", Vec2(0, 0), static_cast<SSpriteInfo *>(unknown2a0), true);
  buttons[1]->AddDelegate(SButtonDelegate(15, 8, this));
  buttons[1]->CSprite::AddChild(new CSprite(Vec2(0, 0), icon, false));
  Mirror(buttons[1]);
  static_cast<CSprite *>(buttons[1])->SetY(58);
  static_cast<CSprite *>(buttons[1])->SetParent(holder);
  buttons[0] = new CSpriteButton(input, "Upload", Vec2(0, 0), static_cast<SSpriteInfo *>(unknown2a0), true);
  buttons[0]->AddDelegate(SButtonDelegate(15, 8, this));
  buttons[0]->CSprite::AddChild(new CSprite(Vec2(0, 0), icon, false));
  static_cast<CSprite *>(buttons[0])->SetParent(holder);
  static_cast<CSprite *>(buttons[0])->SetY(-22);
  static_cast<CSprite *>(buttons[0])->SetParent(holder);
  AddOnTop(holder, 0, true, 1);
  SetTitle(346);
  AddCloseButton(0, "");
  CPlayServicesInterface *play = dynamic_cast<CPlayServicesInterface *>(social);
  if (play && play->IsLoggedIn()) {
    boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_22_grey_stroke");
    std::string name = play->GetPlayerId();
    std::string id = name.length() >= 10 ? name.substr(name.length() - 9) : std::string(name.c_str());
    std::string number = FormatNumber(id.c_str(), "-");
    player = new CTextObject(Vec2(0, CScreen::Instance()->height / 2 - 20), font,
                             StringHelper::Format("(%s)", number.c_str()).c_str());
    player->SetParent(holder);
    player->SetColour(CColour(150, 150, 150, 255), 0);
  }
  Fill(0);
  Fill(1);
  UpdateButtons();
}

void CSaveDataScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (!done && dragging == -1 && input->IsTouch(0, 1)) {
    Vec2 touch = input->GetTouchPosition(0, 1);
    for (int i = 0; i < 2; i++) {
      Vec2 by = touch - cards[i]->GetScreenPosition();
      float reach = cards[i]->GetScaledWidth();
      if (by.x * by.x + by.y * by.y < reach * reach) dragging = i;
    }
  }
  if (dragging != -1) {
    if (input->IsTouch(0, 2)) {
      Vec2 touch = input->GetTouchPosition(0, 1);
      cards[dragging]->MoveTo(touch - (cards[dragging]->GetScreenPosition() - cards[dragging]->GetPosition()));
    } else {
      int pressed = -1;
      if (dragging != 0) {
        Vec2 by = cards[dragging]->GetScreenPosition() - targets[0]->GetScreenPosition();
        float reach = cards[0]->GetScaledWidth();
        if (by.x * by.x + by.y * by.y < reach * reach) pressed = 0;
      }
      if (pressed == -1 && dragging != 1) {
        Vec2 by = cards[dragging]->GetScreenPosition() - targets[1]->GetScreenPosition();
        float reach = cards[1]->GetScaledWidth();
        if (by.x * by.x + by.y * by.y < reach * reach) pressed = 1;
      }
      if (pressed != -1) {
        SButtonEvent event;
        OnButton(buttons[pressed], event);
      }
      dragging = -1;
    }
  } else if (state == IDLE) {
    cards[0]->MoveTo(home[0] + (cards[0]->GetPosition() - home[0]) * 0.5f);
    cards[1]->MoveTo(home[1] + (cards[1]->GetPosition() - home[1]) * 0.5f);
  }
}

void CSaveDataScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 2) {
    cards[1]->SetScale(1.0f, 1.0f);
    cards[0]->SetScale(1.0f, 1.0f);
  }
  timer += dt;
  switch (state) {
  case UPLOAD: {
    Vec2 at = cards[0]->GetPosition();
    Vec2 by = (at - targets[1]->GetPosition()) * 0.5f;
    cards[0]->MoveTo(by + targets[1]->GetPosition());
    if (timer > 0.5f) Transfer(0, 1);
    break;
  }
  case WORKING:
  case WAITING:
    if (!systems->cloudSave->IsBusy()) {
      Fill(1);
      timer = 0;
      state = IDLE;
      UpdateButtons();
    }
    break;
  case DOWNLOAD: {
    Vec2 at = cards[1]->GetPosition();
    Vec2 by = (at - targets[0]->GetPosition()) * 0.5f;
    cards[1]->MoveTo(by + targets[0]->GetPosition());
    if (timer > 0.5f) Transfer(1, 0);
    break;
  }
  }
}

void CSaveDataScreen::Transfer(int download, int upload) {
  if (download == 1 && upload == 0) {
    Profile(systems)->LoadFromCloud(true);
    systems->quests->Load(1);
    Refresh();
    timer = 0;
    state = WORKING;
    systems->events->Send(new CCloudProfileLoadedEvent);
  } else if (download == 0 && upload == 1) {
    Profile(systems)->SaveToCloud();
    timer = 0;
    state = WORKING;
  }
  STransitionScreenData data;
  data.loader = this;
  data.unknown2c = true;
  Add(CreateScreen("TransitionScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CSaveDataScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) ClosePopup();
  if (button == buttons[0]) {
    action = DOWNLOAD;
    textId = 0x7c;
    titleId = 0x7d;
    HideAllButtons(std::bind1st(std::mem_fun(&CSaveDataScreen::Confirm), this));
  }
  if (button == buttons[1]) {
    action = UPLOAD;
    textId = 0x7e;
    titleId = 0x7f;
    HideAllButtons(std::bind1st(std::mem_fun(&CSaveDataScreen::Confirm), this));
  }
  if (button == restore[1]) {
    restoreChoice = 1;
    textId = 0x80;
    titleId = 0x81;
    HideAllButtons(std::bind1st(std::mem_fun(&CSaveDataScreen::Confirm), this));
  }
  if (button == restore[0]) {
    restoreChoice = 0;
    textId = 0x82;
    titleId = 0x83;
    HideAllButtons(std::bind1st(std::mem_fun(&CSaveDataScreen::Confirm), this));
  }
  if (button->name == "ConfirmYes") {
    if (action == UPLOAD || action == DOWNLOAD) {
      timer = 0;
      state = action;
      action = IDLE;
    }
    if (restoreChoice <= 1) {
      Restore(restoreChoice);
      restoreChoice = 2;
    }
  } else if (button->name == "ConfirmNo") {
    action = IDLE;
    restoreChoice = 2;
  } else if (button->name == "RefreshCloud") {
    timer = 0;
    state = WAITING;
    systems->cloudSave->Download();
  }
}

void CSaveDataScreen::Confirm(int) {
  SConfirmationScreenData data(this, systems->loc->GetText(textId, 0), systems->loc->GetText(titleId, 0));
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CSaveDataScreen::Restore(int which) {
  switch (which) {
  case 1: {
    CPlayerProfileV1 *profile = new CPlayerProfileV1;
    profile->systems = systems;
    profile->SaveToCloud();
    delete profile;
    Fill(1);
    break;
  }
  case 0: {
    CPlayerProfileV1 *profile = new CPlayerProfileV1;
    profile->fileName = "Profile.save";
    profile->systems = systems;
    profile->Save(systems->files, true, true);
    delete profile;
    systems->quests->ResetQuests();
    Refresh();
    Profile(systems)->Load(systems->files, true);
    Fill(0);
    Profile(systems)->unknown19f = false;
    break;
  }
  }
  timer = 0;
  state = WORKING;
}

bool CSaveDataScreen::HasLoaded() { return state != WORKING; }

void CSaveDataScreen::OnTransitionDone() {
  Fill(0);
  Fill(1);
  UpdateButtons();
  timer = 0;
  state = WORKING;
}

void CSaveDataScreen::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) {
    ShowAllButtons();
    UpdateButtons();
  }
}

void CSaveDataScreen::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    if (closeButton) OnButton(closeButton, event);
  }
}
