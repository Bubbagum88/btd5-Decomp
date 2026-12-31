// The prizes at the end of an odyssey (COdysseyResultsPanel, its name is in the binary; member names are ours).
// CreateDisplay (0x506180) isn't written yet.
// MATCH 0x505fe4 _ZN20COdysseyResultsPanelC2EP21COdysseyResultsScreenRKN5boost10shared_ptrI5CFontEEP19CGameSystemPointers4Vec2
// MATCH 0x506f98 _ZN20COdysseyResultsPanelD2Ev
// MATCH 0x507024 _ZN20COdysseyResultsPanelD0Ev
// NEAR  0x5070b8 _ZN20COdysseyResultsPanel9AddRewardERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_jS8_12SFloatColour
// MATCH 0x507448 _ZN20COdysseyResultsPanel6UpdateERKf
// MATCH 0x5076a8 _ZN20COdysseyResultsPanel7CollectEv
// MATCH 0x50772c _ZN20COdysseyResultsPanel4DrawEb
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "odyssey_reward_item.h"
#include "track_selection.h"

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
