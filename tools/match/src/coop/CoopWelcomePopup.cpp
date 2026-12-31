// What a co-op game starts with: the map, the difficulty, both players and what winning is worth. CCoopWelcomePopup is in the
// binary, the other names are ours.
// MATCH 0x5a8cd4 _GLOBAL__sub_I_CoopWelcomePopup.cpp
// MATCH 0x5a9220 _ZN17CCoopWelcomePopupC2EP19CGameSystemPointers
// MATCH 0x5a92b4 _ZN5boost6detail18sp_counted_impl_pdIPNS_2io18basic_altstringbufIcNSt6__ndk111char_traitsIcEENS4_9allocatorIcEEEENS2_22basic_oaltstringstreamIcS6_S8_E5No_OpEED0Ev
// MATCH 0x5a92b8 _ZThn392_N17CCoopWelcomePopupD1Ev
// MATCH 0x5a92c0 _ZN17CCoopWelcomePopupD0Ev
// MATCH 0x5a92d8 _ZThn392_N17CCoopWelcomePopupD0Ev
// MATCH 0x5a92f4 _ZN17CCoopWelcomePopup4InitEP11IScreenData
// MATCH 0x5aa5f0 _ZN17CCoopWelcomePopup6UninitEv
// MATCH 0x5aa5f4 _ZN17CCoopWelcomePopup6OnBackEv
// MATCH 0x5aa64c _ZN17CCoopWelcomePopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5aa6ac _ZThn392_N17CCoopWelcomePopup8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../hud/assert_reporter.h"
#include "../hud/font.h"
#include "game_packet.h"
#include "popup.h"

extern const CColour kColourPlayer;                // 0xb851f4, names are guesses
extern const CColour kColourMoney;                 // 0xb851f0
extern const float kRepeatMoney;                   // 0x24c5d0, 0.4, for what was won before
unsigned GetMonkeyMoney(CGameSystemPointers *systems, SGameScreenPacket *packet);  // 0x3bf120, for winning; name is a guess
const std::string GetCoopTrackName(const std::string &track);     // 0x6d86a4, "<track>_coop"
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148, with one between the thousands

static const char *const kDifficultyNames[] = {"Easy", "Medium", "Hard", "Impoppable"};

struct SCoopWelcomePopupData : public IScreenData {
  SGameScreenPacket *packet;
};

class CCoopWelcomePopup : public CPopupScreenBase {
public:
  CCoopWelcomePopup(CGameSystemPointers *systems);
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void OnBack();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  CMainButton *okButton;                           // +0x400, not set by the constructor
};

CCoopWelcomePopup::CCoopWelcomePopup(CGameSystemPointers *systems) : CPopupScreenBase("CoopWelcomePopup", systems) {
  flags |= STOPS_INPUT;
  unknown1fc = true;
  unknown1fd = true;
}

void CCoopWelcomePopup::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> big = fonts->GetFont("oetztype_36");
  boost::shared_ptr<CFont> small = fonts->GetFont("oetztype_24");
  boost::shared_ptr<CFont> outlined = fonts->GetFont("oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  SGameScreenPacket *packet = static_cast<SCoopWelcomePopupData *>(data)->packet;
  style.sheet = "newshared";
  SetTitle(systems->loc->GetText(472, 0).c_str());

  CBasePositionableObject *map = new CBasePositionableObject;
  map->MoveTo(Vec2(0, -80));
  CTextObject *mapName = new CTextObject(Vec2(0, 0), big, systems->loc->GetText(StringHelper::Format("LOC_MAP_%s", packet->track.c_str()), 0));
  mapName->SetParent(map);
  mapName->MoveTo(RoundToInteger(Vec2(0, -10)));
  CTextObject *difficulty =
      new CTextObject(Vec2(0, 0), big, systems->loc->GetText(StringHelper::Format("LOC_GM_%s", kDifficultyNames[(unsigned)packet->difficulty]), 0));
  difficulty->SetParent(map);
  difficulty->MoveTo(RoundToInteger(Vec2(0, 10)));
  AddOnTop(map, 0, true, true);

  std::string ownName = systems->mode->playerNames[0];
  std::string otherName = systems->mode->playerNames[1];
  CBasePositionableObject *left = new CBasePositionableObject;
  left->MoveTo(-120, 0);
  CSprite *monkey = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "coop_monkey_01"), false);
  monkey->SetParent(left);
  CTextObject *hostName = new CTextObject(Vec2(0, 0), small, packet->side == 0 ? ownName : otherName);
  hostName->SetAnchors(0, 3);
  hostName->SetParent(monkey);
  hostName->MoveTo(RoundToInteger(Vec2(0, monkey->halfSize.y + 5)));
  hostName->SetColour(kColourPlayer, 0);
  AddOnTop(left, 0, true, true);

  CBasePositionableObject *reward = new CBasePositionableObject;
  reward->MoveTo(Vec2(0, -30));
  CSprite *icon = new CSprite(0, 10, textures->GetSpriteInfoPtr("shared_sheet", "monkey_money_icon_small_shared"), false);
  icon->SetParent(reward);
  unsigned money = GetMonkeyMoney(systems, packet);
  std::string track = GetCoopTrackName(packet->track);
  if (systems->profile->GetTrack(track)) {
    bool won = false;
    STrackProgress *progress = systems->profile->GetTrack(track);
    switch (packet->difficulty) {
    case 0: won = progress->wonEasy; break;
    case 1: won = progress->wonMedium; break;
    case 2: won = progress->wonHard; break;
    case 3: won = progress->wonImpoppable; break;
    default:
      NKAssertReporter::Instance().Report("Game/Screens/Generic/Game/CoopWelcomePopup.cpp", __PRETTY_FUNCTION__, 0x7f,
                                          "Unknown game difficulty: %d", packet->difficulty);
    }
    if (won) money *= kRepeatMoney;
  }
  std::string amount = "$" + FormatNumber(money, loc->GetText(2, 0));
  std::string text = StringHelper::Format(loc->GetText(219, 0), amount.c_str());
  CTextObject *rewardText = new CTextObject(Vec2(0, 0), outlined, text);
  rewardText->SetAnchors(0, 3);
  rewardText->SetColour(kColourMoney, 0);
  reward->AddChild(rewardText);
  AddOnTop(reward, 0, true, true);

  CBasePositionableObject *right = new CBasePositionableObject;
  right->MoveTo(120, 0);
  CBasePositionableObject *guest = new CBasePositionableObject;
  guest->SetParent(right);
  CSprite *guestMonkey = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "coop_monkey_01"), false);
  guestMonkey->SetParent(guest);
  guestMonkey->SetScaleX(-1);
  CTextObject *guestName = new CTextObject(Vec2(0, 0), small, packet->side == 0 ? otherName : ownName);
  guestName->SetAnchors(0, 3);
  guestName->SetParent(guest);
  guestName->MoveTo(RoundToInteger(Vec2(0, guestMonkey->halfSize.y + 5)));
  guestName->SetColour(kColourPlayer, 0);
  AddOnTop(right, 0, true, true);

  style.unknown14 = Vec2(2, 0);
  okButton = CreateButton("OK", "newshared_button", "new_icon_shared", "", Vec2(0, 0));
  layout.columns = 3;
  layout.at = Vec2(0, 80);
  layout.cell = Vec2(110, 80);
  Layout();
}

void CCoopWelcomePopup::Uninit() { CPopupScreenBase::Uninit(); }

void CCoopWelcomePopup::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(okButton, event);
  }
}

void CCoopWelcomePopup::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (!button) return;
  if (button->name == "OK") ClosePopup();
}
