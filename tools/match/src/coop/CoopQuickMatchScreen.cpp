// A co-op game with a stranger: the player ticks difficulties of the map and of the game, the host picks one of each. The class
// name and CheckMatchMaking are in the binary, the other names are ours.
// MATCH 0x62dadc _GLOBAL__sub_I_CoopQuickMatchScreen.cpp
// MATCH 0x62e168 _Z12GetStateTextRKj
// NEAR  0x62e18c _ZN21CCoopQuickMatchScreenC2EP19CGameSystemPointers
// MATCH 0x62e2c0 _ZN21CCoopQuickMatchScreenD2Ev
// MATCH 0x62e354 _ZThn392_N21CCoopQuickMatchScreenD1Ev
// MATCH 0x62e35c _ZThn1024_N21CCoopQuickMatchScreenD1Ev
// MATCH 0x62e364 _ZN21CCoopQuickMatchScreenD0Ev
// MATCH 0x62e37c _ZThn392_N21CCoopQuickMatchScreenD0Ev
// MATCH 0x62e398 _ZThn1024_N21CCoopQuickMatchScreenD0Ev
// NEAR  0x62e3b4 _ZN21CCoopQuickMatchScreen4InitEP11IScreenData
// MATCH 0x62f638 _ZN21CCoopQuickMatchScreen11UpdateInputERKf
// NEAR  0x62f63c _ZN21CCoopQuickMatchScreen6UpdateERKf
// MATCH 0x62fb3c _ZN21CCoopQuickMatchScreen16CheckMatchMakingERKf
// MATCH 0x630064 _ZN21CCoopQuickMatchScreen4ShowEv
// MATCH 0x630068 _ZN21CCoopQuickMatchScreen6UninitEv
// MATCH 0x630094 _ZN21CCoopQuickMatchScreen6OnBackEv
// MATCH 0x6300d8 _ZN21CCoopQuickMatchScreen13GetGamePacketEv
// MATCH 0x6308e0 _ZN21CCoopQuickMatchScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x630fc4 _ZThn392_N21CCoopQuickMatchScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x630fcc _ZN21CCoopQuickMatchScreen14SendPlayerInfoEv
// MATCH 0x631484 _ZN21CCoopQuickMatchScreen9StartGameEv
// MATCH 0x6315bc _ZN21CCoopQuickMatchScreen12AskForUpdateEi
// MATCH 0x631980 _ZN21CCoopQuickMatchScreen11ShowTimeoutEi
// MATCH 0x631b00 _ZN21CCoopQuickMatchScreen2OnEP17CGameNetworkEventIL17eNetworkEventType1EEPb
// MATCH 0x631b6c _ZThn1024_N21CCoopQuickMatchScreen2OnEP17CGameNetworkEventIL17eNetworkEventType1EEPb
// MATCH 0x631be8 _ZN21CCoopQuickMatchScreen14PickDifficultyEv
// MATCH 0x631f24 _ZN21CCoopQuickMatchScreen9PickTrackEv
// MATCH 0x6326ac _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv21CCoopQuickMatchScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x63275c _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv21CCoopQuickMatchScreeniEEEEviE6invokeERNS1_15function_bufferEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include <algorithm>
#include <functional>
#include <stdlib.h>
#define FLAG_FIND_BODY
#include "../bloon/json_wrapper.h"
#include "../hud/assert_reporter.h"
#include "../hud/font.h"
#include "../hud/menu_data.h"
#include "../hud/sprite_button.h"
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

class CCoopQuickMatchScreen : public CPopupScreenBase, public CObserver<CGameNetworkEvent<NETWORK_EVENT_1> > {
public:
  CCoopQuickMatchScreen(CGameSystemPointers *systems);
  virtual ~CCoopQuickMatchScreen();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void On(CGameNetworkEvent<NETWORK_EVENT_1> *event, bool *stop);

private:
  enum { FIRST_DIFFICULTY = 1, FIRST_MAP = 0x10000 };  // bits of gameTypes, one for each of the four
  typedef std::vector<CToggleButton *> Toggles;

  void CheckMatchMaking(const float &dt);
  SGameScreenPacket *GetGamePacket();
  void SendPlayerInfo();
  void StartGame();
  void AskForUpdate(int);
  void ShowTimeout(int);
  int PickDifficulty();
  const std::string PickTrack();
  void SetGameType(unsigned type, bool on) {
    if (on)
      gameTypes |= type;
    else
      gameTypes &= ~type;
  }
  void LeaveGame() {
    if (client) {
      delete client;
      client = 0;
    }
    queue->Disconnect(true);
  }

  CLegacyMatchmakingClient_BTD5 *client;           // +0x410
  int lastState;                                   // +0x418, not set by the constructor
  CTextObject *status;                             // +0x420
  CMainButton *playButton;                         // +0x428, not set by the constructor
  float timeLeft;                                  // +0x430, seconds
  Toggles mapToggles, difficultyToggles;           // +0x438
  bool isConnected, isSearching, hasStarted;        // +0x468
  bool hasSentInfo, hasOtherInfo, isHost;          // +0x46b
  std::string track;                               // +0x470
  int difficulty;                                  // +0x488, not set by the constructor
  unsigned gameTypes;                              // +0x48c
  bool asksForUpdate;                              // +0x490
  SSendingPlayerInfo other;                        // +0x498
  SLayout toggleLayout;                            // +0x5c0
};

int GetStateText(const unsigned &state) {
  static const int kTexts[] = {451, 452, 453, 454, 455, 456, 457, 458, 459, 460, 461, 462, 463, 464, 465, 466, 467};
  if (state < sizeof(kTexts) / sizeof(*kTexts)) return kTexts[state];
  return 468;
}

CCoopQuickMatchScreen::CCoopQuickMatchScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("CoopQuickMatchScreen", systems), client(0), status(0), timeLeft(-1), isConnected(false), isSearching(false),
      hasStarted(false), hasSentInfo(false), hasOtherInfo(false), isHost(false), gameTypes(0), asksForUpdate(false) {}

CCoopQuickMatchScreen::~CCoopQuickMatchScreen() {}

void CCoopQuickMatchScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_36");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30");
  toggleLayout.columns = 2;
  toggleLayout.at = Vec2(0, -15);
  layout.at = Vec2(0, 100);
  layout.columns = 3;
  layout.cell = Vec2(160, 60);
  toggleLayout.cell = Vec2(160, 30);
  style.sheet = "newshared";
  unknown1fc = true;
  unknown1fd = true;
  SetTitle(systems->loc->GetText(431, 0));
  AddCloseButton(1, "");
  CTextObject *mapTitle = new CTextObject(Vec2(0, 0), font, systems->loc->GetText(432, 0));
  mapTitle->SetColour(kColourWhite, 0);
  mapTitle->RefreshVertices();
  CTextObject *difficultyTitle = new CTextObject(Vec2(0, 0), font, systems->loc->GetText(433, 0));
  difficultyTitle->SetColour(kColourWhite, 0);
  difficultyTitle->RefreshVertices();
  CBasePositionableObject *toggles = new CBasePositionableObject;
  toggles->SetParent(content);
  AddRow(mapTitle, toggles);
  AddRow(difficultyTitle, toggles);
  style.iconSheet = "newshared";
  std::string names[] = {"MapDifficulty", "GameDifficulty", "MapDifficulty", "GameDifficulty",
                         "MapDifficulty", "GameDifficulty", "MapDifficulty", "GameDifficulty"};
  std::string texts[] = {systems->loc->GetText(1118, 0), systems->loc->GetText(1105, 0), systems->loc->GetText(1119, 0),
                         systems->loc->GetText(1106, 0), systems->loc->GetText(1120, 0), systems->loc->GetText(1107, 0),
                         systems->loc->GetText(1121, 0), systems->loc->GetText(1108, 0)};
  Toggles *lists[] = {&mapToggles, &difficultyToggles, &mapToggles, &difficultyToggles,
                      &mapToggles, &difficultyToggles, &mapToggles, &difficultyToggles};
  for (unsigned i = 0; i < 8; ++i) {
    CBasePositionableObject *cell = new CBasePositionableObject;
    AddRow(cell, toggles);
    if (texts[i] != "") {
      style.textAt = Vec2(25, 0);
      style.unknown5c = 1;
      CToggleButton *toggle = CreateToggle(cell, names[i], "newshared_box", "", "newshared_box_selected", texts[i], false, Vec2(0, 0), Vec2(0, 0));
      toggle->SetOn(i < 4);
      toggle->SetAnchor(1);
      toggle->SetTouchScale(Vec2(5, 1.3f));
      if (lists[i]) lists[i]->push_back(toggle);
      CTextObject *title = i & 1 ? difficultyTitle : mapTitle;
      toggle->MoveTo(RoundToInteger(Vec2(toggle->halfSize.x - title->halfSize.x, 0)));
    }
  }
  for (unsigned i = 0; i < mapToggles.size(); ++i) SetGameType(FIRST_MAP << i, mapToggles[i]->IsOn());
  for (unsigned i = 0; i < difficultyToggles.size(); ++i) SetGameType(FIRST_DIFFICULTY << i, difficultyToggles[i]->IsOn());
  style.unknown5c = 0;
  CBasePositionableObject *play = new CBasePositionableObject;
  AddRow(play, unknown228);
  style.iconSheet = "shared_sheet";
  style.unknown14 = Vec2(2, 0);
  playButton = new CMainButton(input, this, "Play", "", textures->GetSpriteInfoPtr(style.sheet, "newshared_button"),
                               textures->GetSpriteInfoPtr(style.iconSheet, "new_icon_shared"), style);
  playButton->SetParent(play);
  LayoutRow(toggleLayout, toggles);
  LayoutRow(layout, unknown228);
  CObserver<CGameNetworkEvent<NETWORK_EVENT_1> >::Observe(systems->events);
  client = new CLegacyMatchmakingClient_BTD5(queue, "");
  SetNetworkEventsEnabled(true);
}

void CCoopQuickMatchScreen::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CCoopQuickMatchScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  unsigned types = gameTypes;
  bool noMap = true, noDifficulty = true;
  for (unsigned i = 0; i < mapToggles.size(); ++i) {
    if ((types & (FIRST_MAP << i)) != 0) noMap = false;
  }
  for (unsigned i = 0; i < difficultyToggles.size(); ++i) {
    if ((types & (FIRST_DIFFICULTY << i)) != 0) noDifficulty = false;
  }
  if (noMap || noDifficulty) {
    playButton->SetDisabled(true);
    playButton->SetLooksEnabled(false);
  } else {
    playButton->SetDisabled(false);
    playButton->SetLooksEnabled(true);
  }
  if (popupState == 2) CheckMatchMaking(dt);
}

void CCoopQuickMatchScreen::CheckMatchMaking(const float &dt) {
  if (!client) return;
  if (status) {
    status->SetText(systems->loc->GetText(GetStateText(client->state), 0));
    status->SetColour(kColourWhite, 0);
  }
  switch (client->state) {
  case CLegacyMatchmakingClient_BTD5::INVITING: client->FindStranger(gameTypes, systems->profile->level); break;
  case CLegacyMatchmakingClient_BTD5::CONNECTED:
  case CLegacyMatchmakingClient_BTD5::STATE_16: {
    CNetworkMessage message;
    if (client->Receive(message)) {
      LegacyNet::CGameEventNetworkMessage event("");
      if (event.Decode(message))
        NetworkMessageTranslator(systems->events, event);
      else
        NKAssertReporter::Instance().Report("Game/Screens/Generic/Menu/CoopQuickMatchScreen.cpp",
                                            "void CCoopQuickMatchScreen::CheckMatchMaking(const GameTime &)", 544,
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
        if (!isHost) SendPlayerInfo();
      }
    } else if (hasOtherInfo && !hasSentInfo && isHost) {
      SendPlayerInfo();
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
    case CLegacyMatchmakingClient_BTD5::STATE_7: timeLeft = 60; break;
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
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopQuickMatchScreen::AskForUpdate), this));
    } else if (!Find("GenericConfirmationScreen")) {
      OnBack();
      return;
    }
  }
  if (timeLeft >= 0) {
    timeLeft -= dt;
    if (timeLeft <= 0) {
      LeaveGame();
      timeLeft = -1;
      HideAllButtons(std::bind1st(std::mem_fun(&CCoopQuickMatchScreen::ShowTimeout), this));
    }
  }
}

void CCoopQuickMatchScreen::Show() { CPopupScreenBase::Show(); }

void CCoopQuickMatchScreen::Uninit() {
  CPopupScreenBase::Uninit();
  if (client) {
    delete client;
    client = 0;
  }
}

void CCoopQuickMatchScreen::OnBack() {
  if (popupState == 2) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

SGameScreenPacket *CCoopQuickMatchScreen::GetGamePacket() {
  SGameScreenPacket *game = new SGameScreenPacket;
  int chosen = difficulty;
  switch (chosen) {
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
  game->modes.push_back("Maps/" + track + ".mode");
  game->difficulty = chosen;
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
  game->unknowna2 = false;
  game->unknowna3 = false;
  game->coop = true;
  game->side = isHost ? 0 : 1;
  return game;
}

void CCoopQuickMatchScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (!button) return;
  if (button->name == "Play" && !isSearching) {
    isSearching = true;
    client->Start();
    playButton->SetDisabled(true);
    playButton->visible = false;
    CBasePositionableObject *waiting = new CBasePositionableObject;
    waiting->SetParent(playButton->GetParent());
    waiting->MoveTo(playButton->GetPosition());
    CSpinner *spinner = new CSpinner(textures->GetSpriteInfoPtr("newshared", "newshared_loading_spinner"), 0.05f, 30);
    spinner->SetParent(waiting);
    spinner->SetRGB((unsigned char)173, (unsigned char)255, (unsigned char)0, 4);
    spinner->SetScaleX(-1);
    boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30");
    status = new CTextObject(Vec2(0, 0), font, "");
    status->SetParent(waiting);
    status->MoveTo(Vec2(0, spinner->halfSize.y + status->halfSize.y + 15));
    status->SetColour(kColourWhite, 0);
  } else if (button == closeButton) {
    input->Reset();
    ClosePopup();
    LeaveGame();
  } else if (button->name == "ConfirmYes") {
    client = new CLegacyMatchmakingClient_BTD5(queue, "");
    client->Start();
    lastState = 0;
    ShowAllButtons();
  } else if (button->name == "ConfirmNo") {
    OnBack();
  } else if (button->name == "GenericConfirmYes") {
    OpenURL(GetStoreURL());
  } else if (!isSearching) {
    if (CToggleButton *toggle = dynamic_cast<CToggleButton *>(button)) {
      toggle->SetOn(!toggle->IsOn());
      if (button->name == "MapDifficulty") {
        Toggles::iterator i = std::find(mapToggles.begin(), mapToggles.end(), toggle);
        if (i != mapToggles.end()) {
          unsigned index = i - mapToggles.begin();
          bool on = toggle->IsOn();
          SetGameType(FIRST_MAP << index, on);
        }
      } else if (button->name == "GameDifficulty") {
        Toggles::iterator i = std::find(difficultyToggles.begin(), difficultyToggles.end(), toggle);
        if (i != difficultyToggles.end()) {
          unsigned index = i - difficultyToggles.begin();
          bool on = toggle->IsOn();
          SetGameType(FIRST_DIFFICULTY << index, on);
        }
      }
    }
  }
}

void CCoopQuickMatchScreen::SendPlayerInfo() {
  SSendingPlayerInfo info;
  info.type = 1;
  info.gameTypes = gameTypes;
  info.name = GetPlayerName(inviteServices);
  info.unknown60 = false;
  info.unknowne0 = systems->profile->unknown298;
  info.unlockedTowers = 0;
  for (unsigned long tower = 2; tower < 1 << 24; tower <<= 1) {
    if (systems->profile->IsTowerUnlocked(tower)) info.unlockedTowers |= tower;
  }
  if (isHost) {
    track = PickTrack();
    difficulty = PickDifficulty();
    info.track = track;
    info.difficulty = difficulty;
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

void CCoopQuickMatchScreen::StartGame() {
  hasStarted = true;
  SGameScreenPacket *game = GetGamePacket();
  STransitionScreenData data;
  data.screen = CreateScreen("GameScreen", CScreen::Instance()->device, systems);
  data.data = game;
  data.loader = dynamic_cast<ITransitionLoader *>(data.screen);
  screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  AfterTransition();
}

void CCoopQuickMatchScreen::AskForUpdate(int) {
  SGenericConfirmationScreenData data;
  data.delegate = this;
  data.text = systems->loc->GetText(470, systems->loc->GetLanguage("en", true));
  data.title = systems->loc->GetText(469, systems->loc->GetLanguage("en", true));
  data.yes = systems->loc->GetText(94, 0);
  data.no = systems->loc->GetText(262, 0);
  Add(CreateScreen("GenericConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
  asksForUpdate = true;
}

void CCoopQuickMatchScreen::ShowTimeout(int) {
  SConfirmationScreenData data;
  data.delegate = this;
  data.text = systems->loc->GetText(440, 0);
  data.title = systems->loc->GetText(441, 0);
  data.unknown40 = 0;
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -7, 0);
}

void CCoopQuickMatchScreen::On(CGameNetworkEvent<NETWORK_EVENT_1> *event, bool *stop) {
  other = *dynamic_cast<SSendingPlayerInfo *>(event->data);
  if (!isHost) {
    track = other.track;
    difficulty = other.difficulty;
  }
  hasOtherInfo = true;
}

// One that both players ticked, easy if there is none.
int CCoopQuickMatchScreen::PickDifficulty() {
  std::vector<int> both;
  unsigned types = gameTypes & other.gameTypes & 0xffff;
  for (unsigned i = 0; i < 4; ++i) {
    if (types & (FIRST_DIFFICULTY << i)) both.push_back(i);
  }
  if (both.empty()) return 0;
  return both[rand() % both.size()];
}

// One of coop_tracklist.json that both players ticked and whose towers they both have.
const std::string CCoopQuickMatchScreen::PickTrack() {
  std::vector<std::string> both;
  CJSONWrapper json(files);
  json_spirit::mObject file = json.ReadObject("Assets/JSON/coop_tracklist.json");
  JSON_PropertyReader reader;
  reader.SetObject(file);
  json_spirit::mArray tracks;
  reader.Read(tracks, "Tracks");
  unsigned types = (gameTypes & other.gameTypes) >> 16;
  unsigned long theirTowers = other.unlockedTowers;
  for (size_t i = 0; i < tracks.size(); ++i) {
    reader.SetArray(tracks);
    json_spirit::mArray json;
    reader.ReadElement(json, i);
    reader.SetArray(json);
    std::string id;
    int map = 0;
    reader.ReadElement(map, 0);
    if (types >> map & 1) {
      std::vector<std::string> towers;
      reader.TryReadElement(towers, 7);
      bool can = true;
      for (unsigned t = 0; t < towers.size(); ++t) {
        unsigned long tower = systems->towerFactory->Find(0, towers[t]);
        if (!systems->profile->IsTowerUnlocked(tower) || !(tower & theirTowers)) {
          can = false;
          break;
        }
      }
      if (can) {
        reader.ReadElement(id, 1);
        both.push_back(id);
      }
    }
  }
  if (!both.empty()) return both[rand() % both.size()];
  return "z_factor";  // sic, the map is z_factory
}
