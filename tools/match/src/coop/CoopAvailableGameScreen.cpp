// The games of friends that the player can join. CCoopAvailableGameScreen and CAvailableGameCard are in the binary, the
// other names are ours.
// MATCH 0x61c1ac _GLOBAL__sub_I_CoopAvailableGameScreen.cpp
// MATCH 0x61c6f8 _ZN24CCoopAvailableGameScreenC2EP19CGameSystemPointers
// NEAR  0x61c7ac _ZN24CCoopAvailableGameScreen4InitEP11IScreenData
// MATCH 0x61ced4 _ZN18CAvailableGameCardC2EP7CSpriteN5boost10shared_ptrI5CFontEEP15CCompoundSpriteP19CGameSystemPointersP15IButtonDelegateiNSt6__ndk112basic_stringIcNSC_11char_traitsIcEENSC_9allocatorIcEEEESI_P11SSpriteInfoS5_
// MATCH 0x61d134 _ZN24CCoopAvailableGameScreen11UpdateInputERKf
// MATCH 0x61d174 _ZN24CCoopAvailableGameScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x61d2d0 _ZThn392_N24CCoopAvailableGameScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x61d2d8 _ZN24CCoopAvailableGameScreen9OnRefreshEv
// MATCH 0x61d2f8 _ZN24CCoopAvailableGameScreenD2Ev
// MATCH 0x61d39c _ZN24CCoopAvailableGameScreenD0Ev
// MATCH 0x61d448 _ZThn392_N24CCoopAvailableGameScreenD1Ev
// MATCH 0x61d4ec _ZThn392_N24CCoopAvailableGameScreenD0Ev
// MATCH 0x61d598 _ZN18CAvailableGameCardD0Ev
// MATCH 0x61d5b0 _ZThn296_N18CAvailableGameCardD1Ev
// MATCH 0x61d5b8 _ZThn296_N18CAvailableGameCardD0Ev
// MATCH 0x61d5d4 _ZNSt6__ndk16vectorI19SPrivateGameReqDataNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0x4c1a70 _ZN5CCard4vf49Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../hud/card.h"
#include "available_games.h"
#include "join_game_screen.h"
#include "popup.h"

extern const CColour kColourWhite;                 // 0xb85208, name is a guess

class CAvailableGameCard : public CCardUpgrades {
public:
  CAvailableGameCard(CSprite *icon, boost::shared_ptr<CFont> font, CCompoundSprite *background, CGameSystemPointers *systems,
                     IButtonDelegate *delegate, int index, std::string title, std::string text, SSpriteInfo *unknown,
                     boost::shared_ptr<CFont> unknownFont)
      : CCardUpgrades(icon, font, background, systems, delegate, title, text, unknown, unknownFont, Vec2(0, -40)) {
    button->visible = false;
    button->SetDisabled(true);
  }
};

class CCoopAvailableGameScreen : public CPopupScreenBase {
public:
  CCoopAvailableGameScreen(CGameSystemPointers *systems);
  virtual void Init(IScreenData *data);
  virtual void OnRefresh();
  virtual void UpdateInput(const float &dt);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  CDeck *deck;                                     // +0x400
  std::vector<SPrivateGameReqData> games;               // +0x408
};

CCoopAvailableGameScreen::CCoopAvailableGameScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("CoopAvailableGameScreen", systems), deck(0) {}

void CCoopAvailableGameScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  games = dynamic_cast<SCoopAvailableGameScreenData *>(data)->games;
  layout.columns = 1;
  layout.at = Vec2(0, 40);
  layout.cell = Vec2(160, 100);
  style.textAt = Vec2(0, 45);
  style.unknown14 = Vec2(0, 0);
  style.sheet = "newshared";
  style.iconSheet = "shared_sheet";
  unknown1fc = true;
  unknown1fd = true;
  CTextObject *title = SetTitle(systems->loc->GetText(434, 0));
  AddCloseButton(1, "");
  if (!games.empty()) {
    deck = new CDeck(this, Vec2(0, 0), Vec2(CScreen::Instance()->unknown44[0], CScreen::Instance()->height + (title->GetY() + title->halfSize.y)));
    deck->AddArrows(this);
    deck->snaps = false;
    deck->SetDirection(Vec2(180, 0));
    deck->SetLimit(CDynamicScroller::LIMIT_ITEMS, Vec2(0, 0.5f));
    SCompoundSpriteDef *background = textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_large_parch.json", true);
    SSpriteInfo *icon = textures->GetSpriteInfoPtr("shared_sheet", "coop_monkey_03");
    std::string text = systems->loc->GetText(439, 0);
    for (unsigned i = 0; i < games.size(); ++i) {
      CSprite *sprite = new CSprite(0, 0, icon, false);
      std::string name = games[i].name;
      CAvailableGameCard *card = new CAvailableGameCard(sprite, cardFont, new CCompoundSprite(Vec2(0, 0), background, 0), systems,
                                                        this, i, name, text, 0, boost::shared_ptr<CFont>());
      deck->Add(card);
    }
    deck->ScrollTo(0);
    AddRow(deck, unknown228);
  } else {
    CTextObject *text = new CTextObject(Vec2(0, 0), cardFont, systems->loc->GetText(440, 0));
    text->SetColour(kColourWhite, 0);
    AddRow(text, unknown228);
  }
  Layout();
}

void CCoopAvailableGameScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (deck) deck->UpdateInput(dt);
}

void CCoopAvailableGameScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (!button) return;
  if (deck) deck->OnArrow(button, event);
  if (closeButton != button) {
    if (button->name != "CardButton") return;
    CBasePositionableObject *object = dynamic_cast<CBasePositionableObject *>(button)->GetParent();
    CCardUpgrades *card = 0;
    while (object && !card) {
      card = dynamic_cast<CCardUpgrades *>(object);
      object = object->GetParent();
    }
    if (card) {
      if (CCoopJoinGameScreen *screen = dynamic_cast<CCoopJoinGameScreen *>(parent)) screen->game = games[card->index];
    }
  }
  input->Reset();
  ClosePopup();
}

void CCoopAvailableGameScreen::OnRefresh() {
  if (deck) deck->Refresh();
  CPopupScreenBase::OnRefresh();
}
