// The panel beside the odyssey's path (COdysseyInfoPanel, its name is in the binary; member names are ours).
// NEAR 0x501a64 _ZN17COdysseyInfoPanel6UpdateERKf
// NEAR 0x501d68 _ZN17COdysseyInfoPanel13UpdateTouchesERKf
// NEAR 0x501184 _ZN17COdysseyInfoPanel10UpdateTimeEv
// NEAR 0x4ffe6c _ZN17COdysseyInfoPanel10BuildTextsEv
// NEAR 0x4ff294 _ZN17COdysseyInfoPanelC1EP19CGameSystemPointersPvS2_N5boost10shared_ptrI5CFontEES6_S6_b
// NEAR 0x500730 _ZN17COdysseyInfoPanel4FillEv
// Only the small methods are written; the constructor (0x4ff294), Build (0x4ffe6c), Fill (0x500730) and others aren't.
// MATCH 0x4ffd7c _ZN17COdysseyInfoPanel5ClearEv
// NEAR  0x5005e4 _ZN17COdysseyInfoPanel11RebuildListEv
// MATCH 0x501034 _ZN17COdysseyInfoPanelD2Ev
// MATCH 0x50116c _ZN17COdysseyInfoPanelD0Ev
// MATCH 0x50150c _ZN12SOdysseyPathD2Ev
// MATCH 0x501f9c _ZNK17COdysseyInfoPanel6IsBusyEv
// MATCH 0x501fb4 _ZN17COdysseyInfoPanel4ShowEv
// MATCH 0x50236c _ZN17COdysseyInfoPanel6ReplayEv
// MATCH 0x5025e4 _ZN17COdysseyInfoPanel8SetShownEb
// MATCH 0x5025f8 _ZN17COdysseyInfoPanel8ParkListEv
// MATCH 0x502624 _ZN17COdysseyInfoPanel10UpdateListEv
// MATCH 0x502634 _ZN17COdysseyInfoPanel11DrawOverlayEv
// MATCH 0x502648 _ZN17COdysseyInfoPanel9SetLockedEb
// MATCH 0x5026e0 _ZN17COdysseyInfoPanel10PlaceSignsEv
// MATCH 0x502798 _ZNSt6__ndk16vectorI11SOdysseyMapNS_9allocatorIS1_EEED2Ev
// MATCH 0x502814 _ZNSt6__ndk113__vector_baseI11SOdysseyMapNS_9allocatorIS1_EEED2Ev
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "game_screen.h"
#include "menu.h"

// The list of maps beside the panel (COdysseyPathDisplay), only what the panel calls.
class COdysseyPathDisplay : public CBasePositionableObject {
public:
  COdysseyPathDisplay(CGameSystemPointers *systems, void *owner, int difficulty, boost::shared_ptr<CFont> font);  // 0x503d4c
  int GetWidth() const;                            // 0x504f88, name is a guess
  void Appear();                                   // 0x505098, name is a guess
  void Enter();                                    // 0x505284, name is a guess
  void SetProgress(int reached, bool unknown);     // 0x504ef0, name is a guess
  struct Scroller {
    char pad0[0x12c];
    float spacing;                                 // +0x12c
  };
  char padc8[0x140 - 0xc8];
  Scroller *scroller;                              // +0x140
  char pad148[0x1b0 - 0x148];
  bool IsStopped() const;                          // 0x505470, name is a guess
  void SetDimmed(bool on);                         // 0x504fac, name is a guess
  void RefreshEnd();                               // 0x505074, name is a guess
  void UpdateTouches(const float &dt);             // 0x504e38, name is a guess
};

struct SOdysseyMap {
  std::string name;
  int value;
};
// A JSON object whose copy constructor is a function of its own in the game (0x37f310).
struct SOdysseyRules {
  SOdysseyRules(const SOdysseyRules &other);
  json_spirit::mObject object;
};
// One of the ways through an odyssey; only what the panel reads.
struct SOdysseyPath {
  long unknown0;
  std::vector<SOdysseyMap> maps;                   // +0x8
  SOdysseyRules rules;                             // +0x20, the name is a guess
};
// The odyssey's manager, only what the panel calls.
class COdysseyManager {
public:
  std::string GetTimeLeftText() const;             // 0x429fd4, name is a guess
  int unknown0;
  int state;                                       // +0x4, above 0 = an odyssey is under way
  char pad8[0x38 - 0x8];
  int difficulty;                                  // +0x38, name is a guess
  char pad3c[0x40 - 0x3c];
  int lives;                                       // +0x40, name is a guess
  int reached[(0xe8 - 0x44) / 4];                  // +0x44, how far each way has got
  SOdysseyPath paths[3];                           // +0xe8
};

class COdysseyInfoPanel : public CBasePositionableObject {
public:
  COdysseyInfoPanel(CGameSystemPointers *systems, void *owner, void *button, boost::shared_ptr<CFont> font,
                    boost::shared_ptr<CFont> smallFont, boost::shared_ptr<CFont> unused, bool unknown);  // 0x4ff294
  virtual ~COdysseyInfoPanel();                    // 0x501034
  virtual void Update(const float &dt);            // 0x501a64
  void Clear();                                    // 0x4ffd7c
  void UpdateTime();                               // 0x501184, name is a guess
  void RebuildList();                              // 0x5005e4, name is a guess
  void Replay();                                   // 0x50236c, name is a guess
  void BuildTexts();                               // 0x4ffe6c, name is a guess
  void Fill();                                     // 0x500730, name is a guess
  void AddItems();                                 // 0x501594, name is a guess
  void Slide(float by) {
    Vec2 to(list->GetOwnPosition().x + by, list->GetOwnPosition().y);
    float high = sliding ? -150 : 0;
    float low = (sliding ? 0 : 150) - listHeight;
    to.x = std::max(std::min(to.x, high), low);
    if (to.x < -300) scrolled = true;
    list->SetX(to.x);
  }
  void Show();                                     // 0x501fb4, name is a guess
  bool IsBusy() const;                             // 0x501f9c
  void SetShown(bool on);                          // 0x5025e4
  void ParkList();                                 // 0x5025f8, name is a guess
  void UpdateList();                               // 0x502624, name is a guess
  void DrawOverlay();                              // 0x502634
  void SetLocked(bool delayed);                    // 0x502648
  void UpdateTouches(const float &dt);             // 0x501d68
  void PlaceSigns();                               // 0x5026e0, name is a guess

  CGameSystemPointers *systems;                    // +0xc8
  COdysseyManager *odyssey;                        // +0xd0
  CFontManager *fonts;                             // +0xd8
  CTextureManager *textures;                       // +0xe0
  boost::shared_ptr<CFont> font, smallFont;        // +0xe8
  CBasePositionableObject *holder, *list;          // +0x108
  CBasePositionableObject *overlay, *borderHolder; // +0x118
  CCompoundSprite *sea;                            // +0x128
  CBasePositionableObject *rewardText;             // +0x130
  CCompoundSprite *sundial, *header, *border, *ship;  // +0x138
  CBasePositionableObject *pulse;                  // +0x158
  CBasePositionableObject *ribbon, *stamp, *shade;  // +0x160
  CTextObject *bottomSign;                         // +0x178
  void *unknown180;
  void *button;                                    // +0x188
  int shownDifficulty;                             // +0x190
  int unknown194;
  COdysseyPathDisplay *path;                       // +0x198
  Vec2 margin;                                     // +0x1a0, names are guesses
  void *owner;                                     // +0x1a8, what it is isn't traced
  CTextObject *title;                              // +0x1b0
  CTextObject *locked;                             // +0x1b8
  CTextObject *line1, *line2, *line3;              // +0x1c0
  CSprite *life1, *life2;                          // +0x1d8
  std::vector<CBasePositionableObject *> items;    // +0x1e8
  bool hasButton, unknown201;                      // +0x200
  int listLeft;                                    // +0x204
  int width, height;                               // +0x208
  int listHeight;                                  // +0x210, name is a guess
  Vec2 spacing;                                    // +0x214
  bool held, sliding;                              // +0x21c
  bool unknown21e, ends;                           // +0x21f, set when the odyssey has an end time (a guess)
  Vec2 lastTouch;                                  // +0x220
  int state;                                       // +0x228
  std::vector<int> itemMoves;                      // +0x230
  int move;                                        // +0x248
  int lockedFade;                                  // +0x24c
  bool scrolled;                                   // +0x250
};

extern const std::string kOdysseyEndLayouts[];      // one per difficulty, name is a guess

// Over, or nothing left to run.
static inline bool IsOver(CTransitions *t, int id) {
  if (!t->Resolve(&id, false)) return false;
  CTransitions::Sequence *s = t->sequences[id];
  if (s->current < 0 || s->current >= (int)s->steps.size()) return true;
  return (s->steps[s->current]->state & ~1) == 2;
}

COdysseyInfoPanel::COdysseyInfoPanel(CGameSystemPointers *systems, void *owner, void *button, boost::shared_ptr<CFont> font,
                                     boost::shared_ptr<CFont> smallFont, boost::shared_ptr<CFont> unused, bool unknown)
    : systems(systems), odyssey(reinterpret_cast<COdysseyManager *>(systems->hunt)), fonts(systems->fonts),
      textures(systems->textures), font(font), smallFont(smallFont), sea(NULL), rewardText(NULL), sundial(NULL),
      header(NULL), border(NULL), ship(NULL), pulse(NULL), ribbon(NULL), stamp(NULL), shade(NULL), bottomSign(NULL),
      button(button), path(NULL), margin(20, 10), owner(owner), title(NULL), locked(NULL), line1(NULL), line2(NULL),
      line3(NULL), life1(NULL), life2(NULL), hasButton(button != NULL), unknown201(unknown), sliding(true), unknown21e(false), ends(false), lastTouch(0, 0), state(0), lockedFade(-1),
      scrolled(false) {
  listLeft = CScreen::Instance()->width * 0.2f + -CScreen::Instance()->width / 2;
  width = 200;
  height = -80;
  spacing = Vec2(10, 20);
  holder = new CBasePositionableObject;
  holder->SetPosition(0, 0);
  AddChild(holder);
  list = new CBasePositionableObject;
  list->SetPosition(0, 0);
  AddChild(list);
  overlay = new CBasePositionableObject;
  overlay->SetPosition(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2);

  int h = CScreen::Instance()->height;
  sea = new CCompoundSprite(Vec2(0, 0), this->systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/", "odyssey_sea.json", true), 0);
  sea->SetParent(list);
  sea->RecalculateExtents(false);
  sea->timeline->Loop(true);
  sea->SetPosition(190, (int)(h * -0.13));

  header = new CCompoundSprite(Vec2(0, 0), this->systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/", "odyssey_header.json", true), 0);
  header->SetParent(overlay);
  header->SetPosition(0, -CScreen::Instance()->height / 2);
  header->timeline->Loop(true);

  sundial = new CCompoundSprite(Vec2(0, 0), this->systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/", "odyssey_sundail.json", true), 0);
  sundial->SetParent(overlay);
  sundial->SetPosition(CScreen::Instance()->width / 2 - 50, 20 - CScreen::Instance()->height / 2);
  sundial->timeline->Loop(true);

  CCompoundSprite *half = new CCompoundSprite(Vec2(sundial->GetScaledWidth(), 0), this->systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/", "odyssey_sundail.json", true), 0);
  half->SetScaleX(-1);
  half->SetParent(sundial);

  int borderHeight = CScreen::Instance()->height;
  int shipHeight = CScreen::Instance()->height;
  border = new CCompoundSprite(Vec2(0, 0), this->systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/", "odyssey_border.json", true), 0);
  border->SetParent(overlay);
  border->SetPosition(0, (int)(borderHeight * 0.3));
  border->timeline->Loop(true);

  borderHolder = new CBasePositionableObject;
  borderHolder->SetPosition(0, -2);
  borderHolder->SetParent(border);

  ship = new CCompoundSprite(Vec2(0, 0), this->systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/", "odyssey_ship_icon.json", true), 0);
  ship->SetParent(overlay);
  float y = (int)(shipHeight * 0.4);
  ship->SetPosition(100 - CScreen::Instance()->width / 2, y);
  ship->timeline->Loop(true);

  int difficulty = odyssey->difficulty;
  pulse = new CCompoundSprite(
      Vec2(0, 0), this->systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/", kOdysseyEndLayouts[difficulty], true), 0);
  pulse->SetParent(overlay);
  pulse->SetPosition(CScreen::Instance()->width / 2 - 100, y);

  Clear();
  BuildTexts();
  RebuildList();
  Fill();
}

COdysseyInfoPanel::~COdysseyInfoPanel() {
  Clear();
  DeleteChildren();
}

void COdysseyInfoPanel::Clear() {
  for (size_t i = 0; i < itemMoves.size(); ++i) systems->sequencer->DeleteTransition(itemMoves[i]);
  itemMoves.clear();
  systems->sequencer->DeleteTransition(move);
  if (stamp) {
    delete stamp;
    stamp = NULL;
  }
  if (ribbon) {
    delete ribbon;
    ribbon = NULL;
  }
  if (shade) {
    delete shade;
    shade = NULL;
  }
  if (rewardText) {
    delete rewardText;
    rewardText = NULL;
  }
  RemoveChild(path);
  if (path) {
    delete path;
    path = NULL;
  }
}

void COdysseyInfoPanel::Update(const float &dt) {
  if (state != 0) {
    bool all = true;
    for (size_t i = 0; i < items.size() && itemMoves.size() == items.size(); ++i) {
      {
        items[i]->ScaleTo(systems->sequencer->Value(itemMoves[i]));
        all &= IsOver(systems->sequencer, itemMoves[i]);
      }
    }
    if (itemMoves.size() == items.size()) {
      if (!IsOver(systems->sequencer, move))
        pulse->ScaleTo(systems->sequencer->Value(move));
      else if (all)
        state = 0;
    }
  }
  if (lockedFade != -1 && locked && !IsOver(systems->sequencer, lockedFade)) {
    locked->SetAlpha(systems->sequencer->Value(lockedFade));
  }
  if (shade) shade->Update(dt);
  if (sea) sea->Update(dt);
  if (rewardText) rewardText->Update(dt);
  if (border) border->UpdateAll(dt);
  if (overlay) overlay->UpdateAll(dt);
  path->Update(dt);
  UpdateTime();
}

bool COdysseyInfoPanel::IsBusy() const { return state != 0 || path->IsStopped(); }

void COdysseyInfoPanel::SetShown(bool on) {
  if (path) path->SetDimmed(on);
}

void COdysseyInfoPanel::ParkList() {
  list->SetY(-50);
  sliding = false;
}

void COdysseyInfoPanel::UpdateList() {
  if (path) path->RefreshEnd();
}

void COdysseyInfoPanel::DrawOverlay() { overlay->Draw(1); }

void COdysseyInfoPanel::SetLocked(bool delayed) {
  if (lockedFade != -1) return;
  lockedFade = systems->sequencer->Create(0, 1, 0.5f, 0, 0, true);
  if (delayed) systems->sequencer->SetDelay(lockedFade, 1, 1);
  locked->SetAlpha(0);
  locked->SetVisible(true);
}

void COdysseyInfoPanel::PlaceSigns() {
  sundial->SetPosition(CScreen::Instance()->width / 2 - 50, 20 - CScreen::Instance()->height / 2);
  bottomSign->SetPosition(CScreen::Instance()->width / 2 - 10, 20 - CScreen::Instance()->height / 2);
}

void COdysseyInfoPanel::UpdateTouches(const float &dt) {
  if (!sliding || state != 0 || path->IsStopped()) {
    path->UpdateTouches(dt);
    return;
  }
  bool down = systems->touch->IsTouched(0, 2);
  float moved = 0;                                // squared
  if (down || systems->touch->IsTouched(0, 8)) {
    Vec2 at = systems->touch->GetPosition(0, down ? 1 : 3);
    Vec2 start = systems->touch->GetPosition(0, 0);
    moved = (at.x - start.x) * (at.x - start.x) + (at.y - start.y) * (at.y - start.y);
  }
  if (moved < 100) path->UpdateTouches(dt);
  if (systems->touch->IsTouched(0, 2)) {
    held = false;
    Vec2 at = systems->touch->GetPosition(0, 1);
    if (!systems->touch->IsTouched(0, 1)) {
      Slide(at.x - lastTouch.x);
    }
    lastTouch = at;
  } else if (systems->touch->IsTouched(0, 8)) {
    if (!held) {
      held = true;
      systems->touch->Reset();
    }
  }
}

void COdysseyInfoPanel::UpdateTime() {
  std::string left = odyssey->GetTimeLeftText().c_str();
  bottomSign->SetText(StringHelper::Format(systems->loc->GetText(302, NULL), left.c_str()));
  if (ends) {
    std::string format = systems->loc->GetText(310, NULL).c_str();
    std::string text = StringHelper::Format(systems->loc->GetText(305, NULL).c_str(), left.c_str());
    locked->SetWrap(CScreen::Instance()->width - 20, true);
    locked->SetText(text);
  }
}

void COdysseyInfoPanel::RebuildList() {
  int difficulty = odyssey->difficulty;
  if (path) {
    RemoveChild(path);
    if (path) {
      delete path;
      path = NULL;
    }
  }
  path = new COdysseyPathDisplay(systems, owner, difficulty, smallFont);
  path->SetParent(list);
  path->SetPosition(path->GetWidth() / 2, -20);
}

void COdysseyInfoPanel::Replay() {
  state = -1;
  for (size_t i = 0; i < itemMoves.size(); ++i) systems->sequencer->DeleteTransition(itemMoves[i]);
  itemMoves.clear();
  float delay = 0;
  for (size_t i = 0; i < items.size(); ++i) {
    items[i]->SetScale(1, 1);
    int id = systems->sequencer->Create(1, 0, 0.15f, 5, 0, true);
    systems->sequencer->SetDelay(id, delay, 1);
    itemMoves.push_back(id);
    delay += 0.1f;
  }
  if (pulse) {
    pulse->SetScale(1, 1);
    systems->sequencer->DeleteTransition(move);
    move = systems->sequencer->Create(1, 0, 0.15f, 5, 0, true);
    systems->sequencer->SetDelay(move, delay, 1);
  }
  path->Appear();
}


void COdysseyInfoPanel::Show() {
  state = 1;
  for (size_t i = 0; i < itemMoves.size(); ++i) systems->sequencer->DeleteTransition(itemMoves[i]);
  itemMoves.clear();
  float delay = 0;
  for (size_t i = 0; i < items.size(); ++i) {
    items[i]->SetScale(0, 0);
    int id = systems->sequencer->Create(0, 1, 0.15f, 6, 0, true);
    systems->sequencer->SetDelay(id, delay, 1);
    itemMoves.push_back(id);
    delay += 0.1f;
  }
  if (pulse) {
    delete pulse;
    pulse = NULL;
  }
  int difficulty = odyssey->difficulty;
  pulse = new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/", kOdysseyEndLayouts[difficulty], true), 0);
  pulse->SetParent(overlay);
  pulse->SetPosition(CScreen::Instance()->width / 2 - 100, CScreen::Instance()->height * 0.4);
  pulse->SetScale(0, 0);
  move = systems->sequencer->Create(0, 1, 0.15f, 6, 0, true);
  systems->sequencer->SetDelay(move, delay, 1);
  path->Enter();
}

void COdysseyInfoPanel::BuildTexts() {
  int height = CScreen::Instance()->height;
  int width = CScreen::Instance()->width;
  (void)width;
  float y = height * 0.3;
  title = new CTextObject(Vec2(0, 0), font, "");
  title->SetPosition(0, y);
  title->SetParent(overlay);
  if (odyssey->state > 1) {
    line1 = new CTextObject(Vec2(0, 0), font, systems->loc->GetText(308, NULL));
    y += 20;
    line1->SetPosition(0, y);
    line1->SetParent(overlay);
    std::string text = "";
    if (odyssey->state >= 3)
      ends = true;
    else
      text = systems->loc->GetText(309, NULL).c_str();
    locked = new CTextObject(Vec2(0, 0), font, text);
    locked->SetWrap(CScreen::Instance()->width - 140, true);
    locked->SetPosition(0, y + -60);
    locked->SetParent(overlay);
    locked->SetVisible(false);
  } else {
    line1 = new CTextObject(Vec2(0, 0), smallFont, "");
    y += -20;
    line1->SetPosition(0, y);
    line1->SetParent(overlay);
    line2 = new CTextObject(Vec2(0, 0), smallFont, "");
    y += 40;
    line2->SetPosition(0, y);
    line2->SetParent(overlay);
    int screenHeight = CScreen::Instance()->height;
    line3 = new CTextObject(Vec2(0, 0), smallFont, "");
    y = 36 - screenHeight / 2;
    line3->SetPosition(0, y);
    line3->SetParent(overlay);
    life1 = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("odyssey_assets", "odyssey_lives"), false);
    life1->SetPosition(-90, y);
    life1->SetParent(overlay);
    life2 = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("odyssey_assets", "odyssey_lives"), false);
    life2->SetPosition(90, y);
    life2->SetParent(overlay);
  }
  int right = CScreen::Instance()->width / 2;
  int bottom = CScreen::Instance()->height / 2;
  bottomSign = new CTextObject(Vec2(0, 0), smallFont,
                               StringHelper::Format(systems->loc->GetText(302, NULL), odyssey->GetTimeLeftText().c_str()));
  bottomSign->SetAnchor(2, 0);
  bottomSign->SetPosition(right - 10, 20 - bottom);
  bottomSign->SetParent(overlay);
  bottomSign->SetScale(0.8f, 0.8f);
}

void COdysseyInfoPanel::Fill() {
  int difficulty = odyssey->difficulty;
  bool show = false;
  if (difficulty != -1 && odyssey->state <= 2) {
    if (odyssey->state != 2) {
      line2->SetText(systems->loc->GetText(304, NULL));
      line2->SetVisible(true);
    }
    show = true;
  }
  std::string name = systems->loc->GetText(StringHelper::Format("LOC_ODYSSEY_PATH_%d", odyssey->difficulty + 1), NULL);
  title->SetText(name);
  if (odyssey->state <= 1) {
    line3->SetVisible(show);
    life1->SetVisible(show);
    life2->SetVisible(show);
    if (odyssey->state > 0 ? odyssey->state == 1 : odyssey->difficulty != -1) {
      line3->SetText(StringHelper::Format(systems->loc->GetText(305, NULL).c_str(), odyssey->lives));
      line3->Layout();
      int half = line3->GetScaledWidth() * 0.5f;
      life1->SetX(-20 - half);
      life2->SetX(half + 20);

      int way = odyssey->difficulty;
      SOdysseyPath chosen = odyssey->paths[way];
      int count = chosen.maps.size();
      std::string text;
      if (odyssey->state >= 1) {
        int reached = odyssey->reached[way];
        text = StringHelper::Format(systems->loc->GetText(307, NULL).c_str(), reached, count);
      } else {
        text = StringHelper::Format(systems->loc->GetText(306, NULL).c_str(), count);
      }
      line1->SetText(text);
    }
  }
  shownDifficulty = odyssey->difficulty;
  if (shade) shade->SetVisible(false);
  if (odyssey->difficulty != -1) path->SetProgress(odyssey->reached[odyssey->difficulty], unknown201);
  listHeight = path->GetWidth();
  int x = -width / 2;
  if (odyssey->difficulty != -1) {
    int reached = odyssey->reached[odyssey->difficulty];
    if (reached >= 2) {
      int step = path->scroller->spacing;
      x += step - reached * step;
    }
    if (odyssey->state > 1) x = -listHeight;
  }
  list->SetPosition(x, 0);
  Slide(0);
  AddItems();
}
