// CBloonsBaseScreen: what the screens of this game share. Back and help buttons, the buttons with the player's Monkey Money
// and tokens, the pop-ups when there isn't enough of them.
// MATCH 0x598260 _GLOBAL__sub_I_BloonsBaseScreen.cpp
// MATCH 0x5988ec _ZN21CPlayerCurrencyButton8ShowPlusEb
// MATCH 0x598900 _ZN17CBloonsBaseScreen4InitEP11IScreenData
// MATCH 0x598a94 _ZN17CBloonsBaseScreen6UninitEv
// MATCH 0x598a98 _ZN17CBloonsBaseScreen16UpdateButtonTreeEP23CBasePositionableObjectRKf
// MATCH 0x598b74 _ZN17CBloonsBaseScreen13AddBackButtonEP15IButtonDelegateRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEb
// MATCH 0x598d0c _ZN17CBloonsBaseScreen13AddHelpButtonEP15IButtonDelegateRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE
// MATCH 0x598f28 _ZN17CBloonsBaseScreen15AddTokensButtonEP15IButtonDelegatebi
// MATCH 0x599980 _ZN17CBloonsBaseScreen14AddMoneyButtonEP15IButtonDelegatebRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEb
// MATCH 0x59a094 _ZN17CBloonsBaseScreen18ShowNotEnoughMoneyEP11CBaseScreenP15IButtonDelegateb
// MATCH 0x59a314 _ZN23SConfirmationScreenDataD2Ev
// MATCH 0x59a354 _ZN17SInfoBoxPopUpDataD2Ev
// MATCH 0x59a488 _ZN17CBloonsBaseScreen19ShowNotEnoughTokensEP11CBaseScreenP15IButtonDelegate
// MATCH 0x59a76c _ZN13SBuyPopupDataC2EP15IButtonDelegatebiiRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPvSA_b
// MATCH 0x59a860 _ZN13SBuyPopupDataD2Ev
// MATCH 0x59a8e8 _ZN17CBloonsBaseScreen14CountNewTracksERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x59b0b0 _ZN17CBloonsBaseScreen19SetupButtonCenteredERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEPP13CSpriteButtonP23CBasePositionableObject4Vec2S8_S8_16SPRITE_ALIGNMENTSF_b
// MATCH 0x59b28c _ZN17CBloonsBaseScreenD0Ev
// MATCH 0x59b320 _ZN11CBaseScreen10LoadAssetsEv
// MATCH 0x59b324 _ZN21CPlayerCurrencyButtonD0Ev
// MATCH 0x59b33c _ZThn264_N21CPlayerCurrencyButtonD1Ev
// MATCH 0x59b344 _ZThn264_N21CPlayerCurrencyButtonD0Ev
// MATCH 0x59b360 _ZN23SConfirmationScreenDataD0Ev
// MATCH 0x59b3b4 _ZN14SShopPopUpDataD0Ev
// MATCH 0x59b3cc _ZN17SInfoBoxPopUpDataD0Ev
// MATCH 0x59b3e4 _ZN13SBuyPopupDataD0Ev
#include <boost/system/error_code.hpp>
#define FLAG_FIND_BODY
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "bloons_screen.h"
#include "../bloon/json_wrapper.h"
#include "../bloon/string_helper.h"
#include "currency_button.h"
#include "info_box_pop_up.h"
#include "math_helper.h"
#include "menu_data.h"
#include "screen.h"
#include "store.h"
#include "systems.h"

extern const CColour kColourTokens;                // 0xb851ec
std::string FormatNumber(int n, const std::string &separator);  // 0x83d148
inline Vec2 RoundToInteger(const Vec2 &v) { return Vec2(RoundToInteger(v.x), RoundToInteger(v.y)); }

// A container with what can be updated. The class name is in the binary.
class CDeck : public CBasePositionableObject {
public:
  virtual ~CDeck();
  virtual void deck48();
  virtual void deck49();
  virtual void UpdateCards(const float &dt);       // name is a guess
};

void CPlayerCurrencyButton::ShowPlus(bool on) {
  if (plus) plus->visible = on;
}

void CBloonsBaseScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  font = fonts->GetFont("main_menu_font");
  StartUsingAsset(CAssetBag::FONT, "main_menu_font");
}

void CBloonsBaseScreen::Uninit() { CBaseScreen::Uninit(); }

void CBloonsBaseScreen::UpdateButtonTree(CBasePositionableObject *object, const float &dt) {
  if (!object) return;
  CBasePositionableObject::Children &children = object->GetChildren();
  for (CBasePositionableObject::Children::reverse_iterator i = children.rbegin(); i != children.rend(); ++i)
    UpdateButtonTree(&*i, dt);
  if (CBaseButton *button = dynamic_cast<CBaseButton *>(object)) {
    button->UpdateTouches(dt);
  } else if (CDeck *deck = dynamic_cast<CDeck *>(object)) {
    deck->UpdateCards(dt);
  }
}

CSpriteButton *CBloonsBaseScreen::AddBackButton(IButtonDelegate *delegate, const std::string &name, bool back) {
  CSpriteButton *button = new CSpriteButton(
      input, name, Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", back ? "newshared_back" : "newshared_close"), true);
  button->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, delegate));
  button->MoveTo(button->halfSize + Vec2(5, 5));
  return button;
}

CSpriteButton *CBloonsBaseScreen::AddHelpButton(IButtonDelegate *delegate, const std::string &name) {
  CSpriteButton *button =
      new CSpriteButton(input, name, Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_help"), true);
  button->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, delegate));
  button->MoveTo(RoundToInteger(Vec2(-CScreen::Instance()->width / 2 + CScreen::Instance()->height / 6,
                                     -CScreen::Instance()->height / 2 + CScreen::Instance()->height / 10)) +
                 Vec2(button->GetScaledWidth() + 5, 0));
  return button;
}

CPlayerCurrencyButton *CBloonsBaseScreen::AddTokensButton(IButtonDelegate *delegate, bool canBuy, int corner) {
  CPlayerCurrencyButton *button = new CPlayerCurrencyButton(
      0, 0, systems, input, "Tokens", textures->GetSpriteInfoPtr("shared_sheet", "tokens_icon_shared"), false);
  button->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, delegate));
  button->SetTouchScale(Vec2(2, 2));
  std::string text = StringHelper::Format("%llu", systems->profile->tokens).c_str();
  CBasePositionableObject *plus = new CBasePositionableObject;
  plus->SetParent(button);
  if (canBuy) {
    CSprite *back = new CSprite(0, 0, textures->GetSpriteInfoPtr("newshared", "newshared_button _small"), false);
    back->SetParent(plus);
    CSprite *symbol = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "add_symbol_green"), false);
    symbol->SetParent(plus);
    if (corner == 0) {
      back->MoveTo(RoundToInteger(button->halfSize * -0.75f));
      symbol->MoveTo(RoundToInteger(button->halfSize * -0.75f));
    } else {
      back->MoveTo(RoundToInteger(button->halfSize * Vec2(0.8f, -0.6f)));
      symbol->MoveTo(RoundToInteger(button->halfSize * Vec2(0.8f, -0.6f)));
    }
    button->scalesPressed = true;
  }
  button->PlaceInCorner(corner, !CScreen::Instance()->unknown60);
  button->PlaceInCorner();
  if (corner == 0) {
    button->SetIcon(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_leaves"), Vec2(-1, -1));
    button->AddText(font, text, RoundToInteger(Vec2(button->halfSize.x + 5, 0)), kColourTokens, 1, 0);
  } else {
    button->SetIcon(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_leaves"), Vec2(1, -1));
    button->AddText(font, text, RoundToInteger(Vec2(button->halfSize.x * -0.8f, 0)), kColourTokens, 2, 0);
  }
  button->plus = plus;
  return button;
}

CPlayerCurrencyButton *CBloonsBaseScreen::AddMoneyButton(IButtonDelegate *delegate, bool canBuy, const std::string &name,
                                                         bool narrow) {
  CPlayerCurrencyButton *button = new CPlayerCurrencyButton(
      0, 0, systems, input, name, textures->GetSpriteInfoPtr("shared_sheet", "monkey_money_icon_shared"), false);
  button->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, delegate));
  button->SetTouchScale(Vec2(2, 2));
  button->SetIcon(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_leaves"), Vec2(1, -1));
  std::string text = "$" + FormatNumber(systems->profile->money, loc->GetText(2, 0));
  button->AddText(font, text, RoundToInteger(Vec2(button->halfSize.x * 0.65f, 0)), kColourGreen, 2, 0);
  if (text.size() > 8) button->GetText()->SetScale(Vec2(0.75f, 0.75f));
  button->PlaceInCorner(1, !CScreen::Instance()->unknown60 && narrow);
  button->PlaceInCorner();
  CBasePositionableObject *plus = new CBasePositionableObject;
  plus->SetParent(button);
  if (canBuy) {
    CSprite *back = new CSprite(0, 0, textures->GetSpriteInfoPtr("newshared", "newshared_button _small"), false);
    back->SetParent(plus);
    back->MoveTo(RoundToInteger(button->halfSize * Vec2(0.8f, -0.6f)));
    CSprite *symbol = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "add_symbol_green"), false);
    symbol->SetParent(plus);
    symbol->MoveTo(RoundToInteger(button->halfSize * Vec2(0.8f, -0.6f)));
    button->scalesPressed = true;
  }
  button->plus = plus;
  return button;
}

void CBloonsBaseScreen::ShowNotEnoughMoney(CBaseScreen *on, IButtonDelegate *delegate, bool unknown) {
  if (!store->isAvailable) {
    SConfirmationScreenData data;
    data.delegate = delegate;
    data.text = systems->loc->GetText(172, 0);
    data.title = systems->loc->GetText(173, 0);
    data.unknown40 = 1;
    on->Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
  } else {
    SShopPopUpData data;
    data.kind = 0;
    data.unknown114 = unknown;
    data.delegate = delegate;
    data.colour = kColourGreen;
    on->Add(CreateScreen("ShopPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
  }
}

void CBloonsBaseScreen::ShowNotEnoughTokens(CBaseScreen *on, IButtonDelegate *delegate) {
  if (!store->isAvailable) {
    SBuyPopupData data(delegate, true, 174, 3, systems->loc->GetText(215, 0), 0, systems->loc->GetText(175, 0), true);
    on->Add(CreateScreen("BuyPopup", CScreen::Instance()->device, systems), &data, -1, 0);
  } else {
    SShopPopUpData data;
    data.unknown114 = true;
    data.kind = 1;
    data.colour = kColourTokens;
    data.delegate = delegate;
    on->Add(CreateScreen("ShopPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
  }
}

int CBloonsBaseScreen::CountNewTracks(const std::string &file, const std::string &suffix) {
  std::vector<std::string> tracks;
  CJSONWrapper json(files);
  json_spirit::mObject object = json.ReadObject("Assets/JSON/" + file);
  JSON_PropertyReader reader;
  reader.SetObject(object);
  json_spirit::mArray list;
  reader.Read(list, "Tracks");
  for (size_t i = 0; i < list.size(); i++) {
    reader.SetArray(list);
    json_spirit::mArray track;
    reader.ReadElement(track, i);
    reader.SetArray(track);
    std::string id;
    bool isNew = false;
    reader.ReadElement(id, 1);
    reader.ReadElement(isNew, 6);
    if (isNew) {
      bool unlocked = true;
      bool needsTowers = false;
      if (reader.TryReadElement(needsTowers, 7) && needsTowers) {
        std::vector<std::string> towers;
        if (reader.TryReadElement(towers, 8)) {
          for (unsigned t = 0; t < towers.size(); t++) {
            unsigned long type = systems->towerFactory->Find(0, towers[t]);
            if (!systems->profile->IsTowerUnlocked(type)) {
              unlocked = false;
              break;
            }
          }
        }
      }
      if (!unlocked) continue;
      tracks.push_back(id);
    }
  }
  int count = 0;
  for (unsigned i = 0; i < tracks.size(); i++) {
    STrackProgress *progress = systems->profile->GetTrack(tracks[i] + suffix);
    if (!progress || progress->plays == 0) count++;
  }
  return count;
}

void CBloonsBaseScreen::SetupButtonCentered(const std::string &name, CSpriteButton **button, CBasePositionableObject *parent,
                                            Vec2 at, const std::string &texture, const std::string &sprite,
                                            SPRITE_ALIGNMENT alignX, SPRITE_ALIGNMENT alignY, bool scales) {
  *button = new CSpriteButton(input, name, Vec2(0, 0), textures->GetSpriteInfoPtr(texture, sprite), scales);
  switch (alignX) {
  case CENTRED: break;
  case LEFT_EDGE: at.x += (*button)->GetScaledHalfWidth(); break;
  case RIGHT_EDGE: at.x -= (*button)->GetScaledHalfWidth(); break;
  default:
    Logger::Get().Log("Game/Screens/BloonsBaseScreen.cpp",
                      "void CBloonsBaseScreen::SetupButtonCentered(const std::string &, CSpriteButton **, "
                      "CBasePositionableObject *, CVec2, const std::string &, const std::string &, SPRITE_ALIGNMENT, "
                      "SPRITE_ALIGNMENT, bool)",
                      0x17c, "Unhandled case in horizontal SetupButtonCentered alignment.");
  }
  switch (alignY) {
  case CENTRED: break;
  case TOP_EDGE: at.y += (*button)->GetScaledHalfHeight(); break;
  case BOTTOM_EDGE: at.y -= (*button)->GetScaledHalfHeight(); break;
  default:
    Logger::Get().Log("Game/Screens/BloonsBaseScreen.cpp",
                      "void CBloonsBaseScreen::SetupButtonCentered(const std::string &, CSpriteButton **, "
                      "CBasePositionableObject *, CVec2, const std::string &, const std::string &, SPRITE_ALIGNMENT, "
                      "SPRITE_ALIGNMENT, bool)",
                      0x18d, "Unhandled case in vertical SetupButtonCentered alignment.");
  }
  (*button)->MoveTo(at);
  if (parent) (*button)->SetParent(parent);
}
