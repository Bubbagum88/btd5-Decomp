// After a won co-op battle: the medal, the rewards and what the two events add to them. CCoopWinScreen, SWinScreenData,
// CWinRewardItem and CQuickPlayBloons are in the binary, the other names are ours.
// MATCH 0x5ab040 _GLOBAL__sub_I_CoopWinScreen.cpp
// MATCH 0x5abbc8 _ZN14CCoopWinScreenC2EP19CGameSystemPointers
// MATCH 0x5abd10 _ZN14CCoopWinScreenD2Ev
// MATCH 0x5abd94 _ZThn392_N14CCoopWinScreenD1Ev
// MATCH 0x5abe18 _ZN14CCoopWinScreenD0Ev
// MATCH 0x5abea4 _ZThn392_N14CCoopWinScreenD0Ev
// MATCH 0x5abf30 _ZN14CCoopWinScreen4DrawEv
// MATCH 0x5abf78 _ZN14CCoopWinScreen8SetStateEi
// MATCH 0x5abfdc _ZN14CCoopWinScreen4InitEP11IScreenData
// MATCH 0x5acf60 _ZN14CCoopWinScreen11AddModeTextEv
// MATCH 0x5ad3d8 _ZN14CCoopWinScreen10AddRewardsEv
// MATCH 0x5ad8bc _ZN14CCoopWinScreen11UpdateInputERKf
// MATCH 0x5ad914 _ZN14CCoopWinScreen6UpdateERKf
// MATCH 0x5adaf8 _ZN14CCoopWinScreen4ShowEv
// MATCH 0x5adafc _ZN14CCoopWinScreen6UninitEv
// MATCH 0x5adb14 _ZN14CCoopWinScreen6OnBackEv
// MATCH 0x5adb6c _ZN14CCoopWinScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5adc14 _ZN14CCoopWinScreen14AskForFreeplayEv
// MATCH 0x5adcbc _ZThn392_N14CCoopWinScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5add64 _ZN14CCoopWinScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x5add68 _ZN14CCoopWinScreen13GetRewardIconEi
// MATCH 0x5ae074 _ZN14CCoopWinScreen13GetRewardTextERK14SWinScreenDatai
// MATCH 0x5ae360 _ZN14CCoopWinScreen12GetMedalTextEi
// MATCH 0x5ae3e4 _ZN14CCoopWinScreen12GetMedalIconEi
// MATCH 0x5ae670 _ZN12StringHelper6FormatIJmPKcEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include <functional>
#include "../bloon/string_helper.h"
#include "popup.h"

extern const CColour kColourButton;                // 0xb8521c
extern const CColour kColourCode;                 // 0xb85218
extern const CColour kColourPlayer;                  // 0xb851f4
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148, with one between the thousands

class CGameMusicManager {
public:
  static CGameMusicManager *Instance();            // 0x415970
  void Unmute();                                   // 0x416048
};

struct SWinScreenData : public IScreenData {
  SWinScreenData()
      : rules(0), monkeyMoney(0), tokens(0), xp(0), collectibles(0), medal(0), unknown2c(true), extraMedal(false), extraMedal2(false), bossType(0),
        huntWon(false), hunted(0), preferredScale(1), buildingScale(0), teamScale(1) {}
  CGameRules *rules;
  unsigned long monkeyMoney, tokens;               // +0x10
  unsigned xp;                                     // +0x20
  int collectibles, medal;                         // +0x24
  bool unknown2c, extraMedal, extraMedal2;         // +0x2c, medals for the reverse and the classic co-op game
  unsigned long bossType;                          // +0x30
  bool huntWon;                                    // +0x38
  unsigned long hunted;                            // +0x40
  float preferredScale, buildingScale, teamScale;  // +0x48, what Preferred Monkey, a building and Monkey Team add
};

// A reward that flies in.
class CWinRewardItem : public CBasePositionableObject {
public:
  CWinRewardItem(CGameSystemPointers *systems, CSprite *icon, boost::shared_ptr<CFont> font, const std::string &text,
                 const std::string &better, SSpriteInfo *spark, float from, float to, int unknown9, bool unknown10);  // 0x52b598
  bool IsDone() const;                             // 0x52bd04, name is a guess
  void Start();                                    // 0x52c07c, name is a guess
  char padc8[0xfc - 0xc8];
  bool started;                                    // +0xfc
  char padfd[0x128 - 0xfd];
};

// Bloons to pop while the screen is open.
class CQuickPlayBloons : public CBasePositionableObject, public CBaseButton {
public:
  CQuickPlayBloons(CInput *input, const std::string &name, CTransitions *transitions, SCompoundSpriteDef *bloons, void *unknown5,
                   void *unknown6, SSpriteInfo *pop);  // 0x50deb8
  virtual ~CQuickPlayBloons();
  virtual void Draw(bool withChildren);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);       // slot 48, name is a guess
  bool IsPopping() const;                          // 0x50e39c, name is a guess
  void Reset();                                    // 0x50e6e0, name is a guess
  void Pop();                                      // 0x50e968, name is a guess
  char pad[0x228 - 0xc8 - sizeof(CBaseButton)];
};
static_assert(sizeof(CQuickPlayBloons) == 0x228, "layout");

static const char *const kDifficultyNames[] = {"Easy", "Medium", "Hard", "Impoppable"};

class CCoopWinScreen : public CPopupScreenBase {
public:
  CCoopWinScreen(CGameSystemPointers *systems);
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void SetState(int state);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  enum { ITEMS = 5 };
  enum EReward { MEDAL, MONEY, XP, TOKENS, REVERSE_MEDAL, CLASSIC_MEDAL, REWARDS };

  void AddModeText();
  void AddRewards();
  void AskForFreeplay();
  SSpriteInfo *GetRewardIcon(int kind);
  const std::string GetRewardText(const SWinScreenData &data, int kind);
  std::string GetMedalText(int medal);
  SSpriteInfo *GetMedalIcon(int medal);
  void ScaleBonus(float scale) {
    bonus.monkeyMoney *= scale;
    bonus.tokens *= scale;
    bonus.xp *= scale;
  }

  SWinScreenData won, bonus;                       // +0x400, bonus = with the event's part
  int phase;                                       // +0x4b0, 1 = the first reward came
  int unknown4b4;                                  // not set by the constructor
  bool preferred, team;                            // +0x4b8, a Preferred Monkey, a Monkey Team was used
  CBasePositionableObject *middle;                 // +0x4c0
  CQuickPlayBloons *left, *right;                  // +0x4c8
  CTextObject *modeText;                           // +0x4d8
  CWinRewardItem *items[ITEMS];                    // +0x4e0
  void *unknown508;                                // not set by the constructor
  CMainButton *quit, *replay;                      // +0x510
  boost::shared_ptr<CFont> rewardFont;             // +0x520
};

CCoopWinScreen::CCoopWinScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("CoopWinScreen", systems), phase(0), preferred(false), team(false), modeText(0), quit(0),
      replay(0) {
  unknown1fc = true;
  unknown1fd = true;
  left = 0;
  right = 0;
  for (int i = 0; i < ITEMS; i++) items[i] = 0;
  flags |= STOPS_INPUT;
}

void CCoopWinScreen::Draw() {
  CPopupScreenBase::Draw();
  if (left) left->Draw(true);
  if (right) right->Draw(true);
}

void CCoopWinScreen::SetState(int state) {
  CPopupScreenBase::SetState(state);
  if (state == 2 && systems->recorder->IsRecording()) {
    CGameMusicManager::Instance()->Unmute();
    systems->recorder->Stop();
  }
}

void CCoopWinScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  rewardFont = fonts->GetFont("oetztype_30");
  StartUsingAsset(CAssetBag::TEXTURE, "congrats_rewards_popup");
  StartUsingAsset(CAssetBag::TEXTURE, "medal_icons");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30");
  SetRow(1, 0, 0, -1);
  layout.cell = Vec2(130, 95);
  layout.columns = 5;
  layout.at = Vec2(0, 130);
  style.sheet = "newshared";
  style.iconSheet = "congrats_rewards_popup";
  style.colour = kColourButton;
  won = *static_cast<SWinScreenData *>(data);
  if (won.unknown2c) flags |= STOPS_DRAW;
  if (won.preferredScale > 1) {
    preferred = true;
    bonus = won;
    ScaleBonus(won.preferredScale * (won.buildingScale + 1));
  } else if (won.teamScale > 1) {
    team = true;
    bonus = won;
    ScaleBonus(won.teamScale);
  }

  std::string folder = "Assets/JSON/UILayout/";
  middle = new CBasePositionableObject;
  middle->MoveTo(0, -80);
  middle->SetParent(content);
  AddOnTop(middle, content, true, true);
  SetTitle(365);
  left = new CQuickPlayBloons(input, "", transitions, textures->GetCompoundSprite(folder, "congrats_rewards_bloons.json", true), 0, 0,
                              textures->GetSpriteInfoPtr("congrats_rewards_popup", "main_menu_pop"));
  left->SetParent(middle);
  left->MoveTo(Vec2(-162, 0));
  left->AddDelegate(SButtonDelegate(15, SButtonEvent::CLICKED, this));
  left->Reset();
  right = new CQuickPlayBloons(input, "", transitions, textures->GetCompoundSprite(folder, "congrats_rewards_bloons.json", true), 0, 0,
                               textures->GetSpriteInfoPtr("congrats_rewards_popup", "main_menu_pop"));
  right->SetParent(middle);
  right->MoveTo(Vec2(162, 0));
  right->AddDelegate(SButtonDelegate(15, SButtonEvent::CLICKED, this));
  right->Reset();

  if (!preferred && !team) {
    CSprite *monkey = new CSprite(0, -85, textures->GetSpriteInfoPtr("shared_sheet", "coop_monkey_03"), false);
    AddOnTop(monkey, content, true, true);
  } else {
    std::string iconName = preferred ? "preferred_monkey_icon" : "challenge_monkey_icon";
    unsigned text = preferred ? 3030 : 3037;
    CCompoundSprite *flare = new CCompoundSprite(
        Vec2(0, -85), textures->GetCompoundSprite("Assets/JSON/UILayout/", "spinning_flare.json", true), 0);
    flare->timeline->Loop(false);
    flare->SetParent(content);
    flare->SetScale(Vec2(0.6f, 0.6f));
    CSprite *icon = new CSprite(flare->GetPosition(), textures->GetSpriteInfoPtr("newshared", iconName), false);
    icon->SetScale(Vec2(0.75f, 0.75f));
    icon->SetParent(content);
    CTextObject *label = new CTextObject(flare->GetPosition() + Vec2(0, 30), smallFont, loc->GetText(text, 0));
    label->SetScale(Vec2(0.6f, 0.6f));
    label->SetColour(kColourCode, 0);
    label->SetParent(content);
  }
  AddModeText();
  if (systems->recorder->IsAvailable()) {
    replay = CreateModeButton("Replay", "newshared_button", "camera_icon", "", Vec2(0, 0));
    replay->SetLooksEnabled(systems->recorder->HasRecording());
  }
  quit = CreateModeButton("Quit", "newshared_button", "", loc->GetText(263, 0), Vec2(0, 0));
  AddRewards();
  Layout();
  ++systems->profile->coopGames;
  systems->profile->Save(files, true, true);
}

// The difficulty and the ally's name, or the name of the mode.
void CCoopWinScreen::AddModeText() {
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_24");
  modeText = new CTextObject(Vec2(0, 0), font, "");
  modeText->SetColour(kColourPlayer, 0);
  modeText->SetParent(middle);
  modeText->MoveTo(Vec2(0, -30));
  if (preferred || team) modeText->MoveYBy(10);
  AddOnTop(modeText, content, true, true);
  switch (systems->mode->map) {
  case 0: {
    std::string difficulty = loc->GetText(std::string("LOC_GM_") + kDifficultyNames[(unsigned)systems->mode->difficulty], 0);
    std::string text = StringHelper::Format(loc->GetText(381, 0), systems->mode->playerNames[1].c_str(), difficulty.c_str());
    modeText->SetWrapWidth(CScreen::Instance()->width / 2, true);
    modeText->SetText(text);
    modeText->SetColourOf(CColour(255, 255, 255, 255), difficulty);
    break;
  }
  case 1: modeText->SetText(loc->GetText(368, 0)); break;
  case 2: modeText->SetText(loc->GetText(369, 0)); break;
  }
}

void CCoopWinScreen::AddRewards() {
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30");
  int count = 0;
  for (int kind = 0; count < unsigned(ITEMS) && kind != REWARDS;) {
    std::string text, better;
    SSpriteInfo *info = 0;
    do {
      info = GetRewardIcon(kind);
      text = GetRewardText(won, kind);
      if (preferred || team) better = GetRewardText(bonus, kind);
      ++kind;
    } while (info == 0 && kind != REWARDS);
    if (!info) continue;
    CSprite *icon = new CSprite(0, 0, info, false);
    SSpriteInfo *spark = textures->GetSpriteInfoPtr("congrats_rewards_popup", "sparkle");
    items[count] = new CWinRewardItem(systems, icon, font, text, better, spark, 1.0f, 1.15f, 0, false);
    items[count]->SetParent(content);
    AddOnTop(items[count], content, true, true);
    ++count;
  }
  float middle = (count - 1) * 0.5f;
  for (int i = 0; i != count; i++) {
    items[i]->SetX(-100.0f * middle + i * 100.0f);
    items[i]->SetY(20);
    items[i]->visible = true;
    if (preferred || team) items[i]->MoveYBy(10);
  }
}

void CCoopWinScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (left) left->UpdateInput(dt);
  if (right) right->UpdateInput(dt);
}

void CCoopWinScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  for (int i = 0; i < ITEMS; i++) {
    if (items[i]) {
      items[i]->Update(dt);
      if (items[i]->IsDone() && i + 1 < ITEMS && items[i + 1] && !items[i + 1]->started && !items[i + 1]->IsDone()) items[i + 1]->Start();
    }
  }
  if (left) left->Update(dt);
  if (right) right->Update(dt);
  if (phase == 0) {
    phase = 1;
    if (items[0] && !items[0]->started) items[0]->Start();
  }
  if (replay && !replay->looksEnabled && systems->recorder->HasRecording()) replay->SetLooksEnabled(true);
}

void CCoopWinScreen::Show() { CPopupScreenBase::Show(); }

void CCoopWinScreen::Uninit() {
  CPopupScreenBase::Uninit();
  input->Reset();
}

void CCoopWinScreen::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(quit, event);
  }
}

void CCoopWinScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == quit) {
    AskForFreeplay();
    ClosePopup();
  } else if (button == replay) {
    systems->recorder->ShowLast();
  } else if (button == left || button == right) {
    CQuickPlayBloons *bloons = static_cast<CQuickPlayBloons *>(button);
    if (!bloons->IsPopping()) bloons->Pop();
  }
}

void CCoopWinScreen::AskForFreeplay() {
  parent->Add(CreateScreen("CoopFreeplayChoice", CScreen::Instance()->device, systems), &won, -1, 0);
}

void CCoopWinScreen::OnChildScreen(const std::string &name, bool opens) {}

SSpriteInfo *CCoopWinScreen::GetRewardIcon(int kind) {
  switch (kind) {
  case MEDAL: return GetMedalIcon(won.medal);
  case MONEY:
    if (won.monkeyMoney) return textures->GetSpriteInfoPtr("shared_sheet", "monkey_money_icon_shared");
    break;
  case XP:
    if (won.xp) return textures->GetSpriteInfoPtr("congrats_rewards_popup", "xp_icon");
    break;
  case TOKENS:
    if (won.tokens) return textures->GetSpriteInfoPtr("shared_sheet", "tokens_icon_shared");
    break;
  case REVERSE_MEDAL:
    if (won.extraMedal) return textures->GetSpriteInfoPtr("medal_icons", "reverse_coop_medal");
    break;
  case CLASSIC_MEDAL:
    if (won.extraMedal2) return textures->GetSpriteInfoPtr("medal_icons", "classic_coop_medal");
    break;
  }
  return 0;
}

const std::string CCoopWinScreen::GetRewardText(const SWinScreenData &data, int kind) {
  switch (kind) {
  case MEDAL: return GetMedalText(data.medal);
  case MONEY: return "$" + FormatNumber(data.monkeyMoney, loc->GetText(2, 0));
  case XP: return StringHelper::Format("%u %s", data.xp, loc->GetText(3159, 0).c_str());
  case TOKENS: return StringHelper::Format("%llu %s", data.tokens, (data.tokens == 1 ? loc->GetText(372, 0) : loc->GetText(373, 0)).c_str());
  case REVERSE_MEDAL: return loc->GetText(371, 0);
  case CLASSIC_MEDAL: return loc->GetText(378, 0);
  }
  return "";
}

std::string CCoopWinScreen::GetMedalText(int medal) {
  switch (medal) {
  case 1: return loc->GetText(374, 0);
  case 4: return loc->GetText(375, 0);
  case 8: return loc->GetText(376, 0);
  case 32: return loc->GetText(377, 0);
  case 64: return loc->GetText(378, 0);
  }
  return "";
}

SSpriteInfo *CCoopWinScreen::GetMedalIcon(int medal) {
  switch (medal) {
  case 1: return textures->GetSpriteInfoPtr("medal_icons", "bronze_coop_medal");
  case 4: return textures->GetSpriteInfoPtr("medal_icons", "silver_coop_medal");
  case 8: return textures->GetSpriteInfoPtr("medal_icons", "gold_coop_medal");
  case 32: return textures->GetSpriteInfoPtr("medal_icons", "impoppable_coop_medal");
  case 64: return textures->GetSpriteInfoPtr("medal_icons", "classic_coop_medal");
  }
  return 0;
}
