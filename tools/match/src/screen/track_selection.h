// What stands on the track selection. The class names are in the binary, most member names are ours.
#pragma once
#include "menu.h"

class CDynamicScroller;
float Sqrtf(const float &v);                       // 0x821d80, Math::Sqrtf
float Lerp(const float &from, const float &to, const float &t);  // 0x821f4c

class CBaseScrollerItem : public CBasePositionableObject {
public:
  CBaseScrollerItem();                             // 0x75fd04
  virtual ~CBaseScrollerItem();
  virtual void UpdateTouch(const float &dt, const Vec2 &at);  // slot 48
  CDynamicScroller *GetScroller() const { return scroller; }
  char key;                                        // +0xc8
  bool hasKey;
  float pixels;                                    // +0xcc, from the middle of the list
  float offset;                                    // +0xd0, the same in entries
  int index;                                       // +0xd4
  CDynamicScroller *scroller;                      // +0xd8
  bool isShown, isTouched, shrinks, isShrunk;      // +0xe0
  float shrunkScale;                               // +0xe4
};
class CDynamicScrollerDelegate {
public:
  virtual void OnMiddle(CDynamicScroller *scroller, int item) {}
  virtual void OnTap(CDynamicScroller *scroller, int item) {}
  virtual void OnDoubleTap(CDynamicScroller *scroller, int item) {}
  virtual void OnDragOut(CDynamicScroller *scroller, int item) {}
  virtual void OnTouch(CDynamicScroller *scroller, int item) {}
  virtual void OnKey(CDynamicScroller *scroller, int item) {}
  virtual void OnHold(CDynamicScroller *scroller, int item) {}
};
class IScrollerOrder {
public:
  virtual void Sort(const std::vector<CBaseScrollerItem *> &items, std::vector<unsigned> &order) = 0;
  virtual ~IScrollerOrder() {}
};
class CDynamicScroller : public CBasePositionableObject {
public:
  CDynamicScroller(CGameSystemPointers *systems, Vec2 at, Vec2 size);  // 0x796580
  virtual ~CDynamicScroller();
  virtual bool IsItemShown(int item);              // slot 48
  virtual void Place();
  virtual void UpdateInput(const float &dt);       // slot 50
  CBaseScrollerItem *GetItem(int i) const;         // 0x7971a0
  template <class T> T *GetItem(int i) const { return dynamic_cast<T *>(GetItem(i)); }
  int GetCount() const { return items.size(); }
  void ScrollTo(float offset);                     // 0x797944
  void SetEnabled(bool on);                        // 0x797a90
  void StopAnimating();                            // 0x798830, name is a guess
  void AddDelegate(CDynamicScrollerDelegate *d);   // 0x7969d0
  void Add(CBaseScrollerItem *item);               // 0x796b38
  CBaseScrollerItem *Insert(CBaseScrollerItem *item, unsigned at);  // 0x796c94
  void Remove(CBaseScrollerItem *item);            // 0x7971e0
  void SetLimit(int limit, Vec2 margin);           // 0x797818
  void SetOrder(IScrollerOrder *o);                // 0x797910
  void Delete(int i);                              // 0x7972b0
  void SetCanScroll(bool on);                      // 0x797a98

  char padc8[0xf8 - 0xc8];
  std::vector<CBaseScrollerItem *> items;          // +0xf8
  char pad110[0x124 - 0x110];
  void SetSpacing(Vec2 v) {
    spacing = v;
    distance = Sqrtf(v.x * v.x + v.y * v.y);
  }
  Vec2 spacing;                                    // +0x124, from one item to the next
  float distance;                                  // +0x12c
  char pad130[0x13c - 0x130];
  float pixels, offset;                            // +0x13c
  char pad144[0x158 - 0x144];
  bool touched, dragging, snaps;                   // +0x158
  char pad15b[0x175 - 0x15b];
  bool animating;                                  // +0x175
  char pad176[0x188 - 0x176];
  int middle, middleBefore;                        // +0x188
  char pad190[0x1f8 - 0x190];
  bool unknown1f8;                                 // +0x1f8
};

class CSpriteButton : public CBaseButton, public CSprite {
public:
  virtual void Draw(int layer);                    // slot 20
  CSpriteButton(CTouchInput *input, const std::string &name, Vec2 at, SSpriteInfo *info, bool scales);  // 0x8371f8
  virtual ~CSpriteButton();
};
class CSpriteButtonExtra : public CSpriteButton {
public:
  virtual ~CSpriteButtonExtra();
  virtual void Draw(int layer);                    // slot 20
  virtual void Update(const float &dt);            // slot 21
  void SetText(const std::string &s);              // 0x51aa80
  void PlaceInCorner();                            // 0x51ac5c
  void ShowShop(bool on);                          // 0x5988ec, may be a function outside the class; name is a guess
};
class CPoppingObject : public CBasePositionableObject {
public:
  CPoppingObject(CGameSystemPointers *s, int state, int in, int out, float seconds);  // 0x50c21c
  virtual ~CPoppingObject();
  virtual void Show();                             // slot 48
  virtual void AddStep(float from, float to, float seconds, int curve);
  virtual void Hide();
  virtual void SetState(int state);
  char padc8[0x100 - 0xc8];
};
// The sign with the name of the pack of maps, the same as on the towers' buildings.
class CBuildingName : public CTextObject {
public:
  CBuildingName(boost::shared_ptr<CFont> font, class CTransitions *transitions, float unknown);  // 0x4cd734
  virtual ~CBuildingName();
  void Hide();                                     // 0x4cdb44
  void HideLetters();                              // 0x4cd9ec, scales them to 0; name is a guess
  void Show();                                     // 0x4ce044
  void SetName(const std::string &name);           // 0x4ce2ac
  void SetDelay(float seconds);                    // 0x4ce574, name is a guess
  bool IsHidden();                                 // 0x4cd8f0, names are guesses from here on
  bool IsShown();                                  // 0x4cd92c
  void Stop();                                     // 0x4cda90
  void FadeOut();                                  // 0x4cdae4
  void FadeIn();                                   // 0x4ce57c
  char pad1a8[0x1e8 - 0x1a8];
  bool IsFading() const { return !transitions.empty() && transitions[0] != -1; }
  std::vector<int> transitions;                    // +0x1e8
  void *unknown200;
};
struct SRect {
  bool Contains(const Vec2 &at) const {
    float low = left < right ? left : right, high = left > right ? left : right;
    if (at.x > low && at.x <= high) {
      low = top < bottom ? top : bottom;
      high = top > bottom ? top : bottom;
      return at.y > low && at.y <= high;
    }
    return false;
  }
  float left, right, top, bottom;
};
// The panel with the medals.
class CStatsPanel {
public:
  CStatsPanel(CGameSystemPointers *s, CBaseScreen *screen);  // 0x51b7ac
  void Create(boost::shared_ptr<CFont> font, boost::shared_ptr<CFont> small, const std::vector<Vec3> &colours);  // 0x51c5cc, name is a guess
  virtual ~CStatsPanel();
  struct SPercents { int packs[5]; };
  void SetPercents(const SPercents &p);            // 0x51b910, names are guesses
  void SetMastery(bool on);                        // 0x51b93c
  void SetOpen(bool on);                           // 0x51e238
  void Draw();                                     // 0x51e2d4
  SRect GetArea();                                 // 0x51e2f0
  void Update(const float &dt);                    // 0x51dd3c
  void UpdateInput(const float &dt);               // 0x51dc58
  char pad8[0x260 - 0x8];
  bool open;                                       // +0x260
  char pad264[0x288 - 0x264];
};

// A map or an event in the list.
struct STrackInfo {
  STrackInfo(const std::string &thumb, const std::string &preview, const std::string &track, const std::string &button,
             const std::string &name, const Vec3 &colour, int pack, int index, int rank, int difficulty);  // 0x6da86c
  STrackInfo(const STrackInfo &o);                 // 0x4ed994
  ~STrackInfo();                                   // 0x4ee6dc
  std::string thumb, preview, track;
  std::string button;                              // +0x48, of an event's own entry
  std::string name;                                // +0x60
  std::string packName;                            // +0x78
  SSpriteInfo *icon;                               // +0x90
  Vec3 colour;                                     // +0x98
  int pack, index;                                 // +0xa4
  int requirement;                                 // +0xac
  bool isLocked;                                   // +0xb0, can stay hidden until its rank; name is a guess
  std::vector<std::string> towers;                 // +0xb8, that have to be unlocked
  int rank;                                        // +0xd0
};
class CMapSelectItem : public CBaseScrollerItem {
public:
  CMapSelectItem(CGameSystemPointers *systems, SSpriteInfo *preview, SSpriteInfo *picture, STrackInfo info, bool coop, SSpriteInfo *icon,
                 std::string huntJson, bool unknown, const std::string &border);  // 0x4eb8d8
  void SetGlow(CCompoundSprite *g);                // 0x4ef918, names are guesses
  void SetTitle(CSprite *bar);                     // 0x4ef190
  void HideMedals();                               // 0x4ef624
  virtual ~CMapSelectItem();
  virtual void Update(const float &dt);            // 0x4ef920
  void SetMastery(int on);                        // 0x4edbc8, names are guesses
  void CreateCollectible();                        // 0x4edd54
  void UpdateCollectibleTime();                    // 0x4ee9f8, name is a guess
  void ShakeLock(const float &dt);                 // 0x4f03e0, name is a guess
  void SetLocked(CGameSystemPointers *systems, bool locked, bool hides);  // 0x4eedbc, not traced
  void Rock(float by);                             // 0x4ef3f0
  void StartUnlock();                              // 0x4ef39c
  void SetUnlockText(std::string text);            // 0x4ef180
  void ShowFade();                                 // 0x4ef16c
  void SetMedal(int medal);                        // 0x4ef1a4
  void AddMedal(int medal);                        // 0x4ef688
  void UpdateMarks();                              // 0x4ef85c
  bool IsUnlocking();                              // 0x4ef878
  void OnLockedTap();                              // 0x4f0504
  bool IsNew();                                    // 0x4f050c
  void PlayUnlock();                               // 0x4f052c
  void SetCollectible(bool on);                    // 0x4f05b8
  void SetHunt(bool on);                           // 0x4f0660
  void SetPreferredMonkey(const SPreferredMonkeyInfo *info);  // 0x4f06c8
  void SetCrucible(const SCrucibleInfo *info, bool done);     // 0x4f1644
  void SetMixNMatch(const SMixNMatchInfo *info, bool done);   // 0x4f1c9c
  void SetMonkeyTeam(const SMonkeyTeamInfo *info);            // 0x4f22f4

  STrackInfo GetInfo() const { return info; }
  const STrackInfo &GetInfoRef() const { return info; }
  const std::string &GetTrack() const { return info.track; }
  const std::string &GetButton() const { return info.button; }
  const Vec3 &GetColour() const { return colour; }
  SSpriteInfo *GetIcon() const { return info.icon; }
  bool IsUnlockingNow() const { return unlocking; }
  int GetPack() const { return info.pack; }
  int GetIndex() const { return info.index; }
  std::string GetBloonvasionId() const { return bloonvasionId; }
  std::string GetCrucibleId() const { return crucibleId; }
  std::string GetMixNMatchId() const { return mixNMatchId; }
  void SetMixNMatchCycle(const int &c) { mixNMatchCycle = c; }

  float darkness;                                  // +0xe8
  char padec[0x120 - 0xec];
  CTransitions *transitions;                       // +0x120
  CSprite *unknown128;                             // +0x128
  int unlockTransition;                            // +0x130
  std::vector<CSprite *> shown;                    // +0x138
  char pad150[0x240 - 0x150];
  CCompoundSprite *animation;                      // +0x240
  char pad248[0x250 - 0x248];
  CSprite *unknown250;                             // +0x250
  CSprite *medalBar;                               // +0x258, name is a guess
  char pad260[0x278 - 0x260];
  CSprite *firstMark, *secondMark;                 // +0x278
  char pad288[0x298 - 0x288];
  int collectibleTransition;                       // +0x298
  std::string unknown2a0;                          // +0x2a0
  char pad2b8[0x2c8 - 0x2b8];
  CSprite *huntButton;                             // +0x2c8
  char pad2d0[0x338 - 0x2d0];
  int newTransition;                               // +0x338
  char pad33c[0x348 - 0x33c];
  CBasePositionable *glowPoint;                    // +0x348, name is a guess
  STrackInfo info;                                 // +0x350
  std::string unlockText;                          // +0x428
  Vec3 colour;                                     // +0x440
  bool isLocked;                                   // +0x44c, name is a guess
  bool unknown44d;
  bool unlocking;                                  // +0x44e, name is a guess
  bool touched;                                    // +0x44f
  bool isCollectible, isHunt;                      // +0x450
  std::string bloonvasionId, crucibleId, mixNMatchId;  // +0x458
  int mixNMatchCycle;                              // +0x4a0
  char pad4a4[0x4b8 - 0x4a4];
};

struct SBuildingInfo {
  char pad0[0x48];
  std::string sheet;                               // +0x48
};
class CBuildingFactory {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2)
#undef V
  virtual SBuildingInfo *GetInfo(std::string file);  // slot 3
};
class CMasteryManager {
public:
  bool Update();                                   // 0x418e00, a new level was reached; name is a guess
  SSpriteInfo *GetMedal(int level, bool small);    // 0x41930c, name is a guess
};
struct SMasteryUnlockData : public IScreenData {
  SMasteryUnlockData(int level, int before) : level(level), before(before) {}
  int level, before;
};
struct SMapUnlock {
  SMapUnlock() { kind = 0; }
  int kind;
  std::string map;                                 // +0x8
};
struct SMapUnlockBundleData : public IScreenData {
  virtual ~SMapUnlockBundleData() {}               // 0x690484
  std::vector<SMapUnlock> maps;
};
struct SInfoBoxPopUpData : public IScreenData {
  SInfoBoxPopUpData();                             // 0x674788
  int titleId;                                     // +0x8, of texts
  CColour titleColour;                             // +0xc
  std::string titleFont, button;                   // +0x10, "oetztype_44" and "Close"
  int textId;                                      // +0x40
  CColour textColour;                              // +0x44, white
  bool unknown48;
  std::string unknown50;                           // text of a second button
  void *unknown68;                                 // who gets it
  std::string unknown70;                           // its name
  Vec2 unknown88;                                  // and place
  CSprite *picture;                                // +0x90
  std::vector<CSprite *> icons;                    // +0x98
  int unknownb0;
  float unknownb4;
  Vec2 textAt;                                     // +0xb8, name is a guess
  int unknownc0;
  std::string title, text;                         // +0xc8
  std::vector<std::string> sheets;                 // +0xf8
};
SInfoBoxPopUpData GetEventInfo(CGameSystemPointers *systems, CSpecialEvents::SpecialEvent *event);  // 0x684638, name is a guess
struct SBossFightPopUpData : public IScreenData {
  SBossFightPopUpData(std::string id, bool unknown);  // 0x60b0b4
  void *pad8[4];
};
struct SAlertScreenData : public IScreenData {
  SAlertScreenData() : delegate(0), unknown40(0), unknown48(0) {}
  virtual ~SAlertScreenData() {}                   // 0x609a50
  void *delegate;
  std::string text, title;                         // +0x10
  void *unknown40, *unknown48;
  std::string unknown50;
};
struct ScriptedScreenData : public IScreenData {
  std::string script;
};
class ScriptedScreen : public CBloonsBaseScreen {
public:
  ScriptedScreen(CGameSystemPointers *s);          // 0x59dbb8
  char pad190[0x468 - 0x188];
};
class CTransitionHelper;
class CBloonvasionEventChangedEvent : public IEvent {};
class CBloonvasionDayChangedEvent : public IEvent {};
// What the clock at the bottom is part of; only its animation is used.
struct SBloonvasionClock {
  char pad0[0x178];
  CSpriteTimeline *animation;                      // +0x178
};
// The Bloonvasion event's screen (BloonvasionScreen.cpp).
class CBloonvasionScreen : public CPopupScreenBase,
                           public CObserver<CBloonvasionEventChangedEvent>,
                           public CObserver<CBloonvasionDayChangedEvent> {
public:
  CBloonvasionScreen(CGameSystemPointers *s);      // 0x605cd0
  virtual ~CBloonvasionScreen();                   // 0x605e6c
  virtual void vf2();                              // 0x605fb4
  virtual void Init(IScreenData *data);            // 0x6061ac
  virtual void Uninit() { CPopupScreenBase::Uninit(); }  // 0x608678
  virtual void vf5() { CPopupScreenBase::vf5(); }   // 0x60867c
  virtual void vf10();                             // 0x609324, the back key
  virtual void UpdateFixedStep(const float &dt);   // 0x609968
  virtual void vf18(const STimeStep &step) { CPopupScreenBase::vf18(step); }  // 0x609964
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x609338
  virtual void On(CBloonvasionEventChangedEvent *event, bool *stop);  // 0x609f50
  virtual void On(CBloonvasionDayChangedEvent *event, bool *stop);  // 0x609fc0
  void Refresh() {
    FillDay(day);
    FillRewards(rewards);
    UpdateTimes();
    UpdateButtons();
  }
  void FillDay(CBasePositionableObject *on);       // 0x606d08, these names are guesses
  void FillRewards(CBasePositionableObject *on);   // 0x607458
  void UpdateTimes();                              // 0x60805c
  void UpdateButtons();                            // 0x608478
  void AddRewardIcons(const CGameRewardData &reward, CBasePositionableObject *on);  // 0x608680
  class CRewardItem *MakeItem(std::string sheet, std::string name, float scale, int count,
                              SFloatColour colour, std::string format, int place,
                              bool unknown);          // 0x60908c, name is a guess
  void Play();                                     // 0x6093d4
  SGameScreenPacket *BuildPacket();                // 0x609ab0, name is a guess

  CTransitionHelper *helper;                       // +0x420
  class CBloonvasionManager *manager;              // +0x428
  class CPlayerProfile *profile;                   // +0x430
  CBasePositionableObject *day, *rewards;          // +0x438
  SBloonvasionClock *clock;                        // +0x448
  CTextObject *labelPlay, *labelLeft, *labelToday;  // +0x450, the names are guesses
  std::vector<CSprite *> icons;                    // +0x468
  float clockEnd;                                  // +0x480, name is a guess
  int unknown484, unknown488;
};
struct NKAssertReporter {
  static NKAssertReporter *Instance();             // 0x7d90b8
  void Report(const char *file, const char *function, int line, const char *format, ...);  // 0x7d9204
};
std::string ToLower(const std::string &s);         // 0x83c6a8
float Abs(const float &v);                         // 0x821d74
double Abs(const double &v);                       // 0x821e20
double Clamp(const double &v, const double &low, const double &high);  // 0x821ea4
float Clampf(const float &v, const float &low, const float &high);      // 0x821dcc
int Clamp(const int &v, const int &low, const int &high);              // 0x821f90
