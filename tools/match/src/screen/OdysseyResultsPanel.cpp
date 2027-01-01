// The prizes at the end of an odyssey (COdysseyResultsPanel, its name is in the binary; member names are ours).
// NEAR 0x506180 _ZN20COdysseyResultsPanel13CreateDisplayEv
// MATCH 0x505fe4 _ZN20COdysseyResultsPanelC2EP21COdysseyResultsScreenRKN5boost10shared_ptrI5CFontEEP19CGameSystemPointers4Vec2
// MATCH 0x506f98 _ZN20COdysseyResultsPanelD2Ev
// MATCH 0x507024 _ZN20COdysseyResultsPanelD0Ev
// NEAR  0x5070b8 _ZN20COdysseyResultsPanel9AddRewardERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_jS8_12SFloatColour
// MATCH 0x507448 _ZN20COdysseyResultsPanel6UpdateERKf
// MATCH 0x5076a8 _ZN20COdysseyResultsPanel7CollectEv
// MATCH 0x50772c _ZN20COdysseyResultsPanel4DrawEb
// NEAR  0x50776c _ZNK5boost2io17bad_format_string4whatEv
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "odyssey_reward_item.h"
#include "track_selection.h"
#include "flag_string_convertor.h"

class CMultipliers {
public:
  static CMultipliers *Get();                      // 0x435530
  float Find(int kind);                            // 0x43594c
};
static inline SFloatColour ToFloat(const CColour &c) {
  SFloatColour f = {c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f};
  return f;
}
// What an odyssey of one difficulty gives; only the two lists are read here.
struct SOdysseyReward {
  __attribute__((always_inline)) ~SOdysseyReward() {}  // in line in the game
  char values[0x1b];                               // not read here
  CGameRewardData::Counts agents, towers;          // +0x20
};
// The parts of the odyssey manager used here, names are guesses.
struct SOdysseyEarned {
  char unknown0[0x38];
  int difficulty;                                  // +0x38
  char unknown3c[0x14];
  int money, tokens, trophies, agents, towers;     // +0x50
  char unknown64[0x190 - 0x64];
  SOdysseyReward rewards[3];                       // +0x190
};

// The screen the panel is made for; only what the panel uses.
class COdysseyResultsScreen {
public:
  void *unused0;
  CTextureManager *textures;                       // +0x8
  void *unused10;
  CTouchInput *touch;                              // +0x18
  void *unused20;
  CFontManager *fonts;                             // +0x28
  void *unused30[29];
  void *unknown118;                                // +0x118
};

class COdysseyResultsPanel : public CBasePositionableObject {
public:
  COdysseyResultsPanel(COdysseyResultsScreen *screen, const boost::shared_ptr<CFont> &font, CGameSystemPointers *systems,
                       Vec2 at);                   // 0x505fe4
  virtual ~COdysseyResultsPanel();
  virtual void Draw(bool withChildren);           // bool in the game, the base here says int
  virtual void Update(const float &dt);
  void CreateDisplay();                            // 0x506180
  void AddReward(const std::string &sheet, const std::string &name, unsigned amount, const std::string &format,
                 SFloatColour colour);             // 0x5070b8, name is a guess
  void Collect();                                  // 0x5076a8, name is a guess

  COdysseyResultsScreen *screen;                   // +0xc8
  void *unknownd0;                                 // +0xd0
  CFontManager *fonts;                             // +0xd8
  CTextureManager *textures;                       // +0xe0
  void *unknowne8;
  boost::shared_ptr<CFont> font;                   // +0xf0
  CBasePositionableObject *holder, *middle, *layer;  // +0x100
  std::vector<COdysseyRewardItem *> rewards;       // +0x118
  CBuildingName *title;                            // +0x130
  CGameSystemPointers *systems;                    // +0x138
  unsigned count;                                  // +0x140, prizes to be added
  bool isDone, isStarted, isCollected, isCollecting;  // +0x144
  Vec2 at;                                         // +0x148
};

COdysseyResultsPanel::COdysseyResultsPanel(COdysseyResultsScreen *screen, const boost::shared_ptr<CFont> &font,
                                           CGameSystemPointers *systems, Vec2 at)
    : screen(screen), unknownd0(screen->unknown118), fonts(screen->fonts), textures(screen->textures), font(font),
      title(NULL), systems(systems), count(0), isDone(false), isStarted(false), isCollected(false),
      isCollecting(false), at(at) {
  holder = new CBasePositionableObject();
  holder->SetPosition(0, 0);
  AddChild(holder);
  middle = new CBasePositionableObject();
  middle->SetPosition(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2);
  layer = new CBasePositionableObject();
  layer->SetParent(holder);
  CreateDisplay();
}

COdysseyResultsPanel::~COdysseyResultsPanel() {}

void COdysseyResultsPanel::CreateDisplay() {
  SOdysseyEarned *odyssey = static_cast<SOdysseyEarned *>(unknownd0);
  count = 0;
  SOdysseyReward reward = odyssey->rewards[odyssey->difficulty];
  int money = odyssey->money, tokens = odyssey->tokens, trophies = odyssey->trophies;
  int agents = odyssey->agents, towers = odyssey->towers;
  if (money > 0) ++count;
  if (tokens > 0) ++count;
  if (agents > 0) count += reward.agents.size();
  if (towers > 0) count += reward.towers.size();

  // The first argument of the constructor is really the game's systems.
  CGameSystemPointers *&game = reinterpret_cast<CGameSystemPointers *&>(screen);
  if (trophies > 0) {
    std::string text = FormatNumber(StringHelper::Format("%lu", trophies), game->loc->GetText(2, NULL)) +
                       game->loc->GetText(3160, NULL);
    title = new CBuildingName(font, game->sequencer, 0);
    title->SetName(text);
    title->SetParent(this);
    title->SetPosition(Vec2(0, CScreen::Instance()->height / 2 + 26));
    title->SetScale(1.4f, 1.4f);
    title->SetColour(CColour::kOffer, 0);
    title->SetDelay(0.3f);
    title->HideLetters();
  }

  if (agents > 0) {
    for (CGameRewardData::Counts::iterator it = reward.agents.begin(); it != reward.agents.end(); ++it) {
      CTowerFactory::Info *info =
          game->towerFactory->GetInfoByType(CGameRewardData::GetProAgentIfUnlocked(it->first, *game));
      if (!info) continue;
      unsigned amount = it->second;
      std::string icon = info->avatar;
      if (icon == "") {
        NKAssertReporter::Instance()->Report("Game/Objects/UI/OdysseyResultsPanel.cpp",
                                             "void COdysseyResultsPanel::CreateDisplay()", 141,
                                             "NO ICON FOUND FOR AGENT %s", icon.c_str());
      } else {
        AddReward("special_agent_hut_avatars_icons", icon, amount, "x%d", ToFloat(CColour::kWhite));
      }
    }
  }

  if (towers > 0) {
    for (CGameRewardData::Counts::iterator it = reward.towers.begin(); it != reward.towers.end(); ++it) {
      unsigned long type = it->first;
      if (!game->towerFactory->GetInfoByType(type)) continue;
      unsigned amount = it->second;
      std::string icon = reinterpret_cast<CFlagStringConvertor *>(
                             reinterpret_cast<char *>(game->towerFactory) + 0x80)->Name(0, type) + "_avatar";
      if (icon == "") {
        NKAssertReporter::Instance()->Report("Game/Objects/UI/OdysseyResultsPanel.cpp",
                                             "void COdysseyResultsPanel::CreateDisplay()", 162,
                                             "NO ICON FOUND FOR TOWER %s", icon.c_str());
      } else {
        AddReward("basic_avatars", icon, amount, "x%d", ToFloat(CColour::kWhite));
      }
    }
  }

  if (tokens > 0) AddReward("shared_sheet", "tokens_icon_shared", tokens, "%d", ToFloat(CColour::kLabel));
  if (money > 0) {
    float multiplier = CMultipliers::Get()->Find(101);
    AddReward("shared_sheet", "monkey_money_icon_shared", multiplier * money, "$%d", ToFloat(CColour::kMoney));
  }
}

void COdysseyResultsPanel::Draw(bool withChildren) {
  vf41(0);
  if (withChildren) CBasePositionableObject::vf47();
}

void COdysseyResultsPanel::Update(const float &dt) {
  if (rewards.empty() && !isDone) {
    NKAssertReporter::Instance()->Report("Game/Objects/UI/OdysseyResultsPanel.cpp",
                                        "virtual void COdysseyResultsPanel::Process(const GameTime &)", 277,
                                        "Odyssey rewards list empty :/");
    isDone = true;
    isCollecting = true;
  }
  if (isStarted) {
    if (!isDone) {
      if (!rewards.empty() && !rewards[0]->isShown) rewards[0]->Appear();
      int counted = 0;
      for (unsigned i = 0; i < rewards.size(); ++i) {
        rewards[i]->Update(dt);
        if (rewards[i]->HasCounted()) {
          if (i + 1 < rewards.size() && !rewards[i + 1]->isShown && !rewards[i + 1]->HasCounted()) rewards[i + 1]->Appear();
          ++counted;
        }
      }
      if (counted == rewards.size()) {
        if (title) title->Show();
        isDone = true;
      }
      return;
    }
  } else if (!isDone) {
    return;
  }
  if (title) title->Update(dt);
  for (unsigned i = 0; i < rewards.size(); ++i) rewards[i]->Update(dt);
  if (!rewards.empty() && !rewards[0]->isShown) rewards[0]->Appear();
  if (isCollecting) {
    bool all = true;
    for (unsigned i = 0; i < rewards.size(); ++i) {
      if (!rewards[i]->isHiding)
        all = false;
      else
        all = rewards[i]->HasHidden() && all;
    }
    if (all) {
      isCollected = true;
      isCollecting = false;
    }
  }
}

void COdysseyResultsPanel::AddReward(const std::string &sheet, const std::string &name, unsigned amount,
                                     const std::string &format, SFloatColour colour) {
  unsigned total = count;
  unsigned index = rewards.size();
  SSpriteInfo *info = textures->GetSpriteInfoPtr(sheet, name);
  CSprite *icon = new CSprite(Vec2(0, 0), info, false);
  SSpriteInfo *sparkle = textures->GetSpriteInfoPtr("congrats_rewards_popup", "sparkle");
  COdysseyRewardItem *item =
      new COdysseyRewardItem(systems->sequencer, icon, font, amount, format, sparkle, colour);
  Vec2 to(at.x + (float)((int)(total * -120) / 2 + 60) + (float)(int)(index * 120), at.y + (float)(CScreen::Instance()->height / 3));
  item->SetPosition(at);
  item->FlyTo(to);
  item->SetParent(layer);
  rewards.push_back(item);
}

void COdysseyResultsPanel::Collect() {
  if (isDone && !isCollected && screen->touch->IsTouched(0, 1)) {
    isCollecting = true;
    for (unsigned i = 0; i < rewards.size(); ++i)
      if (!rewards[i]->isHiding) rewards[i]->Hide();
  }
}
