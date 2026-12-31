// Typing in the code of a friend's co-op game. CCoopEnterCodeScreen is in the binary, the other names are ours.
// MATCH 0x61ddf0 _GLOBAL__sub_I_CoopEnterCodeScreen.cpp
// MATCH 0x61e33c _ZN20CCoopEnterCodeScreenC2EP19CGameSystemPointers
// MATCH 0x61e448 _ZN20CCoopEnterCodeScreenD2Ev
// MATCH 0x61e528 _ZThn392_N20CCoopEnterCodeScreenD1Ev
// MATCH 0x61e530 _ZN20CCoopEnterCodeScreenD0Ev
// MATCH 0x61e548 _ZThn392_N20CCoopEnterCodeScreenD0Ev
// MATCH 0x61e564 _ZN20CCoopEnterCodeScreen4InitEP11IScreenData
// MATCH 0x61f8e4 _ZN20CCoopEnterCodeScreen7SetCodeERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x61fb38 _ZN20STextInputScreenDataD2Ev
// MATCH 0x61fba8 _ZN20CCoopEnterCodeScreen6UninitEv
// MATCH 0x61fbc4 _ZN20CCoopEnterCodeScreen4DrawEv
// MATCH 0x61fbe8 _ZN20CCoopEnterCodeScreen11UpdateInputERKf
// MATCH 0x61fc50 _ZN20CCoopEnterCodeScreen6UpdateERKf
// MATCH 0x61fdf4 _ZN20CCoopEnterCodeScreen5EraseEi
// MATCH 0x6201e4 _ZN20CCoopEnterCodeScreen6OnBackEv
// MATCH 0x620214 _ZN20CCoopEnterCodeScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x620740 _ZThn392_N20CCoopEnterCodeScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x620748 _ZN20CCoopEnterCodeScreen13OnTextChangedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x62074c _ZThn1032_N20CCoopEnterCodeScreen13OnTextChangedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x620754 _ZN20CCoopEnterCodeScreen13OnTextEnteredERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6207b8 _ZThn1032_N20CCoopEnterCodeScreen13OnTextEnteredERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x62081c _ZN20CCoopEnterCodeScreen6FilterENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN5boost10shared_ptrI5CFontEENS0_6vectorIjNS4_IjEEEE
// MATCH 0x620b7c _ZN4utf86appendINSt6__ndk120back_insert_iteratorINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEEET_jSA_
// MATCH 0x620c7c _ZN20CCoopEnterCodeScreen5OnKeyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIjbNS0_4lessIjEENS4_INS0_4pairIKjbEEEEEE
// MATCH 0x621104 _ZThn1024_N20CCoopEnterCodeScreen5OnKeyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIjbNS0_4lessIjEENS4_INS0_4pairIKjbEEEEEE
// MATCH 0x62110c _ZN20CCoopEnterCodeScreen11OnBackspaceEv
// MATCH 0x62111c _ZThn1024_N20CCoopEnterCodeScreen11OnBackspaceEv
// MATCH 0x62112c _ZN20CCoopEnterCodeScreen7OnPasteEPKc
// MATCH 0x621348 _ZThn1024_N20CCoopEnterCodeScreen7OnPasteEPKc
// MATCH 0x621350 _ZN20STextInputScreenDataD0Ev
// MATCH 0x6213cc _ZN4utf84nextINSt6__ndk111__wrap_iterIPKcEEEEjRT_S6_
// MATCH 0x62149c _ZN4utf88internal13validate_nextINSt6__ndk111__wrap_iterIPKcEEEENS0_9utf_errorERT_S8_Rj
// MATCH 0x6216c8 _ZN4utf815not_enough_roomD0Ev
// MATCH 0x6216e0 _ZNK4utf815not_enough_room4whatEv
// MATCH 0x6216ec _ZN4utf812invalid_utf8D0Ev
// MATCH 0x621704 _ZNK4utf812invalid_utf84whatEv
// MATCH 0x621710 _ZN4utf818invalid_code_pointD0Ev
// MATCH 0x621728 _ZNK4utf818invalid_code_point4whatEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <algorithm>
#include <ctype.h>
#include <functional>
#include <iterator>
#include <utf8.h>
#include "../hud/sprite_button.h"
#include "../transition/transitions.h"
#include "available_games.h"
#include "popping_object.h"
#include "popup.h"
#include "text_input.h"

extern const CColour kColourLabel;                 // 0xb851e8, name is a guess

class CCompoundSpriteButton : public CBaseButton, public CCompoundSprite {
public:
  CCompoundSpriteButton(CInput *input, const std::string &name, Vec2 at, SCompoundSpriteDef *def, bool scales);  // 0x764858
};

class CCoopEnterCodeScreen : public CPopupScreenBase, public IKeyboardListener, public ITextInputScreenDelegate {
public:
  CCoopEnterCodeScreen(CGameSystemPointers *systems);
  virtual ~CCoopEnterCodeScreen();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void OnBack();
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnKey(const std::string &key, const std::map<unsigned, bool> &keys);
  virtual void OnBackspace();
  virtual void OnPaste(const char *text);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void OnTextChanged(const std::string &text);
  virtual void OnTextEntered(const std::string &text);

private:
  enum { KEY_259 = 259, KEY_260 };                 // Control and Command, a guess

  void SetCode(const std::string &s);
  void Erase(int count);
  std::string Filter(std::string s, boost::shared_ptr<CFont> font, std::vector<unsigned> not_);
  static bool IsDown(const std::map<unsigned, bool> &keys, unsigned key) {
    std::map<unsigned, bool>::const_iterator i = keys.find(key);
    return i != keys.end() && i->second;
  }
  void Paste(std::string s) { OnPaste(s.c_str()); }
  void Enter() {
    if (code.size() < minLength) {
      blinks = true;
      return;
    }
    if (delegate) delegate->OnCodeEntered(code);
    input->Reset();
    ClosePopup();
  }

  CBasePositionableObject *panel;                  // +0x410, the join button and the parchment aren't cleared by the constructor
  CPoppingObject *pastePop;                        // +0x418
  CSpriteButton *pasteButton;                      // +0x420
  CSpriteButton *joinButton;                       // +0x428
  CTextObject *joinText;                           // +0x430
  CTextObject *label;                              // +0x438
  CTextObject *cursor;                             // +0x440, never shown
  IKeyboard *keyboard;                             // +0x448
  CTextObject *text;                               // +0x450
  CCompoundSprite *back;                           // +0x458
  CCompoundSpriteButton *box;                      // +0x460
  CCompoundSprite *parchment;                      // +0x468
  TRANS_ID blink;                                  // +0x470
  std::string hint;                                // +0x478
  std::string code;                                // +0x490
  ICoopEnterCodeScreenDelegate *delegate;          // +0x4a8
  float textScale, width;                          // +0x4b0
  int maxLength, minLength;                        // +0x4b8
  bool blinks;                                     // +0x4c0
  std::vector<unsigned> excluded;                  // +0x4c8, letters, none
  bool unknown4e0;
  float unknown4e4;
  int erased;                                      // +0x4e8, letters until the next update
};

CCoopEnterCodeScreen::CCoopEnterCodeScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("CoopEnterCodeScreen", systems), panel(0), pastePop(0), pasteButton(0), joinText(0), label(0),
      cursor(0), keyboard(0), text(0), back(0), box(0), blink(-1), hint(""), code(""), delegate(0), textScale(1),
      width(10000), maxLength(6), minLength(6), blinks(false), unknown4e0(false), unknown4e4(0), erased(0) {
  flags |= STOPS_INPUT;
}

CCoopEnterCodeScreen::~CCoopEnterCodeScreen() {
  if (keyboard) {
    keyboard->Close();
    if (keyboard) {
      delete keyboard;
      keyboard = 0;
    }
  }
}

void CCoopEnterCodeScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  if (SCoopEnterCodeScreenData *enter = dynamic_cast<SCoopEnterCodeScreenData *>(data)) delegate = enter->delegate;
  hint = systems->loc->GetText(430, 0);
  StartUsingAsset(CAssetBag::FONT, "oetztype_20_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_20");
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  SetTitle(systems->loc->GetText(434, 0));
  AddCorner("newshared", "newshared_vines", 0, 1, 1, 0);
  AddCorner("newshared", "newshared_vines", 1, 1, 1, 1);
  AddCloseButton(1, "");
  panel = new CBasePositionableObject;
  AddOnTop(panel, 0, true, true);
  back = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/Totem/", "panel_back.json", true), 0);
  back->SetAnchors(0, 0);
  back->SetScale(Vec2(0.65f, 0.65f));
  back->SetParent(panel);
  parchment = new CCompoundSprite(Vec2(0, 10 - back->GetScaledHalfHeight()),
                                  textures->GetCompoundSprite("Assets/JSON/UILayout/Totem/", "panel_parchment.json", true), 0);
  parchment->SetAnchors(0, 0);
  parchment->SetScale(Vec2(1.25f, 1.25f));
  parchment->SetY(parchment->GetY() + parchment->GetScaledHalfHeight());
  parchment->SetParent(panel);
  label = new CTextObject(fonts->GetFont("oetztype_20"), loc->GetText(428, 0));
  label->SetParent(parchment);
  label->SetColour(kColourLabel, 0);
  label->SetAnchors(0, 0);
  label->SetY(-2);
  box = new CCompoundSpriteButton(input, "textbox", Vec2(0, 17),
                                  textures->GetCompoundSprite("Assets/JSON/UILayout/", "xp_progress_bar.json", true), false);
  box->SetAnchors(0, 0);
  box->AddDelegate(SButtonDelegate(15, SButtonEvent::CLICKED, this));
  box->SetParent(panel);
  joinButton = new CSpriteButton(input, "join", Vec2(0, back->GetScaledHalfHeight() - 10),
                                 systems->textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), true);
  joinButton->SetAnchors(0, 0);
  joinButton->SetScale(Vec2(0.75f, 0.75f));
  joinButton->SetY(joinButton->GetY() - joinButton->GetScaledHalfHeight());
  joinButton->AddDelegate(SButtonDelegate(15, SButtonEvent::CLICKED, this));
  joinButton->SetParent(panel);
  joinText = new CTextObject(fonts->GetFont("oetztype_20_black_stroke"), loc->GetText(439, 0));
  joinText->SetParent(joinButton);
  joinText->SetScale(Vec2(1.25f, 1.25f));
  joinText->SetAnchors(0, 0);
  text = new CTextObject(fonts->GetFont("oetztype_20_black_stroke"), "");
  text->SetParent(box);
  text->SetAnchors(0, 0);
  cursor = new CTextObject(fonts->GetFont("oetztype_20_black_stroke"), "_");
  cursor->SetY(4);
  cursor->SetParent(box);
  cursor->SetAnchors(1, 0);
  cursor->visible = false;
  if (CanCopyText()) {
    pastePop = new CPoppingObject(systems, POP_HIDDEN, TRANSITION_BACK_OUT, TRANSITION_QUAD_OUT, 0.2f);
    CSpriteButton *button =
        new CSpriteButton(input, "PasteFromClipboard", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "paste"), true);
    button->AddDelegate(SButtonDelegate(15, SButtonEvent::CLICKED, this));
    button->SetParent(pastePop);
    pasteButton = button;
    pasteButton->SetParent(pastePop);
    pasteButton->SetScale(Vec2(0.7f, 0.7f));
    pasteButton->SetAnchors(2, 0);
    pastePop->SetParent(box);
    pastePop->MoveTo(Vec2(box->GetScaledHalfWidth() - 5, 0));
    pastePop->Show();
  }
  SetCode(code);
  keyboard = GetKeyboard(input);
  if (keyboard) {
    keyboard->AddListener(this);
    if (keyboard->CanOpen()) {
      keyboard->Open();
    } else {
      if (keyboard) {
        delete keyboard;
        keyboard = 0;
      }
      CTextInputScreen *screen = new CTextInputScreen;
      STextInputScreenData data;
      data.delegate = this;
      data.scale = textScale;
      data.width = width;
      data.maxLength = maxLength;
      data.minLength = minLength;
      data.unknown20 = 9;
      data.hint = systems->loc->GetText(430, 0);
      data.text = code;
      data.button = loc->GetText(113, 0);
      data.unknown88 = 1;
      data.unknown8c = 1;
      Add(screen, &data, -10, 0);
    }
  }
  blink = transitions->Create(0, 0, 0.25f, TRANSITION_QUAD_OUT, 0, true);
  transitions->Finish(blink);
}

void CCoopEnterCodeScreen::Uninit() {
  CPopupScreenBase::Uninit();
  transitions->DeleteTransition(blink);
}

void CCoopEnterCodeScreen::Draw() {
  CPopupScreenBase::Draw();
  panel->Draw(true);
}

void CCoopEnterCodeScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  joinButton->UpdateTouches(dt);
  box->UpdateTouches(dt);
  if (pasteButton) pasteButton->UpdateTouches(dt);
}

void CCoopEnterCodeScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  Erase(erased);
  erased = 0;
  if (CanCopyText()) {
    if (HasTextToPaste()) {
      if (pastePop) pastePop->Show();
    } else {
      if (pastePop) pastePop->Hide();
    }
  }
  if (blinks) {
    blinks = false;
    transitions->Restart(blink);
    transitions->Resume(blink);
  }
  if (transitions->IsRunning(blink)) {
    float value = transitions->GetValue(blink);
    text->SetColour(CColour(value * 20 + 235, 100, 100, 255), 0);
  } else {
    text->SetColour(CColour(255, 255, 255, 255), 0);
  }
}

void CCoopEnterCodeScreen::Erase(int count) {
  std::string s = code, rest;
  long left = utf8::distance(s.cbegin(), s.cend()) - count;
  std::string::const_iterator i = s.cbegin();
  for (long n = 0; n < left; ++n) {
    if (i == s.cend()) break;
    utf8::append(utf8::peek_next(i, s.cend()), std::back_inserter(rest));
    utf8::advance(i, 1, s.cend());
  }
  if (count > 0) SetCode(rest);
}

void CCoopEnterCodeScreen::OnBack() {
  if (popupState != 2) return;
  input->Reset();
  ClosePopup();
}

void CCoopEnterCodeScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (closeButton == button) {
    ClosePopup();
  } else if (joinButton == button) {
    if (text->text != hint) Enter();
  } else if (CanCopyText() && pasteButton == button) {
    std::string s = GetTextToPaste();
    Paste(s);
  } else if (button->name == "textbox") {
    if (keyboard) return;
    CTextInputScreen *screen = new CTextInputScreen;
    STextInputScreenData data;
    data.delegate = this;
    data.scale = textScale;
    data.width = width;
    data.maxLength = maxLength;
    data.minLength = minLength;
    data.unknown20 = 9;
    data.hint = systems->loc->GetText(430, 0);
    data.text = code;
    data.button = loc->GetText(113, 0);
    data.unknown88 = 1;
    Add(screen, &data, -10, 0);
  }
}

void CCoopEnterCodeScreen::OnTextChanged(const std::string &s) { SetCode(s); }

void CCoopEnterCodeScreen::OnTextEntered(const std::string &) { Enter(); }

std::string CCoopEnterCodeScreen::Filter(std::string s, boost::shared_ptr<CFont> font, std::vector<unsigned> not_) {
  std::string out;
  try {
    for (std::string::const_iterator i = s.cbegin(); i != s.cend(); utf8::advance(i, 1, s.cend())) {
      unsigned c = utf8::peek_next(i, s.cend());
      bool isExcluded = std::find(not_.begin(), not_.end(), c) != not_.end();
      if (font->HasLetter(c) && !isExcluded) utf8::append(c, std::back_inserter(out));
    }
  } catch (...) {
  }
  return out;
}

void CCoopEnterCodeScreen::OnKey(const std::string &key, const std::map<unsigned, bool> &keys) {
  bool command = IsDown(keys, KEY_260);
  bool control = IsDown(keys, KEY_259);
  if (command || control) {
    if (key == "v" || key == "V" || key == "^V") {
      if (!CanCopyText()) return;
      std::string s = GetTextToPaste();
      Paste(s);
    }
  } else if (key == "\n") {
    Enter();
  } else {
    std::string typed = key;
    std::string filtered = Filter(code + typed, text->font, excluded);
    SetCode(filtered);
  }
}

void CCoopEnterCodeScreen::OnBackspace() { ++erased; }

void CCoopEnterCodeScreen::OnPaste(const char *s) {
  const std::string &filtered = Filter(s, text->font, excluded);
  SetCode(filtered);
}

static bool IsNoLetter(char c) { return !isalpha(c); }

void CCoopEnterCodeScreen::SetCode(const std::string &s) {
  code = s;
  if (code.empty() || IsBlank(code)) {
    code = "";
    text->SetText(hint);
  } else {
    code = Trim(code);
    code.erase(std::remove_if(code.begin(), code.end(), IsNoLetter), code.end());
    if (width > -1 || maxLength > -1) {
      SFittingText fitting = FitText(code, text, width, maxLength);
      code = fitting.text;
      blinks = fitting.isCut;
    }
    text->SetText(code);
  }
  if (delegate) delegate->OnCodeChanged(code);
}
