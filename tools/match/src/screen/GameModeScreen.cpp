// The menu that asks for the difficulty and the mode of a map. What it puts into SGameScreenPacket is what the game screen
// plays, so this is where a debug build can ask for any map and mode.
// MATCH 0x656c20 _ZN15CGameModeScreenC2EP19CGameSystemPointers
// MATCH 0x656d08 _ZN15CGameModeScreenD2Ev
// MATCH 0x656dac _ZThn392_N15CGameModeScreenD1Ev
// MATCH 0x656db4 _ZN15CGameModeScreenD0Ev
// MATCH 0x656dcc _ZThn392_N15CGameModeScreenD0Ev
// MATCH 0x656de8 _ZN15CGameModeScreen6UninitEv
// MATCH 0x656dec _ZN15CGameModeScreen12CreateButtonENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_S6_S6_4Vec2
// MATCH 0x657040 _ZN15CGameModeScreen23CreateButtonForGameModeENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_S6_S6_bjj4Vec2
// MATCH 0x657950 _ZN15CGameModeScreen12GetMoneyTextEib
// MATCH 0x657ae0 _ZN15CGameModeScreen3vf2Ev
// MATCH 0x657c70 _ZN15CGameModeScreen13UpdateSandboxEv
// MATCH 0x657dd4 _ZN15CGameModeScreen10PlayUnlockEP11CMainButton
// MATCH 0x658034 _ZN15CGameModeScreen4InitEP11IScreenData
// NEAR  0x659cc8 _ZN15CGameModeScreen13UpdateRewardsEv
// MATCH 0x65a200 _ZN15CGameModeScreen15UpdateFixedStepERKf
// MATCH 0x65a204 _ZN15CGameModeScreen4vf19Ev
// NEAR  0x65a208 _ZN15CGameModeScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x65af78 _ZN15CGameModeScreen8OpenShopEi
// MATCH 0x65af88 _ZN15CGameModeScreen14OpenBuySandboxEi
// MATCH 0x65b254 _ZNSt6__ndk13mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_4pairIiiEENS_4lessIS6_EENS4_INS7_IKS6_S8_EEEEED2Ev
// MATCH 0x65b25c _ZN15CGameModeScreen10OpenAddonsEi
// MATCH 0x65b268 _ZThn392_N15CGameModeScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x65b270 _ZN15CGameModeScreen8SetStateEi
// MATCH 0x65b2e0 _ZN15CGameModeScreen10ShowAddonsEii
// MATCH 0x65b438 _ZN15CGameModeScreen4vf18Ev
// MATCH 0x65b43c _ZN15CGameModeScreen4vf10Ev
// NEAR  0x65b494 _ZN15CGameModeScreen11BuildPacketEii
// NEAR  0x65c440 _ZN15CGameModeScreen15GetExtremeMoneyEi
// NEAR  0x65c670 _ZN15CGameModeScreen13OnChildClosedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x65c7c8 _ZN26SGameModeAddonScreenPacketD0Ev
// MATCH 0x65c7cc _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv15CGameModeScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x65c87c _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv15CGameModeScreeniEEEEviE6invokeERNS1_15function_bufferEi
// MATCH 0x65c898 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_4pairIiiEEEENS_19__map_value_compareIS7_SA_NS_4lessIS7_EELb1EEENS5_ISA_EEE7destroyEPNS_11__tree_nodeISA_PvEE
// MATCH 0x65c8e4 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_4pairIiiEEEENS_19__map_value_compareIS7_SA_NS_4lessIS7_EELb1EEENS5_ISA_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISL_EERKT_
// MATCH 0x65c9f8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_4pairIiiEEEENS_19__map_value_compareIS7_SA_NS_4lessIS7_EELb1EEENS5_ISA_EEE4findIS7_EENS_15__tree_iteratorISA_PNS_11__tree_nodeISA_PvEElEERKT_
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "menu.h"

#define MENU_FILE "Game/Screens/Generic/Menu/GameModeScreen.cpp"

// An event that the map belongs to, -1 = none.
struct SMapEvent {
  SMapEvent() : id(""), cycle(-1) {}
  std::string id;
  int cycle;
};
// From the track selection.
static const int kSandboxPrice = 1500;
struct SGameModeScreenPacket : public IScreenData {
  std::string track;                               // +0x8
  bool extreme, coop, mastery;                     // +0x20
  int masteryLevel;                                // +0x24
  SMapEvent preferredMonkey, monkeyTeam;           // +0x28
};
// For the panel with the add-ons, which starts the game.
struct SGameModeAddonScreenPacket : public IScreenData {
  virtual ~SGameModeAddonScreenPacket() {}         // 0x65c7c8
  SGameScreenPacket *packet;
  bool extreme, coop, mastery;
  int masteryLevel;
};

class CGameModeScreen : public CPopupScreenBase {
public:
  enum EMode { NORMAL, APOPALYPSE, DEFLATION, SANDBOX };
  CGameModeScreen(CGameSystemPointers *systems);   // 0x656c20
  virtual ~CGameModeScreen();                      // 0x656d08
  virtual void vf2();                              // 0x657ae0
  virtual void Init(IScreenData *data);            // 0x658034
  virtual void Uninit();                           // 0x656de8
  virtual void vf10();                             // 0x65b43c
  virtual void OnChildClosed(const std::string &name, bool unknown);  // 0x65c670
  virtual void UpdateFixedStep(const float &dt);   // 0x65a200
  virtual void vf18();                             // 0x65b438
  virtual void vf19();                             // 0x65a204
  virtual CMainButton *CreateButton(std::string name, std::string sheet, std::string icon, std::string text, Vec2 at);  // 0x656dec
  virtual void SetState(int state);                // 0x65b270
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);      // 0x65a208

  CMainButton *CreateButtonForGameMode(std::string name, std::string sheet, std::string icon, std::string text, bool showMoney,
                                       uint32 money, uint32 reward, Vec2 at);  // 0x657040
  std::string GetMoneyText(int money, bool dollar);  // 0x657950
  void AddIcon(CTextObject *text, Vec2 at, const std::string &sheet, const std::string &name) {
    CSprite *icon = new CSprite(at, textures->GetSpriteInfoPtr(sheet, name), false);
    icon->SetAnchor(2, 0);
    icon->SetParent(text);
  }
  void UpdateSandbox();                            // 0x657c70
  void PlayUnlock(CMainButton *button);            // 0x657dd4
  void UpdateRewards();                            // 0x659cc8
  void OpenShop(int unknown);                      // 0x65af78
  void OpenBuySandbox(int unknown);                // 0x65af88
  void OpenAddons(int unknown);                    // 0x65b25c
  void ShowAddons(int difficulty, int mode);       // 0x65b2e0
  SGameScreenPacket *BuildPacket(int difficulty, int mode);  // 0x65b494
  unsigned GetExtremeMoney(int difficulty);        // 0x65c440

  CMainButton *easy, *medium, *hard, *impoppable, *deflation, *apopalypse, *sandbox;  // +0x400
  CSprite *sandboxMoney;                           // +0x438
  CTextObject *sandboxPrice;                       // +0x440
  void *unknown448;
  CBaseButton *debugButton;                        // +0x450, never made here; gives 100 Monkey Money, a guess
  CTextObject *extremeText;                        // +0x458
  unsigned money[4];                                    // +0x460, by difficulty
  int rewards[4];                                  // +0x470, things to collect
  bool extreme, coop, mastery;                     // +0x480
  int masteryLevel;                                // +0x484
  bool saveExists;                                 // +0x488, a game to go on with
  std::string pendingMode;                         // +0x490, the button that was clicked before the question
  std::string track;                               // +0x4a8
  void *unknown4c0;
  int difficulty, mode;                            // +0x4c8
  CCompoundSprite *padlock, *padlockFlare;         // +0x4d0
  SMapEvent preferredMonkey, monkeyTeam;           // +0x4e0
};

CGameModeScreen::CGameModeScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("GameModeScreen", systems), easy(0), medium(0), hard(0), impoppable(0), deflation(0), apopalypse(0), sandbox(0),
      sandboxMoney(0), sandboxPrice(0), unknown448(0), debugButton(0), extremeText(0), money(), rewards(), coop(false), mastery(false),
      masteryLevel(0), padlock(0), padlockFlare(0) {
  flags |= 8;
}

CGameModeScreen::~CGameModeScreen() {
  if (debugButton) {
    delete debugButton;
    debugButton = 0;
  }
}

void CGameModeScreen::Uninit() { CPopupScreenBase::Uninit(); }

CMainButton *CGameModeScreen::CreateButton(std::string name, std::string sheet, std::string icon, std::string text, Vec2 at) {
  std::string shown;
  if (systems->loc->Find(text, 0))
    shown = systems->loc->GetText(text, 0).c_str();
  else
    shown = text;
  return CPopupScreenBase::CreateButton(name, sheet, icon, shown, at);
}

CMainButton *CGameModeScreen::CreateButtonForGameMode(std::string name, std::string sheet, std::string icon, std::string text,
                                                      bool showMoney, uint32 money, uint32 reward, CVec2 at) {
  CMainButton *button = CreateButton(name, sheet, icon, text, at);
  if (showMoney) {
    if (!extreme) button->AddSprite(textures->GetSpriteInfoPtr("map_select", "money_icon"), 0, 0, Vec2(-8, 63));
    boost::shared_ptr<CFont> font = fonts->Get("oetztype_22_black_stroke");
    button->AddText(font, systems->loc->GetText(0x1e7, 0), Vec2(0, 50), CColour::kGold);
    button->AddText(font, GetMoneyText(money, !extreme), Vec2(extreme ? 0 : 10, 63), extreme ? CColour::kBlue : CColour::kMoney);
    if (reward) {
      std::string id = systems->profile->collectEvent;
      CBTD5SpecialEvents::CollectibleEvent *event =
          dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(CSpecialEvents::Get()->FindById(id));
      if (!event) {
        Problem(0, "Collectible event not found!!!", MENU_FILE, __PRETTY_FUNCTION__, 0x95);
      } else {
        std::string file = "map_reward_1_icon.json";
        std::string path = event->layout + file;
        if (systems->files->Exists(path, systems->files->assets)) {
          CCompoundSprite *sprite =
              new CCompoundSprite(Vec2(-8, 86), systems->textures->GetCompoundSprite(event->layout, file, true), 0);
          button->AddChild(sprite);
        } else {
          Logger::Get().Log(MENU_FILE, __PRETTY_FUNCTION__, 0xa7, "Couldnt find a sprite image for this reward amount (%s)",
                            path.c_str());
        }
        std::string count = StringHelper::Format("x%d", reward);
        button->AddText(font, count, Vec2(10, 86), CColour::kReward);
      }
    }
  }
  return button;
}

std::string CGameModeScreen::GetMoneyText(int money, bool dollar) {
  if (dollar) return "$" + FormatNumber(money, loc->GetText(2, 0));
  return FormatNumber(money, loc->GetText(2, 0)) + loc->GetText(0xc58, 0);
}

void CGameModeScreen::vf2() {
  StartUsingAsset(CAssetBag::TEXTURE, "map_select");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_black_stroke");
}

void CGameModeScreen::UpdateSandbox() {
  if (!sandbox) return;
  bool bought = systems->profile->sandbox;
  bool wasBought = !sandboxMoney || !sandboxMoney->visible;
  sandbox->SetLocked(1, !bought);
  if (sandboxMoney) sandboxMoney->visible = !bought;
  if (sandboxPrice) sandboxPrice->visible = !bought;
  if (bought && !wasBought) {
    if (!systems->profile->GetFlag("ShownSandboxUnlock")) {
      PlayUnlock(sandbox);
      systems->profile->SetFlag("ShownSandboxUnlock", 1);
    }
  }
}

void CGameModeScreen::PlayUnlock(CMainButton *button) {
  if (padlockFlare || padlock) return;
  padlockFlare = new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/UILayout/", "padlock_unlock_flare.json", true), 0);
  padlockFlare->timeline->state = 0;
  padlockFlare->visible = true;
  padlockFlare->SetParent(button);
  padlock = new CCompoundSprite(Vec2(0, 0),
                                systems->textures->GetCompoundSprite("Assets/JSON/UILayout/", "padlock_unlocking.json", true), 0);
  padlock->timeline->state = 0;
  padlock->visible = true;
  padlock->SetParent(button);
}

void CGameModeScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> large = fonts->Get("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> small = fonts->Get("oetztype_24_black_stroke");
  layout.at = Vec2(0, 0);
  unknown1fc = true;
  unknown1fd = true;
  layout.cell = Vec2(110, 120);
  style.textAt = Vec2(0, 34);
  style.unknown14 = Vec2(0, 0);
  layout.columns = 4;
  style.colour = CColour::kBlue;
  style.sheet = "newshared";
  style.iconSheet = "map_select";
  style.font = small;

  SGameModeScreenPacket *packet = static_cast<SGameModeScreenPacket *>(data);
  track = packet->track;
  extreme = packet->extreme;
  coop = packet->coop;
  mastery = packet->mastery;
  masteryLevel = packet->masteryLevel;
  if (!packet->preferredMonkey.id.empty() && packet->preferredMonkey.cycle >= 0) {
    preferredMonkey = packet->preferredMonkey;
  } else if (!packet->monkeyTeam.id.empty() && packet->monkeyTeam.cycle >= 0) {
    monkeyTeam = packet->monkeyTeam;
  }
  UpdateRewards();
  easy = CreateButtonForGameMode("Easy", "newshared_button", "easy_icon", "LOC_GM_Easy", true, money[0], rewards[0], Vec2(0, 0));
  medium =
      CreateButtonForGameMode("Medium", "newshared_button", "medium_icon", "LOC_GM_Medium", true, money[1], rewards[1], Vec2(0, 0));
  hard = CreateButtonForGameMode("Hard", "newshared_button", "hard_icon", "LOC_GM_Hard", true, money[2], rewards[2], Vec2(0, 0));
  impoppable = CreateButtonForGameMode("Impoppable", "newshared_button", "impoppable_icon", "LOC_GM_Impoppable", true, money[3],
                                       rewards[3], Vec2(0, 0));
  if (!extreme && !coop && !mastery) {
    apopalypse = CreateButtonForGameMode("Apopalypse", "newshared_button", "apopalypse_icon", "LOC_GM_Apopolypse", false, 0, 0,
                                         Vec2(0, 0));
    deflation =
        CreateButtonForGameMode("Deflation", "newshared_button", "deflation_icon", "LOC_GM_Deflation", false, 0, 0, Vec2(0, 0));
    sandbox = CreateButtonForGameMode("Sandbox", "newshared_button", "sandbox_icon", "LOC_GM_Sandbox", false, 0, 0, Vec2(0, 0));
  }
  style.textAt = Vec2(0, -20);
  SetTitle(0x1e6);
  AddCloseButton(1, "GameMode_Close");
  if (sandbox && !systems->profile->sandbox) {
    sandbox->SetLocked(1, true);
    sandboxMoney = sandbox->AddSprite(textures->GetSpriteInfoPtr("map_select", "money_icon"), 0, 0, Vec2(-18, 18));
    sandboxPrice = sandbox->AddText(small, "$" + FormatNumber(1500, loc->GetText(2, 0)), Vec2(0, 13), CColour::kGreen);
    sandboxPrice->SetAnchor(0, 3);
  }
  if (extreme) {
    CBasePositionableObject *row = new CBasePositionableObject;
    extremeText = new CTextObject(Vec2(0, 0), large, loc->GetText(0x1ee, 0));
    extremeText->SetAnchor(0, 3);
    extremeText->SetPosition(Vec2(0, -10));
    extremeText->SetParent(row);
    CTextObject *text = new CTextObject(Vec2(0, 0), small, loc->GetText(0x1ef, 0));
    text->SetColour(CColour::kGreen, 0);
    text->SetPosition(Vec2(0, 27));
    text->SetParent(extremeText);
    text->Layout();
    AddIcon(text, RoundHalfUp(Vec2(-text->halfWidth, 0)), "map_select", "money_icon");
    CTextObject *hint = new CTextObject(Vec2(0, 0), small, loc->GetText(0x1f0, 0));
    hint->SetColour(CColour::kBlue, 0);
    hint->SetPosition(Vec2(0, 41));
    hint->SetParent(extremeText);
    AddRow(row, unknown228);
  }

  CMainButton *unlocked = 0;
  int rank = systems->profile->rank;
  if (impoppable) {
    if (rank < 35) {
      std::string text = StringHelper::Format(loc->GetText(0x1a0, 0), 35);
      static_cast<CSprite *>(impoppable)->SetColour(CColour::kGrey, 4);
      impoppable->SetLocked(1, true);
      CTextObject *object = impoppable->AddText(small, text, Vec2(0, 13), CColour::kWhite);
      object->SetAnchor(0, 3);
      if (systems->profile->allUnlocked) impoppable->SetLocked(1, false);
    } else {
      impoppable->SetLocked(1, false);
      if (rank == 35 && !systems->profile->GetFlag("ShownImpoppableUnlock")) unlocked = impoppable;
      systems->profile->SetFlag("ShownImpoppableUnlock", 1);
    }
  }
  if (apopalypse) {
    if (rank < 32) {
      std::string text = StringHelper::Format(loc->GetText(0x1a0, 0), 32);
      static_cast<CSprite *>(apopalypse)->SetColour(CColour::kGrey, 4);
      apopalypse->SetLocked(1, true);
      CTextObject *object = apopalypse->AddText(small, text, Vec2(0, 13), CColour::kWhite);
      object->SetAnchor(0, 3);
      if (systems->profile->allUnlocked) apopalypse->SetLocked(1, false);
    } else {
      apopalypse->SetLocked(1, false);
      if (rank == 32 && !systems->profile->GetFlag("ShownApopalypseUnlock")) unlocked = apopalypse;
      systems->profile->SetFlag("ShownApopalypseUnlock", 1);
    }
  }
  if (deflation) {
    if (rank < 42) {
      std::string text = StringHelper::Format(loc->GetText(0x1a0, 0), 42);
      static_cast<CSprite *>(deflation)->SetColour(CColour::kGrey, 4);
      deflation->SetLocked(1, true);
      CTextObject *object = deflation->AddText(small, text, Vec2(0, 13), CColour::kWhite);
      object->SetAnchor(0, 3);
      if (systems->profile->allUnlocked) deflation->SetLocked(1, false);
    } else {
      deflation->SetLocked(1, false);
      if (rank == 42 && !systems->profile->GetFlag("ShownDeflationUnlock")) unlocked = deflation;
      systems->profile->SetFlag("ShownDeflationUnlock", 1);
    }
  }
  if (unlocked) PlayUnlock(unlocked);
  closeButton->visible = false;
  std::string save = "Game.save";
  saveExists = files->Exists(save, files->policy);
  if (extreme) layout.at = Vec2(0, 0);
  Layout();
  UpdateSandbox();
}

void CGameModeScreen::UpdateRewards() {
  if (extreme) {
    for (int i = 0; i < 4; i++) money[i] = GetExtremeMoney(i);
  } else {
    for (int i = 0; i < 4; i++) {
      SGameScreenPacket *packet = BuildPacket(i, NORMAL);
      unsigned value = GetMonkeyMoney(systems, packet);
      delete packet;
      money[i] = value;
    }
  }
  CBTD5SpecialEvents::CollectibleEvent *event = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kCollectible, CServerTime::Get()->Now()));
  if (!mastery && event && (!coop || event->canShowInCoop) && systems->profile->GivesCollectibles(track) &&
      (systems->profile->nextCollectDay < (long)(serverClock.time / 1000) || event->usesDailyMaps)) {
    for (int i = 0; i < 4; i++) rewards[i] = event->GetRewards((eGameDifficulty)i);
  } else {
    for (int i = 0; i < 4; i++) rewards[i] = 0;
  }

  std::string name = track;
  if (coop)
    name = GetCoopTrackName(name);
  else if (mastery)
    name = GetMasteryTrackName(name);
  if (systems->profile->GetTrack(name)) {
    const float part = !extreme ? kRepeatMoney : kRepeatXP;
    CPlayerProfile::Medals *medals = systems->profile->GetTrack(name);
    if (medals->easy) money[0] = part * money[0];
    if (medals->medium) money[1] = part * money[1];
    if (medals->hard) money[2] = part * money[2];
    if (medals->impoppable) money[3] = part * money[3];
  }
}

void CGameModeScreen::UpdateFixedStep(const float &dt) { CPopupScreenBase::UpdateFixedStep(dt); }
void CGameModeScreen::vf19() { CPopupScreenBase::vf19(); }

void CGameModeScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "GameMode_Close") {
    touch->Reset();
    ClosePopup();
  } else if (debugButton == button && button->name == "MonkeyMoney") {
    systems->profile->GiveMonkeyMoney(100, false);
    systems->profile->SaveTo(files, true, true);
    return;
  } else if (debugButton == button && button->name == "Chest") {
    return;
  } else if (button->name == "ConfirmYes") {
    saveExists = false;
  } else if (button->name == "ConfirmNo") {
    pendingMode = "";
    return;
  } else if (button->name == "BuyYes") {
    if (systems->profile->SpendMonkeyMoney(1500, "Sandbox Mode", "in_frontend")) {
      systems->profile->sandbox = true;
      systems->profile->SaveTo(files, true, true);
      sandbox->SetLocked(1, false);
      systems->events->Dispatch(new CMonkeyMoneyUpdated(systems->profile->monkeyMoney));
      CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
      popup->ClosePopup();
    } else {
      CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
      popup->HideAllButtons(std::bind1st(std::mem_fun(&CGameModeScreen::OpenShop), this));
    }
  } else if (button->name == "BuyNo") {
    CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
    popup->ClosePopup();
  }

  if (button->name == "Sandbox" && !systems->profile->sandbox) {
    HideAllButtons(std::bind1st(std::mem_fun(&CGameModeScreen::OpenBuySandbox), this));
    return;
  }
  static std::map<std::string, std::pair<int, int> > modes;
  if (modes.empty()) {
    modes["Easy"] = std::make_pair(0, 0);
    modes["Medium"] = std::make_pair(1, 0);
    modes["Hard"] = std::make_pair(2, 0);
    modes["Impoppable"] = std::make_pair(3, 0);
    modes["Deflation"] = std::make_pair(1, 2);
    modes["Apopalypse"] = std::make_pair(1, 1);
    modes["Sandbox"] = std::make_pair(1, 3);
  }
  std::map<std::string, std::pair<int, int> >::iterator i = modes.find(pendingMode == "" ? button->name : pendingMode);
  if (i == modes.end()) return;
  difficulty = i->second.first;
  mode = i->second.second;
  if (!systems->profile->allUnlocked) {
    unsigned long rank = systems->profile->rank;
    if (mode == DEFLATION && rank < 42) return;
    if (mode == APOPALYPSE && rank < 32) return;
    if (difficulty == 3 && rank < 35) return;
  }
  HideAllButtons(std::bind1st(std::mem_fun(&CGameModeScreen::OpenAddons), this));
}

void CGameModeScreen::OpenShop(int) { ShowNotEnoughMoney(this, this, this, false); }

void CGameModeScreen::OpenBuySandbox(int) {
  SBuyPopupData data(this, false, 0x88, 2, "$" + FormatNumber(1500, loc->GetText(2, 0)), 0, systems->loc->GetText(0x89, 0), false);
  Add(GetScreenForParadigm("BuyPopup", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameModeScreen::OpenAddons(int) { ShowAddons(difficulty, mode); }

void CGameModeScreen::SetState(int state) {
  CPopupScreenBase::SetState(state);
  if (state == 2 && padlockFlare && padlock) {
    padlockFlare->visible = true;
    padlockFlare->timeline->Play(false);
    padlock->visible = true;
    padlock->timeline->Play(false);
  }
}

void CGameModeScreen::ShowAddons(int difficulty, int mode) {
  std::string unused = "Extreme Map: " + track;
  SGameModeAddonScreenPacket data;
  data.packet = BuildPacket(difficulty, mode);
  data.extreme = extreme;
  data.coop = coop;
  data.mastery = mastery;
  data.masteryLevel = masteryLevel;
  Add(GetScreenForParadigm("GameModeAddonScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameModeScreen::vf18() { CPopupScreenBase::vf18(); }

void CGameModeScreen::vf10() {
  CBaseScreen::vf10();
  if (!unknownf0 && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

SGameScreenPacket *CGameModeScreen::BuildPacket(int difficulty, int mode) {
  SGameScreenPacket *packet = new SGameScreenPacket;
  if (mode == NORMAL && !mastery) {
    packet->preferredMonkey.name = preferredMonkey.id;
    packet->preferredMonkey.value = preferredMonkey.cycle;
    packet->monkeyTeam.name = monkeyTeam.id;
    packet->monkeyTeam.value = monkeyTeam.cycle;
  }
  int reward = 0;
  switch (difficulty) {
  case 0:
    packet->modes.push_back("Default/Default.mode");
    if (coop) packet->modes.push_back("Modes/Coop.mode");
    packet->modes.push_back("Difficulty/Easy.mode");
    reward = rewards[0];
    break;
  case 1:
    packet->modes.push_back("Default/Default.mode");
    if (coop) packet->modes.push_back("Modes/Coop.mode");
    packet->modes.push_back("Difficulty/Medium.mode");
    reward = rewards[1];
    break;
  case 2:
    packet->modes.push_back("Default/Default.mode");
    if (coop) packet->modes.push_back("Modes/Coop.mode");
    packet->modes.push_back("Difficulty/Hard.mode");
    reward = rewards[2];
    break;
  case 3:
    packet->modes.push_back("Default/Default.mode");
    if (coop) packet->modes.push_back("Modes/Coop.mode");
    packet->modes.push_back("Difficulty/Impoppable.mode");
    reward = rewards[3];
    break;
  default:
    packet->modes.push_back("Default/Default.mode");
    if (coop) packet->modes.push_back("Modes/Coop.mode");
    packet->modes.push_back("Difficulty/Medium.mode");
    break;
  }
  packet->unknown1a0 = reward;
  if (mode == DEFLATION)
    packet->modes.push_back("Modes/Deflation.mode");
  else if (mode == APOPALYPSE)
    packet->modes.push_back("Modes/Apopolypse.mode");
  else if (mode == SANDBOX)
    packet->modes.push_back("Modes/Sandbox.mode");
  if (mastery) {
    std::string file = StringHelper::Format("Modes/Mastery%d.mode", masteryLevel);
    packet->modes.push_back(file.c_str());
  }
  packet->modes.push_back("Maps/" + track + ".mode");
  packet->unknown8 = difficulty;
  packet->kind = mode;
  packet->track = track;
  packet->unknowna1 = false;
  packet->unknowna2 = false;
  packet->unknowna4 = mastery;
  packet->unknowna8 = masteryLevel;

  unsigned long now = CServerTime::Get()->Now();
  CSpecialEvents::SpecialEvent *running = CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kCollectible, now);
  if (running) {
    CBTD5SpecialEvents::CollectibleEvent *event = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(running);
    if (packet->unknown1a0 > 0) {
      int day = event->usesDailyMaps ? event->GetDay(now) : systems->profile->collectDay;
      packet->unknown188 = event->id;
      packet->unknown1a4 = day;
    }
  }
  CBTD5SpecialEvents::BloonHuntEvent *hunt = dynamic_cast<CBTD5SpecialEvents::BloonHuntEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kBloonHunt, now));
  if (hunt && systems->profile->rank >= hunt->rankUnlock && packet->kind == NORMAL && !mastery && !coop) {
    std::string id = hunt->id;
    int day = systems->profile->huntCount;
    unsigned long next = systems->profile->nextHunt;
    if (hunt->IsRewardAvailableForMap(track, day) && next < now) {
      packet->unknowne4 = systems->bloonFactory->names.Find(0, hunt->bloonType);
      int round = RandomBelow(hunt->roundMax, hunt->roundMin) + hunt->roundMin;
      packet->unknowne8 = round;
      packet->unknownc8 = hunt->id;
      packet->unknowne0 = day;
      packet->unknownec = hunt->GetAvailable((eGameDifficulty)difficulty);
      packet->drop = hunt->GetDrop((eGameDifficulty)difficulty);
      packet->unknownf8 = (void *)hunt->GetRandomAgentRewardForDifficulty((eGameDifficulty)difficulty, systems);
      packet->unknown100 = hunt->respawnSeconds;
      if (!systems->platform->hasShop) {
        packet->unknownec *= 2;
        packet->drop.first *= 2;
        packet->drop.second *= 2;
      }
      packet->extraRules = json_spirit::mObject(hunt->additionalRules);
    }
  }
  return packet;
}

unsigned CGameModeScreen::GetExtremeMoney(int difficulty) {
  SGameScreenPacket *packet = BuildPacket(difficulty, NORMAL);
  CGameRuleFactory factory;
  factory.SetSystems(systems);
  for (size_t i = 0; packet->modes.size() > i; i++) factory.base = factory.GetInfo(packet->modes[i]);
  CGameRules *rules = factory.Make(packet->modes.back(), 0);
  unsigned money = rules->xp;
  float a = rules->xpMultiplier, b = rules->modeXPMultiplier;
  delete packet;
  delete rules;
  return a * b * money;
}

void CGameModeScreen::OnChildClosed(const std::string &name, bool unknown) {
  if (name == "InfoBoxPopUp" || name == "ConfirmationScreen") {
    if (!unknown) {
      CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
      if (popup)
        popup->ShowAllButtons();
      else
        CPopupScreenBase::ShowAllButtons();
    }
  } else if (!unknown) {
    ShowAllButtons();
  }
  if (!unknown) UpdateSandbox();
}
