// The panel after the difficulty: Fast Track, Reverse, Classic and Play. It finishes SGameScreenPacket and opens the game.
// MATCH 0x6502ec _ZN20CGameModeAddonScreenC2EP19CGameSystemPointers
// MATCH 0x6503c4 _ZN20CGameModeAddonScreen16CreateModeButtonENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_S6_S6_4Vec2
// MATCH 0x650618 _ZN20CGameModeAddonScreen12CreateButtonENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_S6_S6_4Vec2
// MATCH 0x650938 _ZN20CGameModeAddonScreenD2Ev
// MATCH 0x6509a8 _ZThn392_N20CGameModeAddonScreenD1Ev
// MATCH 0x650a1c _ZN20CGameModeAddonScreenD0Ev
// MATCH 0x650a94 _ZThn392_N20CGameModeAddonScreenD0Ev
// MATCH 0x650a9c _ZN20CGameModeAddonScreen6UninitEv
// MATCH 0x650af0 _ZN20CGameModeAddonScreen3vf2Ev
// NEAR  0x650c80 _ZN20CGameModeAddonScreen4InitEP11IScreenData
// MATCH 0x653b34 _ZN20CGameModeAddonScreen11UpdateMoneyEv
// MATCH 0x653d98 _ZN20CGameModeAddonScreen12GetMoneyTextEjb
// MATCH 0x65403c _ZN20CGameModeAddonScreen15UpdateFixedStepERKf
// MATCH 0x654040 _ZN20CGameModeAddonScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6549f4 _ZN20CGameModeAddonScreen4PlayEiibb
// MATCH 0x654d20 _ZN20CGameModeAddonScreen8OpenShopEi
// MATCH 0x654ddc _ZN20CGameModeAddonScreen16OpenBuyFastTrackEi
// MATCH 0x65528c _ZThn392_N20CGameModeAddonScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x655294 _ZN20CGameModeAddonScreen4vf18ERK9STimeStep
// MATCH 0x655298 _ZN20CGameModeAddonScreen4vf10Ev
// MATCH 0x65537c _ZN20CGameModeAddonScreen12FinishPacketEiibb
// MATCH 0x6556ac _ZN20CGameModeAddonScreen8OpenCoopEi
// MATCH 0x655768 _ZN20CGameModeAddonScreen15GetExtremeMoneyEv
// MATCH 0x655980 _ZN20CGameModeAddonScreen8GetMoneyEv
// MATCH 0x655bcc _ZN20CGameModeAddonScreen13OnChildClosedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x655d24 _ZN30SCoopHostPrivateGameScreenDataD0Ev
// MATCH 0x655d28 _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv20CGameModeAddonScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x655dd8 _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv20CGameModeAddonScreeniEEEEviE6invokeERNS1_15function_bufferEi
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

#define ADDON_FILE "Game/Screens/Generic/Menu/GameModeAddonScreen.cpp"

class CMultipliers {
public:
  static CMultipliers *Get();  // 0x435530
  float Find(int kind);        // 0x43594c, 101 = Monkey Money
};
struct SConfirmationScreenData : public IScreenData {
  SConfirmationScreenData(IButtonDelegate *d, const std::string &a, const std::string &b)
      : delegate(d), text(b), title(a), unknown40(0), unknown48(0), unknown50(0) {}
  virtual ~SConfirmationScreenData() {}
  IButtonDelegate *delegate;
  std::string text, title;                         // +0x10, which is which is a guess
  void *unknown40, *unknown48;
  int unknown50;
};
struct SCoopHostPrivateGameScreenData : public IScreenData {
  SCoopHostPrivateGameScreenData(SGameScreenPacket *p) : packet(p) {}
  SGameScreenPacket *packet;
};

class CGameModeAddonScreen : public CPopupScreenBase {
public:
  enum EMode { NORMAL, APOPALYPSE, DEFLATION, SANDBOX };
  static const int kFastTrackPrice = 3000;
  static const unsigned kAddonRank = 10;           // for Reverse and Classic
  static const unsigned long kClassicTowers = 0xa408ee;  // one bit per type, those of the first game
  CGameModeAddonScreen(CGameSystemPointers *systems);  // 0x6502ec
  virtual ~CGameModeAddonScreen();                 // 0x650938
  virtual void vf2();                              // 0x650af0, loads what it shows
  virtual void Init(IScreenData *data);            // 0x650c80
  virtual void Uninit();                           // 0x650a9c
  virtual void vf10();                             // 0x655298, the back key
  virtual void OnChildClosed(const std::string &name, bool unknown);  // 0x655bcc
  virtual void UpdateFixedStep(const float &dt);   // 0x65403c
  virtual void vf18(const STimeStep &step);                             // 0x655294
  virtual CMainButton *CreateButton(std::string name, std::string sheet, std::string icon, std::string text, Vec2 at);  // 0x650618
  virtual CMainButton *CreateModeButton(std::string name, std::string icon, std::string unknown3, std::string text, Vec2 at);  // 0x6503c4
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x654040

  void UpdateMoney();                              // 0x653b34
  std::string GetMoneyText(unsigned money, bool dollar);  // 0x653d98
  void Play(int difficulty, int kind, bool reverse, bool classic);  // 0x6549f4
  void OpenShop(int);                              // 0x654d20
  void OpenBuyFastTrack(int);                      // 0x654ddc
  void OpenConfirmation(int);                      // 0x6550ac, there is a saved game
  SGameScreenPacket *FinishPacket(int difficulty, int kind, bool reverse, bool classic);  // 0x65537c
  void OpenCoop(int);                              // 0x6556ac
  unsigned GetExtremeMoney();                      // 0x655768
  unsigned GetMoney();                             // 0x655980

  CMainButton *modeButton;                         // +0x400
  CMainButton *play, *fastTrack, *reverse, *classic;
  CTextObject *description;                        // +0x428
  CTextObject *fastTrackPrice;                     // +0x430
  CSprite *fastTrackLamp, *fastTrackLight;         // +0x438
  CTextObject *reverseRank;                        // +0x448
  CSprite *reverseLamp, *reverseLight, *reverseDark;  // +0x450
  CTextObject *classicRank;                        // +0x468
  CSprite *classicLamp, *classicLight, *classicDark;  // +0x470
  int buying;                                      // +0x488, 1 = Fast Track
  CBaseButton *debugButton;                        // +0x490
  CTextObject *extremeText;                        // +0x498
  unsigned money;                                  // +0x4a0
  bool extreme, coop, mastery;                     // +0x4a4
  int masteryLevel;                                // +0x4a8
  bool saveExists;                                 // +0x4ac, a game to go on with
  bool starting;                                   // +0x4ad
  std::string pendingButton;                       // +0x4b0, clicked before the question
  std::vector<int> transitions;                    // +0x4c8
  std::string track;                               // +0x4e0
  void *unknown4f8;
  SGameScreenPacket *packet;                       // +0x500
};

CGameModeAddonScreen::CGameModeAddonScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("GameModeAddonScreen", systems), modeButton(0), play(0), fastTrack(0), reverse(0), classic(0), description(0),
      fastTrackPrice(0), fastTrackLamp(0), fastTrackLight(0), debugButton(0), extremeText(0), money(0), extreme(false), coop(false), mastery(false), masteryLevel(0), starting(false), unknown4f8(0) {
  flags |= 8;
}

CMainButton *CGameModeAddonScreen::CreateModeButton(std::string name, std::string icon, std::string unknown3, std::string text,
                                                    Vec2 at) {
  std::string shown;
  if (systems->loc->Find(text, 0))
    shown = systems->loc->GetText(text, 0).c_str();
  else
    shown = name;  // the menu before this one uses the text here
  return CPopupScreenBase::CreateModeButton(name, icon, unknown3, shown, at);
}

CMainButton *CGameModeAddonScreen::CreateButton(std::string name, std::string sheet, std::string icon, std::string text, Vec2 at) {
  std::string shown;
  if (systems->loc->Find(text, 0))
    shown = systems->loc->GetText(text, 0).c_str();
  else
    shown = name;  // the menu before this one uses the text here
  CMainButton *button = CPopupScreenBase::CreateButton(name, sheet, icon, shown, at);
  button->SetLockSprite(2, systems->textures->GetSpriteInfoPtr("map_select", "large_cross"), Vec2(0, 0));
  return button;
}

CGameModeAddonScreen::~CGameModeAddonScreen() {
  if (debugButton) {
    delete debugButton;
    debugButton = 0;
  }
}

void CGameModeAddonScreen::Uninit() {
  CPopupScreenBase::Uninit();
  for (unsigned i = 0; i < transitions.size(); i++) sequencer->DeleteTransition(transitions[i]);
}

void CGameModeAddonScreen::vf2() {
  StartUsingAsset(CAssetBag::TEXTURE, "map_select");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_black_stroke");
}

void CGameModeAddonScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> large = fonts->Get("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> small = fonts->Get("oetztype_24_black_stroke");
  boost::shared_ptr<CFont> tiny = fonts->Get("oetztype_22_black_stroke");
  unknown1fc = true;
  unknown1fd = true;
  layout.cell = Vec2(110, 80);
  layout.at = Vec2(0, 0);
  style.sheet = "map_select";
  style.iconSheet = "map_select";
  style.textAt = Vec2(0, 35);
  style.font = small;

  SGameModeAddonScreenPacket *given = static_cast<SGameModeAddonScreenPacket *>(data);
  packet = given->packet;
  track = packet->track;
  extreme = given->extreme;
  coop = given->coop;
  mastery = given->mastery;
  masteryLevel = given->masteryLevel;
  bool canFastTrack = packet->kind != DEFLATION && packet->kind != SANDBOX && !extreme && !coop && !mastery;
  if (canFastTrack && systems->profile->fastTrackOn)
    packet->fastTrack = true;
  else
    packet->fastTrack = false;
  if (systems->profile->reverseOn) packet->reverse = true;
  if (systems->profile->classicOn) packet->classic = true;
  packet->mastery = mastery;
  packet->masteryLevel = masteryLevel;
  UpdateMoney();

  style.textAt = Vec2(0, -35);
  std::string about;
  float x = layout.cell.x * -1.5f;
  switch (packet->kind) {
  case NORMAL:
    switch (packet->unknown8) {
    case 0:
      modeButton = CreateModeButton("Easy", "easy_icon", "", "LOC_GM_Easy", Vec2(x, -50));
      about = loc->GetText(0x57e, 0);
      break;
    case 1:
      modeButton = CreateModeButton("Medium", "medium_icon", "", "LOC_GM_Medium", Vec2(x, -50));
      about = loc->GetText(0x57f, 0);
      break;
    case 2:
      modeButton = CreateModeButton("Hard", "hard_icon", "", "LOC_GM_Hard", Vec2(x, -50));
      about = loc->GetText(0x580, 0);
      break;
    case 3:
      modeButton = CreateModeButton("Impoppable", "impoppable_icon", "", "LOC_GM_Impoppable", Vec2(x, -50));
      about = loc->GetText(0x581, 0);
      break;
    }
    break;
  case APOPALYPSE:
    modeButton = CreateModeButton("Apopalypse", "apopalypse_icon", "", "LOC_GM_Apopolypse", Vec2(x, -50));
    about = loc->GetText(0x582, 0);
    break;
  case DEFLATION:
    modeButton = CreateModeButton("Deflation", "deflation_icon", "", "LOC_GM_Deflation", Vec2(x, -50));
    about = loc->GetText(0x583, 0);
    break;
  case SANDBOX:
    modeButton = CreateModeButton("Sandbox", "sandbox_icon", "", "LOC_GM_Sandbox", Vec2(x, -50));
    about = loc->GetText(0x584, 0);
    break;
  default:
    modeButton = CreateModeButton("UNHANDLED", "easy_icon", "", "UNHANDLED", Vec2(x, -50));
    about = loc->GetText(0x57e, 0);
    break;
  }
  if (!about.empty()) {
    description = new CTextObject(Vec2(-layout.cell.x, -50), small, about);
    description->SetWrap(310, true);
    description->SetAnchor(1, 0);
    AddRow(description, 0);
  }

  x = layout.cell.x * -1.5f;
  style.textAt = Vec2(0, 35);
  buying = 0;
  style.sheet = "newshared";
  fastTrack = CreateButton("FastTrack", "newshared_button", "fast_tracks_icon", "LOC_CHOOSE_GAME_FastTrack", Vec2(x, 48));
  fastTrackLamp = new CSprite(Vec2(20, -8), textures->GetSpriteInfoPtr("newshared", "newshared_button_light"), false);
  fastTrack->AddChild(fastTrackLamp);
  CSprite *dark = new CSprite(Vec2(15, -15), textures->GetSpriteInfoPtr("newshared", "newshared_lightOFF_small"), false);
  fastTrackLamp->AddChild(dark);
  fastTrackLight = new CSprite(Vec2(15, -15), textures->GetSpriteInfoPtr("newshared", "newshared_lightON_small"), false);
  fastTrackLamp->AddChild(fastTrackLight);
  fastTrack->SetLocked(1, !canFastTrack);
  static_cast<CBaseButton *>(fastTrack)->SetDisabled(!canFastTrack);

  x += layout.cell.x;
  reverse = CreateButton("Reverse", "newshared_button", "reverse_tracks_icon", "LOC_CHOOSE_GAME_Reverse", Vec2(x, 48));
  reverseLamp = new CSprite(Vec2(20, -8), textures->GetSpriteInfoPtr("newshared", "newshared_button_light"), false);
  reverse->AddChild(reverseLamp);
  reverseDark = new CSprite(Vec2(15, -15), textures->GetSpriteInfoPtr("newshared", "newshared_lightOFF_small"), false);
  reverseLamp->AddChild(reverseDark);
  reverseLight = new CSprite(Vec2(15, -15), textures->GetSpriteInfoPtr("newshared", "newshared_lightON_small"), false);
  reverseLamp->AddChild(reverseLight);

  x += layout.cell.x;
  classic = CreateButton("Classic", "newshared_button", "classic_icon", "LOC_CHOOSE_GAME_Classic", Vec2(x, 48));
  classicLamp = new CSprite(Vec2(20, -8), textures->GetSpriteInfoPtr("newshared", "newshared_button_light"), false);
  classic->AddChild(classicLamp);
  classicDark = new CSprite(Vec2(15, -15), textures->GetSpriteInfoPtr("newshared", "newshared_lightOFF_small"), false);
  classicLamp->AddChild(classicDark);
  classicLight = new CSprite(Vec2(15, -15), textures->GetSpriteInfoPtr("newshared", "newshared_lightON_small"), false);
  classicLamp->AddChild(classicLight);

  x += layout.cell.x;
  style.unknown14 = Vec2(3, 0);
  play = CreateButton("Play", "newshared_button", "play_icon", "LOC_CHOOSE_GAME_Play", Vec2(x, 48));
  SetTitle(systems->loc->GetText(0x1e6, 0));
  AddCloseButton(1, "GameModeAddOn_Close");

  if (extreme) {
    extremeText = new CTextObject(Vec2(0, 0), large, loc->GetText(0x1ee, 0));
    extremeText->SetAnchor(0, 3);
    extremeText->SetPosition(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2 + 20));
    AddOnTop(extremeText, 0, true, true);
    CTextObject *text = new CTextObject(Vec2(0, 0), small, loc->GetText(0x1ef, 0));
    text->SetColour(CColour::kGreen, 0);
    text->SetPosition(Vec2(0, 27));
    text->SetParent(extremeText);
    CSprite *icon = AddIcon(text, RoundHalfUp(Vec2(-text->halfWidth, 0)), "map_select", "money_icon", 0, 0);
    icon->SetLayer(2);
    text = new CTextObject(Vec2(0, 0), small, loc->GetText(0x1f0, 0));
    text->SetColour(CColour::kBlue, 0);
    text->SetPosition(Vec2(0, 41));
    text->SetParent(extremeText);
  }

  if (packet->kind == NORMAL) {
    if (!extreme) modeButton->AddSprite(textures->GetSpriteInfoPtr("map_select", "money_icon"), 0, 0, Vec2(-8, 48));
    modeButton->AddText(tiny, systems->loc->GetText(0x1e7, 0), Vec2(0, 32), CColour::kGold);
    modeButton->AddText(tiny, GetMoneyText(money, !extreme), Vec2(extreme ? 0 : 10, 48), extreme ? CColour::kBlue : CColour::kMoney);
    int reward = packet->unknown1a0;
    if (reward) {
      std::string id = systems->profile->collectEvent;
      CBTD5SpecialEvents::CollectibleEvent *event =
          dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(CSpecialEvents::Get()->FindById(id));
      if (!event) {
        Problem(0, "Collectible event not found!!!", ADDON_FILE, __PRETTY_FUNCTION__, 0x171);
      } else {
        std::string file = "map_reward_1_icon.json";
        std::string path = event->layout + file;
        if (systems->files->Exists(path, systems->files->assets)) {
          CCompoundSprite *sprite =
              new CCompoundSprite(Vec2(-8, 71), systems->textures->GetCompoundSprite(event->layout, file, true), 0);
          modeButton->AddChild(sprite);
        }
        std::string count = StringHelper::Format("x%d", reward);
        modeButton->AddText(tiny, count, Vec2(10, 71), CColour::kReward);
      }
    }
    modeButton->unknownec = false;
    modeButton->unknowned = false;
  }

  if (!systems->profile->fastTrack && ((fastTrack != 0) & canFastTrack)) {
    fastTrack->SetColour(CColour::kGrey, 4);
    fastTrack->SetLocked(1, true);
    std::string price = "$" + FormatNumber(kFastTrackPrice, loc->GetText(2, 0));
    fastTrackPrice = new CTextObject(Vec2(0, 0), small, price);
    fastTrackPrice->SetAnchor(0, 3);
    fastTrackPrice->SetY(13);
    fastTrackPrice->SetColour(CColour::kMoney, 0);
    fastTrack->AddSprite(textures->GetSpriteInfoPtr("map_select", "money_icon"), 0, 0, Vec2(-24, 18));
    fastTrack->AddChild(fastTrackPrice);
    fastTrackLamp->visible = false;
    fastTrackLight->visible = false;
  } else {
    fastTrack->SetLocked(1, false);
    if (!canFastTrack) {
      fastTrack->SetLocked(2, true);
      fastTrackLight->visible = false;
      packet->fastTrack = false;
    } else {
      if (fastTrack) {
        if (!packet->fastTrack) {
          fastTrack->SetColour(CColour::kOff, 4);
          fastTrackLight->visible = false;
        } else {
          fastTrack->SetColour(CColour(255, 255, 255, 255), 4);
          fastTrackLight->visible = true;
        }
      }
      fastTrack->SetLocked(2, false);
    }
  }
  if (systems->profile->rank < kAddonRank) {
    if (reverse) {
      reverse->SetColour(CColour::kGrey, 4);
      reverse->SetLocked(1, true);
      std::string text = StringHelper::Format(loc->GetText(0x1a1, 0), 10);
      reverseRank = new CTextObject(Vec2(0, 0), small, text);
      reverseRank->SetAnchor(0, 3);
      reverseRank->SetY(13);
      reverse->AddChild(reverseRank);
      reverseLamp->visible = false;
      reverseLight->visible = false;
    }
  } else if (reverse) {
    if (!packet->reverse) {
      reverse->SetColour(CColour::kOff, 4);
      reverseLight->visible = false;
    } else {
      reverse->SetColour(CColour(255, 255, 255, 255), 4);
      reverseLight->visible = true;
    }
  }
  if (systems->profile->rank < kAddonRank) {
    if (classic) {
      classic->SetColour(CColour::kGrey, 4);
      classic->SetLocked(1, true);
      std::string text = StringHelper::Format(loc->GetText(0x1a1, 0), 10);
      classicRank = new CTextObject(Vec2(0, 0), small, text);
      classicRank->SetAnchor(0, 3);
      classicRank->SetY(13);
      classic->AddChild(classicRank);
      classicLamp->visible = false;
      classicLight->visible = false;
    }
  } else if (classic) {
    if (!packet->classic) {
      classic->SetColour(CColour::kOff, 4);
      classicLight->visible = false;
    } else {
      classic->SetColour(CColour(255, 255, 255, 255), 4);
      classicLight->visible = true;
    }
  }
  std::string save = "Game.save";
  saveExists = systems->files->Exists(save, systems->files->policy);
}

void CGameModeAddonScreen::UpdateMoney() {
  if (!extreme)
    money = GetMoney();
  else
    money = GetExtremeMoney();
  std::string name = coop ? GetCoopTrackName(track) : track;
  if (mastery) name = GetMasteryTrackName(track);
  if (systems->profile->GetTrack(name)) {
    const float part = !extreme ? kRepeatMoney : kRepeatXP;
    CPlayerProfile::Medals *medals = systems->profile->GetTrack(name);
    if (medals->easy && packet->unknown8 == 0) money = part * money;
    if (medals->medium && packet->unknown8 == 1) money = part * money;
    if (medals->hard && packet->unknown8 == 2) money = part * money;
    if (medals->impoppable && packet->unknown8 == 3) money = part * money;
  }
}

std::string CGameModeAddonScreen::GetMoneyText(unsigned money, bool dollar) {
  if (dollar) return "$" + FormatNumber(money, loc->GetText(2, 0));
  return FormatNumber(StringHelper::Format("%lu", money), loc->GetText(2, 0)) + loc->GetText(0xc58, 0);
}

void CGameModeAddonScreen::UpdateFixedStep(const float &dt) { CPopupScreenBase::UpdateFixedStep(dt); }

void CGameModeAddonScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "GameModeAddOn_Close") {
    touch->Reset();
    ClosePopup();
    return;
  } else if (debugButton == button && button->name == "MonkeyMoney") {
    systems->profile->GiveMonkeyMoney(100, false);
    systems->profile->SaveTo(files, true, true);
    return;
  } else if (debugButton == button && button->name == "Chest") {
    return;
  } else if (button->name == "ConfirmYes") {
    saveExists = false;
    Play(packet->unknown8, packet->kind, packet->reverse, packet->classic);
    return;
  } else if (button->name == "ConfirmNo") {
    pendingButton = "";
    return;
  } else if (button->name == "BuyYes") {
    if (buying == 1) {
      if (systems->profile->SpendMonkeyMoney(kFastTrackPrice, "Fast Track Mode", "in_frontend")) {
        systems->profile->fastTrack = true;
        systems->profile->SaveTo(files, true, true);
        fastTrack->SetLocked(1, false);
        if (fastTrackPrice) fastTrackPrice->visible = false;
        fastTrackLamp->visible = true;
        systems->events->Dispatch(new CMonkeyMoneyUpdated(systems->profile->monkeyMoney));
        CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
        popup->ClosePopup();
        buying = 0;
      } else {
        CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
        popup->HideAllButtons(std::bind1st(std::mem_fun(&CGameModeAddonScreen::OpenShop), this));
      }
    }
    return;
  } else if (button->name == "BuyNo") {
    buying = 0;
    return;
  }

  if (button->name == "FastTrack" && !systems->profile->fastTrack && packet->kind != DEFLATION && packet->kind != SANDBOX && !extreme) {
    HideAllButtons(std::bind1st(std::mem_fun(&CGameModeAddonScreen::OpenBuyFastTrack), this));
    return;
  }
  if (button->name == "FastTrack") {
    packet->fastTrack = !packet->fastTrack;
    if (!packet->fastTrack) {
      systems->profile->fastTrackOn = false;
      fastTrack->SetColour(CColour::kGrey, 4);
      fastTrackLight->visible = false;
    } else {
      systems->profile->fastTrackOn = true;
      fastTrack->SetColour(CColour(255, 255, 255, 255), 4);
      fastTrackLight->visible = true;
    }
  } else if (button->name == "Reverse") {
    if (systems->profile->rank >= kAddonRank) {
      packet->reverse = !packet->reverse;
      if (!packet->reverse) {
        systems->profile->reverseOn = false;
        reverse->SetColour(CColour::kGrey, 4);
        reverseLight->visible = false;
      } else {
        systems->profile->reverseOn = true;
        reverse->SetColour(CColour(255, 255, 255, 255), 4);
        reverseLight->visible = true;
      }
    }
  } else if (button->name == "Classic") {
    if (systems->profile->rank >= kAddonRank) {
      packet->classic = !packet->classic;
      if (!packet->classic) {
        systems->profile->classicOn = false;
        classic->SetColour(CColour::kGrey, 4);
        classicLight->visible = false;
      } else {
        systems->profile->classicOn = true;
        classic->SetColour(CColour(255, 255, 255, 255), 4);
        classicLight->visible = true;
      }
    }
  } else if (button->name == "Play") {
    if (saveExists && packet->kind != SANDBOX && !coop) {
      pendingButton = button->name;
      HideAllButtons(std::bind1st(std::mem_fun(&CGameModeAddonScreen::OpenConfirmation), this));
      return;
    }
    Play(packet->unknown8, packet->kind, packet->reverse, packet->classic);
  } else if (button->name == "ConfirmOk") {
    starting = false;
  }
}

void CGameModeAddonScreen::Play(int difficulty, int kind, bool reverse, bool classic) {
  starting = true;
  std::string what = "Extreme Map: " + track;
  if (extreme) {
    if (!systems->profile->SpendMonkeyMoney(50, what, "in_frontend")) {
      HideAllButtons(std::bind1st(std::mem_fun(&CGameModeAddonScreen::OpenShop), this));
      touch->Reset();
      return;
    }
    if (extreme) systems->profile->SaveTo(files, true, true);
  }
  packet = FinishPacket(difficulty, kind, reverse, classic);
  if (coop) {
    HideAllButtons(std::bind1st(std::mem_fun(&CGameModeAddonScreen::OpenCoop), this));
    return;
  }
  {
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
    data.data = packet;
    data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
    screens->Add(new CTransitionScreen(systems), &data, -1, 0);
    AfterTransition();
  }
}

void CGameModeAddonScreen::OpenShop(int) {
  CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
  ShowNotEnoughMoney(this, popup ? popup : this, this, false);
}

void CGameModeAddonScreen::OpenBuyFastTrack(int) {
  buying = 1;
  SBuyPopupData data(this, false, 0x8a, 2, "$" + FormatNumber(kFastTrackPrice, loc->GetText(2, 0)), 0, loc->GetText(0x8b, 0), false);
  Add(GetScreenForParadigm("BuyPopup", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameModeAddonScreen::OpenConfirmation(int) {
  SConfirmationScreenData data(this, loc->GetText(0x60, 0), loc->GetText(0x61, 0));
  Add(GetScreenForParadigm("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameModeAddonScreen::vf18(const STimeStep &step) { CPopupScreenBase::vf18(step); }

void CGameModeAddonScreen::vf10() {
  CBaseScreen::vf10();
  if (!screenCount && popupState == 2 && !closing) {
    for (unsigned i = 0; i < transitions.size(); i++)
      if (!sequencer->IsPaused(transitions[i])) return;
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

SGameScreenPacket *CGameModeAddonScreen::FinishPacket(int difficulty, int kind, bool reverse, bool classic) {
  if (packet->fastTrack) packet->modes.push_back("Modes/FastTrack.mode");
  packet->reverse = reverse;
  packet->classic = classic;
  if (classic) packet->allowedTowers = kClassicTowers;
  if (!packet->allowedTowers) packet->allowedTowers = ~0ul;
  {
    CGameRuleFactory factory;
    factory.SetSystems(systems);
    for (size_t i = 0; packet->modes.size() > i; i++) factory.base = factory.GetInfo(packet->modes[i]);
    CGameRules *rules = factory.Make(packet->modes.back(), 0);
    packet->allowedTowers = ~rules->lockedTowers & *packet->allowedTowers;  // the game leaks the rules
  }
  return packet;
}

void CGameModeAddonScreen::OpenCoop(int) {
  SCoopHostPrivateGameScreenData data(packet);
  Add(GetScreenForParadigm("CoopHostPrivateGameScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

unsigned CGameModeAddonScreen::GetExtremeMoney() {
  CGameRuleFactory factory;
  factory.SetSystems(systems);
  for (size_t i = 0; packet->modes.size() > i; i++) factory.base = factory.GetInfo(packet->modes[i]);
  CGameRules *rules = factory.Make(packet->modes.back(), 0);
  unsigned money = rules->xp;
  float a = rules->xpMultiplier, b = rules->modeXPMultiplier;
  delete rules;
  return a * b * money;
}

unsigned CGameModeAddonScreen::GetMoney() {
  CGameRuleFactory factory;
  factory.SetSystems(systems);
  for (size_t i = 0; packet->modes.size() > i; i++) factory.base = factory.GetInfo(packet->modes[i]);
  CGameRules *rules = factory.Make(packet->modes.back(), 0);
  float a = rules->monkeyMoneyMultiplier;
  unsigned money = rules->monkeyMoney;
  float scale = rules->rewardScale;
  float b = rules->modeMonkeyMoneyMultiplier;
  delete rules;
  unsigned total = a * scale * b * money;
  return (int)(CMultipliers::Get()->Find(101) * total);
}

void CGameModeAddonScreen::OnChildClosed(const std::string &name, bool unknown) {
  if (name == "BuyPopup" && !unknown) ShowAllButtons();
  if (name == "CoopHostPrivateGameScreen" && !unknown) ShowAllButtons();
  if (name == "InfoBoxPopUp") ShowAllButtons();
  if (name == "ConfirmationScreen" && !starting) ShowAllButtons();
}
