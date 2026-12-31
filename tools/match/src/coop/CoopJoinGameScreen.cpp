// Joining a friend's co-op game: choose a service, find their games or type in a code, wait for the host. The class name and
// CheckMatchMaking are in the binary, the other names are ours.
// MATCH 0x628438 _GLOBAL__sub_I_CoopJoinGameScreen.cpp
// MATCH 0x628c60 _ZN14SAvailableGameD2Ev
// MATCH 0x628c94 _ZN19CCoopJoinGameScreen4InitEP11IScreenData
// MATCH 0x629950 _ZNSt6__ndk16vectorIN19CCoopJoinGameScreen8SServiceENS_9allocatorIS2_EEED2Ev
// MATCH 0x6299c8 _ZN19CCoopJoinGameScreen6UpdateERKf
// MATCH 0x629a10 _ZN19CCoopJoinGameScreen16CheckMatchMakingERKf
// MATCH 0x62a0f8 _ZN19CCoopJoinGameScreen4ShowEv
// MATCH 0x62a0fc _ZN19CCoopJoinGameScreen6UninitEv
// MATCH 0x62a128 _ZN19CCoopJoinGameScreen6OnBackEv
// MATCH 0x62a1f8 _ZN19CCoopJoinGameScreen15OnCodeCancelledEv
// MATCH 0x62a1fc _ZThn1056_N19CCoopJoinGameScreen15OnCodeCancelledEv
// MATCH 0x62a200 _ZN19CCoopJoinGameScreen13GetGamePacketEv
// MATCH 0x62aa60 _ZN19CCoopJoinGameScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x62acfc _ZN19CCoopJoinGameScreen13ChooseServiceEi
// MATCH 0x62aed4 _ZThn392_N19CCoopJoinGameScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x62aedc _ZN19CCoopJoinGameScreen18ShowAvailableGamesEi
// MATCH 0x62b048 _ZN19CCoopJoinGameScreen12OnGamesFoundENSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE
// MATCH 0x62b38c _ZN19CCoopJoinGameScreen14SendPlayerInfoEv
// MATCH 0x62b7c8 _ZN19CCoopJoinGameScreen9StartGameEv
// MATCH 0x62b900 _ZN19CCoopJoinGameScreen12AskForUpdateEi
// MATCH 0x62bcc4 _ZN19CCoopJoinGameScreen11ShowTimeoutEi
// MATCH 0x62be44 _ZN19CCoopJoinGameScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x62c20c _ZN19CCoopJoinGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType1EEPb
// MATCH 0x62c334 _ZN28SCoopAvailableGameScreenDataD2Ev
// MATCH 0x62c3e8 _ZN19CCoopJoinGameScreen13ShowEnterCodeEi
// MATCH 0x62c498 _ZN19CCoopJoinGameScreen11ShowWaitingEi
// MATCH 0x62c544 _ZN19CCoopJoinGameScreen16ShowNotConnectedEi
// MATCH 0x62c6c8 _ZN19CCoopJoinGameScreen13OnCodeEnteredERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x62c8f0 _ZThn1056_N19CCoopJoinGameScreen13OnCodeEnteredERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x62c8f8 _ZN19CCoopJoinGameScreen2OnEP18InviteCodeSetEventPb
// MATCH 0x62c988 _ZThn1040_N19CCoopJoinGameScreen2OnEP18InviteCodeSetEventPb
// MATCH 0x62ca40 _ZN19CCoopJoinGameScreenD2Ev
// MATCH 0x62cc48 _ZN19CCoopJoinGameScreenD0Ev
// MATCH 0x62cc60 _ZThn392_N19CCoopJoinGameScreenD1Ev
// MATCH 0x62cc68 _ZThn392_N19CCoopJoinGameScreenD0Ev
// MATCH 0x62cc84 _ZThn1024_N19CCoopJoinGameScreenD1Ev
// MATCH 0x62cc8c _ZThn1024_N19CCoopJoinGameScreenD0Ev
// MATCH 0x62cca8 _ZThn1040_N19CCoopJoinGameScreenD1Ev
// MATCH 0x62ccb0 _ZThn1040_N19CCoopJoinGameScreenD0Ev
// MATCH 0x62cccc _ZN9CObserverI18InviteCodeSetEventE7ReceiveEP6IEventPb
// MATCH 0x62cd0c _ZN9CObserverI18InviteCodeSetEventE11ManagerGoneEv
// MATCH 0x62cd14 _ZN9CObserverI18InviteCodeSetEventE2OnEPS0_
// MATCH 0x62cd18 _ZN28SCoopAvailableGameScreenDataD0Ev
// MATCH 0x62cdb4 _ZN24SCoopEnterCodeScreenDataD0Ev
// MATCH 0x62cdb8 _ZN9CObserverI18InviteCodeSetEventED2Ev
// MATCH 0x62cdf4 _ZN9CObserverI18InviteCodeSetEventED0Ev
// MATCH 0x62ce30 _ZN9CObserverI18InviteCodeSetEventE2OnEPS0_Pb
// MATCH 0x62ce3c _ZNSt6__ndk16vectorIN19CCoopJoinGameScreen8SServiceENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x62cff0 _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv19CCoopJoinGameScreenNS3_6vectorINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEENSB_ISD_EEEEEEEEE6manageERKNS1_15function_bufferERSJ_NS1_30functor_manager_operation_typeE
// MATCH 0x62d0a0 _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv19CCoopJoinGameScreeniEEEEviE6invokeERNS1_15function_bufferEi
// MATCH 0x62d0bc _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv19CCoopJoinGameScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x62d16c _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv19CCoopJoinGameScreenNS3_6vectorINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEENSB_ISD_EEEEEEEEvSF_E6invokeERNS1_15function_bufferESF_
// MATCH 0x62d170 _ZNKSt6__ndk19binder1stINS_10mem_fun1_tIv19CCoopJoinGameScreenNS_6vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS7_IS9_EEEEEEEclERKSB_
// MATCH 0x62d2b8 _ZNKSt6__ndk110mem_fun1_tIv19CCoopJoinGameScreenNS_6vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS6_IS8_EEEEEclEPS1_SA_
// MATCH 0x62d40c _ZNSt6__ndk16vectorI14SAvailableGameNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include <functional>
#include "../hud/assert_reporter.h"
#include "../hud/font.h"
#include "../hud/menu_data.h"
#include "../hud/sprite_button.h"
#include "available_games.h"
#include "confirmation_data.h"
#include "game_packet.h"
#include "matchmaking.h"
#include "network_events.h"
#include "popup.h"
#include "spinner.h"
#include "transition_screen.h"

extern const CColour kColourWhite;                 // 0xb85208, name is a guess
bool OpenURL(std::string url);                     // 0x77c64c
std::string GetStoreURL();                         // 0x383fd4, of the game

class CCoopJoinGameScreen : public CPopupScreenBase,
                            public CObserver<CGameNetworkEvent<NETWORK_EVENT_1> >,
                            public CObserver<InviteCodeSetEvent>,
                            public ICoopEnterCodeScreenDelegate {
public:
  CCoopJoinGameScreen(CGameSystemPointers *systems);
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void Update(const float &dt);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void On(CGameNetworkEvent<NETWORK_EVENT_1> *event, bool *stop);
  virtual void OnCodeCancelled();
  virtual void OnCodeEntered(const std::string &code);
  virtual void On(InviteCodeSetEvent *event, bool *stop);

private:
  struct SService {
    SService(int k, const std::string &i, int t) : kind(k), icon(i), text(t) {}
    int kind;                                      // EInviteService
    std::string icon;
    int text;
  };
  struct SServiceToLeave {
    SServiceToLeave() : kind(NO_SERVICE), unknown4(true) {}
    int kind;                                      // EInviteService
    bool unknown4;
  };
  struct SChoice {
    SChoice() : id(""), cycle(-1) {}
    std::string id;
    int cycle;                                     // -1 = none
  };
  typedef std::map<int, CMainButton *> Buttons;

  void CheckMatchMaking(const float &dt);
  SGameScreenPacket *GetGamePacket();
  void ChooseService(int kind);
  void ShowAvailableGames(int);
  void OnGamesFound(std::vector<std::string> ids);
  void SendPlayerInfo();
  void StartGame();
  void AskForUpdate(int);
  void ShowTimeout(int);
  void ShowEnterCode(int);
  void ShowWaiting(int);
  void ShowNotConnected(int);
  void Reset() {
    if (client) {
      delete client;
      client = 0;
    }
    queue->Disconnect(true);
    if (CInviteService *service = GetInviteService(inviteServices, toLeave.kind)) service->Leave();
    hasSearched = false;
    isConnected = false;
    hasStarted = false;
    hasSentInfo = false;
    hasOtherInfo = false;
    isHost = false;
    code = "";
  }

  CLegacyMatchmakingClient_BTD5 *client;           // +0x428
  int lastState;                                   // +0x430, not set by the constructor
  CTextObject *status;                             // +0x438
  float timeLeft, searchIn;                        // +0x440, seconds
  unsigned short searches;                         // +0x448, that found nothing
  std::vector<SAvailableGame> games;               // +0x450
  std::string code;                                // +0x468, of the game that was chosen
  std::string unknown480;
  SServiceToLeave toLeave;                         // +0x498, nothing sets it, so no service is ever left
  bool hasSearched, asksForUpdate, isConnected;    // +0x4a0
  bool hasStarted, hasSentInfo, hasOtherInfo;      // +0x4a3
  bool isHost;                                     // +0x4a6
  std::string enteredCode;                         // +0x4a8
  Buttons buttons;                                 // +0x4c0, by EInviteService
  CBasePositionableObject *row, *waiting;          // +0x4d8
  float unknown4e8;
  bool retries;                                    // +0x4ec
  std::string track;                               // +0x4f0
  SSendingPlayerInfo other;                        // +0x508
  int serviceKind;                                 // +0x630, EInviteService
  SChoice preferredMonkey, monkeyTeam;             // +0x638
};

CCoopJoinGameScreen::CCoopJoinGameScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("CoopJoinGameScreen", systems), client(0), status(0), timeLeft(-1), searchIn(-1), searches(0),
      hasSearched(false), asksForUpdate(false), isConnected(false),
      hasStarted(false), hasSentInfo(false), hasOtherInfo(false), isHost(false), enteredCode(""), unknown4e8(-1),
      retries(false), serviceKind(NO_SERVICE) {
  flags |= STOPS_INPUT;
}

void CCoopJoinGameScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30");
  layout.columns = 3;
  layout.at = Vec2(0, 0);
  layout.cell = Vec2(160, 100);
  style.textAt = Vec2(0, 45);
  style.unknown14 = Vec2(0, 0);
  style.sheet = "newshared";
  style.iconSheet = "shared_sheet";
  unknown1fc = true;
  unknown1fd = true;
  SetTitle(systems->loc->GetText(434, 0));
  AddCloseButton(1, "");
  waiting = new CBasePositionableObject;
  CSpinner *spinner = new CSpinner(textures->GetSpriteInfoPtr("newshared", "newshared_loading_spinner"), 0.05f, 30);
  spinner->SetParent(waiting);
  spinner->SetRGB((unsigned char)173, (unsigned char)255, (unsigned char)0, 4);
  spinner->SetScaleX(-1);
  status = new CTextObject(Vec2(0, 0), font, "");
  status->SetParent(waiting);
  status->MoveTo(Vec2(0, spinner->halfSize.y + status->halfSize.y + 15));
  status->SetColour(kColourWhite, 0);
  row = new CBasePositionableObject;
  content->AddChild(row);
  std::vector<SService> services;
  services.push_back(SService(GAME_CENTER, "game_center_icon", 445));
  services.push_back(SService(STEAM, "steam_icon", 449));
  services.push_back(SService(INVITE_CODE, "join_private_icon_shared", 437));
  for (std::vector<SService>::iterator i = services.begin(); i != services.end(); ++i) {
    if (GetInviteService(inviteServices, i->kind)) {
      std::string iconSheet = style.sheet;
      if (i->kind == INVITE_CODE) iconSheet = style.iconSheet;
      CMainButton *button = new CMainButton(input, this, "Login", systems->loc->GetText(i->text, 0),
                                            textures->GetSpriteInfoPtr(style.sheet, "newshared_button"),
                                            textures->GetSpriteInfoPtr(iconSheet, i->icon), style);
      button->SetLooksEnabled(true);
      AddRow(button, row);
      buttons[i->kind] = button;
    }
  }
  Layout();
  LayoutRow(layout, row);
  CObserver<CGameNetworkEvent<NETWORK_EVENT_1> >::Observe(systems->events);
  client = new CLegacyMatchmakingClient_BTD5(queue, "");
  SetNetworkEventsEnabled(true);
}

void CCoopJoinGameScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 2) CheckMatchMaking(dt);
  unknown4e8 -= dt;
}

void CCoopJoinGameScreen::CheckMatchMaking(const float &dt) {
  if (!client) return;
  if (status) {
    int text = GetStateText(client->state);
    if (client->state == CLegacyMatchmakingClient_BTD5::INVITING && hasSearched) text = 458;
    status->SetText(systems->loc->GetText(text, 0));
    status->SetColour(kColourWhite, 0);
  }
  switch (client->state) {
  case CLegacyMatchmakingClient_BTD5::INVITING:
    if (!hasSearched) {
      searchIn -= dt;
      if (searchIn > 0) break;
      CInviteService *service = GetInviteService(inviteServices, serviceKind);
      if (service && service->IsConnected())
        client->FindGames(service->GetPlayerId(), std::bind1st(std::mem_fun(&CCoopJoinGameScreen::OnGamesFound), this));
      else
        HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowAvailableGames), this));
      hasSearched = true;
    }
    break;
  case CLegacyMatchmakingClient_BTD5::CONNECTED:
  case CLegacyMatchmakingClient_BTD5::STATE_16: {
    CNetworkMessage message;
    if (client->Receive(message)) {
      LegacyNet::CGameEventNetworkMessage event("");
      if (event.Decode(message))
        NetworkMessageTranslator(systems->events, event);
      else
        NKAssertReporter::Instance().Report("Game/Screens/Generic/Menu/CoopJoinGameScreen.cpp",
                                            "void CCoopJoinGameScreen::CheckMatchMaking(const GameTime &)", 370,
                                            "Matchmaking client received network message that it didn't understand");
    }
    if (!isConnected) {
      if (ILegacyConnection *connection = client->GetConnection()) {
        if (client->state != CLegacyMatchmakingClient_BTD5::STATE_16) {
          CNetMgr *manager = netMgr;
          manager->SetConnectionDelegate(connection, queue->GetLegacyConnectionDelegate());
        }
        isConnected = true;
        isHost = client->IsHost();
        SendPlayerInfo();
      }
    } else if (hasSentInfo && hasOtherInfo && !hasStarted) {
      StartGame();
    }
    break;
  }
  default: break;
  }
  if (!client) return;
  if (lastState != client->state) {
    switch (client->state) {
    case CLegacyMatchmakingClient_BTD5::STATE_7: timeLeft = 20; break;
    case CLegacyMatchmakingClient_BTD5::STATE_2:
    case CLegacyMatchmakingClient_BTD5::STATE_6:
    case CLegacyMatchmakingClient_BTD5::STATE_9: timeLeft = 5; break;
    case CLegacyMatchmakingClient_BTD5::STATE_8: break;
    default: timeLeft = -1; break;
    }
  }
  lastState = client->state;
  client->Update(dt);
  if (client->IsVersionUnsupported()) {
    timeLeft = -1;
    if (!asksForUpdate) {
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::AskForUpdate), this));
    } else if (!Find("GenericConfirmationScreen")) {
      OnBack();
      return;
    }
  }
  if (timeLeft >= 0) {
    timeLeft -= dt;
    if (timeLeft <= 0) {
      Reset();
      timeLeft = -1;
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowTimeout), this));
    }
  }
}

void CCoopJoinGameScreen::Show() { CPopupScreenBase::Show(); }

void CCoopJoinGameScreen::Uninit() {
  CPopupScreenBase::Uninit();
  if (client) {
    delete client;
    client = 0;
  }
}

void CCoopJoinGameScreen::OnBack() {
  CPopupScreenBase::OnBack();
  if (popupState == 2 && children.empty()) {
    input->Reset();
    ClosePopup();
    Reset();
  }
}

void CCoopJoinGameScreen::OnCodeCancelled() {}

SGameScreenPacket *CCoopJoinGameScreen::GetGamePacket() {
  SGameScreenPacket *game = new SGameScreenPacket;
  int difficulty = other.difficulty;
  switch (difficulty) {
  case 0:
    game->modes.push_back("Default/Default.mode");
    game->modes.push_back("Modes/Coop.mode");
    game->modes.push_back("Difficulty/Easy.mode");
    break;
  case 1:
    game->modes.push_back("Default/Default.mode");
    game->modes.push_back("Modes/Coop.mode");
    game->modes.push_back("Difficulty/Medium.mode");
    break;
  case 2:
    game->modes.push_back("Default/Default.mode");
    game->modes.push_back("Modes/Coop.mode");
    game->modes.push_back("Difficulty/Hard.mode");
    break;
  case 3:
    game->modes.push_back("Default/Default.mode");
    game->modes.push_back("Modes/Coop.mode");
    game->modes.push_back("Difficulty/Impoppable.mode");
    break;
  default:
    game->modes.push_back("Default/Default.mode");
    game->modes.push_back("Modes/Coop.mode");
    game->modes.push_back("Difficulty/Medium.mode");
    break;
  }
  game->preferredMonkey.id = preferredMonkey.id;
  game->preferredMonkey.cycle = preferredMonkey.cycle;
  game->monkeyTeam.id = monkeyTeam.id;
  game->monkeyTeam.cycle = monkeyTeam.cycle;
  game->modes.push_back("Maps/" + track + ".mode");
  game->difficulty = difficulty;
  game->kind = 0;
  game->track = track;
  game->partner.name = other.name;
  game->partner.specialties = other.specialties;
  game->partner.specialtyLevels = other.specialtyLevels;
  game->partner.premiumUpgrades = other.premiumUpgrades;
  game->partner.labs = other.labs;
  game->partner.labValues = other.labValues;
  game->partner.unknowna0 = other.unknowne0;
  game->unknowna1 = false;
  game->inviteService = serviceKind;
  game->unknowna2 = other.unknown44;
  game->unknowna3 = other.unknown45;
  game->allowedTowers = other.allowedTowers;
  game->coop = true;
  game->side = isHost ? 0 : 1;
  return game;
}

void CCoopJoinGameScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (!button) return;
  if (button == closeButton) {
    Reset();
    input->Reset();
    ClosePopup();
  } else if (button->name == "Login") {
    for (Buttons::iterator i = buttons.begin(); i != buttons.end(); ++i) {
      if (i->second == button) {
        ChooseService(i->first);
        break;
      }
    }
  } else if (button->name == "GenericConfirmYes") {
    OpenURL(GetStoreURL());
  } else if (button->name == "ConfirmYes") {
    retries = true;
  }
}

void CCoopJoinGameScreen::ChooseService(int kind) {
  serviceKind = kind;
  CInviteService *service = GetInviteService(inviteServices, serviceKind);
  if (service) {
    if (serviceKind == INVITE_CODE) {
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowEnterCode), this));
    } else if (!service->IsConnected()) {
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowNotConnected), this));
    } else {
      client->Start();
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowWaiting), this));
    }
  }
}

void CCoopJoinGameScreen::ShowAvailableGames(int) {
  SCoopAvailableGameScreenData data;
  data.games = games;
  Add(CreateScreen("CoopAvailableGameScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CCoopJoinGameScreen::OnGamesFound(std::vector<std::string> ids) {
  games.clear();
  for (unsigned long i = 0; ids.size() > i; ++i) {
    if (CInviteService *service = GetInviteService(inviteServices, serviceKind)) games.push_back(service->GetGame(ids[i]));
  }
  if (!games.empty()) {
    HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowAvailableGames), this));
  } else if (searches >= 10) {
    HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowAvailableGames), this));
  } else {
    hasSearched = false;
    searchIn = 2;
    ++searches;
  }
}

void CCoopJoinGameScreen::SendPlayerInfo() {
  SSendingPlayerInfo info;
  info.type = 1;
  info.name = GetPlayerName(inviteServices);
  info.unknown60 = true;
  info.unknowne0 = systems->profile->unknown298;
  info.unlockedTowers = 0;
  for (unsigned long tower = 2; tower < 1 << 24; tower <<= 1) {
    if (systems->profile->IsTowerUnlocked(tower)) info.unlockedTowers |= tower;
  }
  info.specialties = systems->profile->GetSpecialtyList();
  for (unsigned i = 0; i < info.specialties.size(); ++i)
    info.specialtyLevels.push_back(systems->profile->GetSpecialtyLevel(info.specialties[i]));
  info.premiumUpgrades = systems->profile->GetPremiumUpgrades();
  info.labs = systems->profile->labs;
  for (unsigned i = 0; i < info.labs.size(); ++i) info.labValues.push_back(systems->profile->GetLabValue(info.labs[i]));
  SendNetworkEvent(info, queue);
  hasSentInfo = true;
}

void CCoopJoinGameScreen::StartGame() {
  hasStarted = true;
  SGameScreenPacket *game = GetGamePacket();
  STransitionScreenData data;
  data.screen = CreateScreen("GameScreen", CScreen::Instance()->device, systems);
  data.data = game;
  data.loader = dynamic_cast<ITransitionLoader *>(data.screen);
  screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  AfterTransition();
}

void CCoopJoinGameScreen::AskForUpdate(int) {
  SGenericConfirmationScreenData data;
  data.delegate = this;
  data.text = systems->loc->GetText(470, systems->loc->GetLanguage("en", true));
  data.title = systems->loc->GetText(469, systems->loc->GetLanguage("en", true));
  data.yes = systems->loc->GetText(94, 0);
  data.no = systems->loc->GetText(262, 0);
  Add(CreateScreen("GenericConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
  asksForUpdate = true;
}

void CCoopJoinGameScreen::ShowTimeout(int) {
  SConfirmationScreenData data;
  data.delegate = this;
  data.text = systems->loc->GetText(440, 0);
  data.title = systems->loc->GetText(441, 0);
  data.unknown40 = 0;
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -7, 0);
}

void CCoopJoinGameScreen::OnChildScreen(const std::string &name, bool opens) {
  if (opens) return;
  if (name == "ConfirmationScreen") {
    if (retries) {
      ShowAllButtons();
      client = new CLegacyMatchmakingClient_BTD5(queue, "");
      client->Start();
      lastState = 0;
      retries = false;
    } else {
      Reset();
      ClosePopup();
    }
  } else if (name == "CoopEnterCodeScreen") {
    ShowAllButtons();
  } else if (code == "") {
    Reset();
    ClosePopup();
  } else if (CInviteService *service = GetInviteService(inviteServices, toLeave.kind)) {
    ShowAllButtons();
    client->JoinGame(service->GetPlayerId(), code);
  } else {
    Reset();
    ClosePopup();
  }
}

void CCoopJoinGameScreen::On(CGameNetworkEvent<NETWORK_EVENT_1> *event, bool *stop) {
  other = *dynamic_cast<SSendingPlayerInfo *>(event->data);
  if (!isHost) {
    track = other.track;
    preferredMonkey.id = other.preferredMonkey;
    preferredMonkey.cycle = other.preferredMonkeyCycle;
    monkeyTeam.id = other.monkeyTeam;
    monkeyTeam.cycle = other.monkeyTeamCycle;
  }
  hasOtherInfo = true;
}

void CCoopJoinGameScreen::ShowEnterCode(int) {
  SCoopEnterCodeScreenData data;
  data.delegate = this;
  Add(CreateScreen("CoopEnterCodeScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CCoopJoinGameScreen::ShowWaiting(int) {
  for (Buttons::iterator i = buttons.begin(); i != buttons.end(); ++i) {
    if (i->second) RemoveObject(i->second);
  }
  RemoveObject(row);
  AddRow(waiting, unknown228);
  ShowAllButtons();
}

void CCoopJoinGameScreen::ShowNotConnected(int) {
  SConfirmationScreenData data;
  data.delegate = this;
  data.text = systems->loc->GetText(434, 0);
  data.title = systems->loc->GetText(444, 0);
  data.unknown40 = 1;
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -7, 0);
}

void CCoopJoinGameScreen::OnCodeEntered(const std::string &entered) {
  CInviteService *service = GetInviteService(inviteServices, serviceKind);
  if (service && serviceKind == INVITE_CODE) {
    enteredCode = entered;
    client->Start();
    client->JoinGame(service->GetPlayerId(), service->GetCodePrefix() + enteredCode);
    HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowWaiting), this));
  }
}

void CCoopJoinGameScreen::On(InviteCodeSetEvent *event, bool *stop) {
  client->Start();
  HideAllButtons(std::bind1st(std::mem_fun(&CCoopJoinGameScreen::ShowWaiting), this));
}
