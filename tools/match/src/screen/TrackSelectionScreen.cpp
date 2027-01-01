// The menu with the maps and the entries of the seasonal events. What can be played is decided here (IsUnlocked, IsPlayable),
// and LoadJsonTrackList makes the list, so a debug build that offers every map changes these.
// MATCH 0x6dd050 _ZN21CTrackSelectionScreenC2EP19CGameSystemPointers
// MATCH 0x6dd49c _ZN21CTrackSelectionScreenD2Ev
// MATCH 0x6dd940 _ZThn400_N21CTrackSelectionScreenD1Ev
// MATCH 0x6dd948 _ZThn512_N21CTrackSelectionScreenD1Ev
// MATCH 0x6dd950 _ZThn528_N21CTrackSelectionScreenD1Ev
// MATCH 0x6dd958 _ZThn544_N21CTrackSelectionScreenD1Ev
// MATCH 0x6dd960 _ZThn560_N21CTrackSelectionScreenD1Ev
// MATCH 0x6dd968 _ZN21CTrackSelectionScreenD0Ev
// MATCH 0x6dd980 _ZThn400_N21CTrackSelectionScreenD0Ev
// MATCH 0x6dd99c _ZThn512_N21CTrackSelectionScreenD0Ev
// MATCH 0x6dd9b8 _ZThn528_N21CTrackSelectionScreenD0Ev
// MATCH 0x6dd9d4 _ZThn544_N21CTrackSelectionScreenD0Ev
// MATCH 0x6dd9f0 _ZThn560_N21CTrackSelectionScreenD0Ev
// MATCH 0x6dda0c _ZN21CTrackSelectionScreen12CreateButtonENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_S6_S6_4Vec2
// MATCH 0x6de288 _ZN21CTrackSelectionScreen4vf19Ev
// MATCH 0x6de45c _ZN21CTrackSelectionScreen11DrawButtonsEv
// MATCH 0x6de544 _ZN21CTrackSelectionScreen4InitEP11IScreenData
// MATCH 0x6e5f38 _ZN21CTrackSelectionScreen17LoadJsonTrackListERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERNS0_6vectorI4Vec3NS4_ISA_EEEEb
// MATCH 0x6e74dc _ZN21CTrackSelectionScreen11AddCrucibleEPN18CBTD5SpecialEvents16TheCrucibleEventE
// MATCH 0x6e8248 _ZN21CTrackSelectionScreen12AddMixNMatchEPN18CBTD5SpecialEvents14MixNMatchEventE
// MATCH 0x6e910c _ZN21CTrackSelectionScreen14AddBloonvasionEPN18CBTD5SpecialEvents16BloonvasionEventE
// MATCH 0x6e9db8 _ZN21CTrackSelectionScreen14CreateScrollerEv
// MATCH 0x6ea41c _ZN21CTrackSelectionScreen17PlaceEventButtonsEv
// MATCH 0x6ea79c _ZN21CTrackSelectionScreen12UpdateTimersEv
// MATCH 0x6ebc04 _ZN21CTrackSelectionScreen19RefreshCollectiblesEb
// MATCH 0x6ebd10 _ZN21CTrackSelectionScreen17RefreshBossButtonEb
// MATCH 0x6ec2fc _ZN21CTrackSelectionScreen11RefreshHuntEb
// MATCH 0x6ec438 _ZN21CTrackSelectionScreen22RefreshPreferredMonkeyEb
// MATCH 0x6ec754 _ZN21CTrackSelectionScreen15RefreshCrucibleEb
// MATCH 0x6ec9b4 _ZN21CTrackSelectionScreen16RefreshMixNMatchEb
// MATCH 0x6ecec4 _ZN21CTrackSelectionScreen17RefreshMonkeyTeamEb
// MATCH 0x6ed184 _ZN21CTrackSelectionScreen18UpdateEventButtonsERKf
// MATCH 0x6ed868 _ZN21CTrackSelectionScreen4vf18ERK9STimeStep
// NEAR  0x6edccc _ZN21CTrackSelectionScreen15UpdateFixedStepERKf
// MATCH 0x6ef2b0 _ZN21CTrackSelectionScreen10ShowPopupsEv
// MATCH 0x6efb5c _ZNSt6__ndk1eqINS_9allocatorIcEEEEbRKNS_12basic_stringIcNS_11char_traitsIcEET_EES9_
// MATCH 0x6efc14 _ZN21CTrackSelectionScreen14ScrollToTargetERKf
// MATCH 0x6efcf4 _ZN21CTrackSelectionScreen14AnimateButtonsERKf
// MATCH 0x6f08b0 _ZN21CTrackSelectionScreen15OpenBloonvasionEv
// MATCH 0x6f0b48 _ZN21CTrackSelectionScreen6UninitEv
// MATCH 0x6f0f48 _ZN21CTrackSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6f27c8 _ZN21CTrackSelectionScreen10SetMasteryEb
// MATCH 0x6f2888 _ZN18ScriptedScreenDataD2Ev
// MATCH 0x6f28a8 _ZThn400_N21CTrackSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6f28b0 _ZN21CTrackSelectionScreen12RefreshItemsEb
// MATCH 0x6f3008 _ZN21CTrackSelectionScreen10IsPlayableE10STrackInfob
// MATCH 0x6f3140 _ZN21CTrackSelectionScreen18GetTrackUnlockTextEiiib
// MATCH 0x6f3518 _ZN21CTrackSelectionScreen4vf10Ev
// MATCH 0x6f36a0 _ZN21CTrackSelectionScreen10IsUnlockedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiiiRKNS0_6vectorIS6_NS4_IS6_EEEERKj
// MATCH 0x6f3800 _ZN21CTrackSelectionScreen8ShowPackERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEi4Vec3
// MATCH 0x6f3e00 _ZThn392_N21CTrackSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6f42c8 _ZN21SGameModeScreenPacketD2Ev
// MATCH 0x6f4328 _ZThn392_N21CTrackSelectionScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6f4330 _ZN21CTrackSelectionScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6f437c _ZThn392_N21CTrackSelectionScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6f43c8 _ZN21CTrackSelectionScreen12ScrollToPackEi
// MATCH 0x6f46dc _ZThn512_N21CTrackSelectionScreen2OnEP19CMonkeyMoneyUpdated
// MATCH 0x6f496c _ZThn528_N21CTrackSelectionScreen2OnEP14CTokensUpdated
// MATCH 0x6f4974 _ZN21CTrackSelectionScreen2OnEP17CBossUpdatedEventPb
// MATCH 0x6f4984 _ZThn544_N21CTrackSelectionScreen2OnEP17CBossUpdatedEventPb
// MATCH 0x6f4994 _ZN21CTrackSelectionScreen2OnEP29CollectibleRewardIndexUpdated
// MATCH 0x6f4a50 _ZThn560_N21CTrackSelectionScreen2OnEP29CollectibleRewardIndexUpdated
// MATCH 0x6f4a58 _ZN21CTrackSelectionScreen3vf9Ev
// MATCH 0x6f4a5c _ZN21CTrackSelectionScreen4vf11Ev
// MATCH 0x6f4ba0 _ZN21CTrackSelectionScreen13OnChildClosedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6f4c60 _ZNSt6__ndk16vectorIP14CMapSelectItemNS_9allocatorIS2_EEE6insertENS_11__wrap_iterIPKS2_EERS7_
// MATCH 0x6f4f8c _ZN21CTrackSelectionScreen19ShowCollectibleInfoEi
// MATCH 0x6f53a0 _ZN9CObserverI17CBossUpdatedEventE7ReceiveEP6IEventPb
// MATCH 0x6f53e0 _ZN9CObserverI17CBossUpdatedEventE11ManagerGoneEv
// MATCH 0x6f53e8 _ZN9CObserverI17CBossUpdatedEventE2OnEPS0_
// MATCH 0x6f53ec _ZN9CObserverI29CollectibleRewardIndexUpdatedE7ReceiveEP6IEventPb
// MATCH 0x6f542c _ZN9CObserverI29CollectibleRewardIndexUpdatedE11ManagerGoneEv
// MATCH 0x6f5438 _ZN18ScriptedScreenDataD0Ev
// MATCH 0x6f5468 _ZN18SMasteryUnlockDataD0Ev
// MATCH 0x6f546c _ZN23CCenterDistScrollSorter4SortERKNSt6__ndk16vectorIP17CBaseScrollerItemNS0_9allocatorIS3_EEEERNS1_IjNS4_IjEEEE
// MATCH 0x6f5720 _ZN14IScrollerOrderD2Ev
// MATCH 0x6f5724 _ZN23CCenterDistScrollSorterD0Ev
// MATCH 0x6f5728 _ZNSt6__ndk16vectorIjNS_9allocatorIjEEE8__appendEm
// MATCH 0x6f5850 _ZN21SGameModeScreenPacketD0Ev
// MATCH 0x6f58bc _ZN9CObserverI17CBossUpdatedEventED2Ev
// MATCH 0x6f58f8 _ZN9CObserverI17CBossUpdatedEventED0Ev
// MATCH 0x6f5934 _ZN9CObserverI17CBossUpdatedEventE2OnEPS0_Pb
// MATCH 0x6f5940 _ZN9CObserverI29CollectibleRewardIndexUpdatedED2Ev
// MATCH 0x6f597c _ZN9CObserverI29CollectibleRewardIndexUpdatedED0Ev
// MATCH 0x6f59b8 _ZN9CObserverI29CollectibleRewardIndexUpdatedE2OnEPS0_Pb
// MATCH 0x6f59c4 _ZNSt6__ndk16vectorI6EMedalNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0x6f5434 _ZN9CObserverI29CollectibleRewardIndexUpdatedE2OnEPS0_
// MATCH 0x5e6084 _ZN11CServerTime3GetEv
// MATCH 0x64f724 _ZNK20SPreferredMonkeyInfo8IsActiveEv
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"
#include "track_list.h"

// Two small position helpers of this file. Their names and exact shape are guesses; the code needs them inline.
static inline Vec2 MovedBy(Vec2 a, float x, float y) { return Vec2(a.x + x, a.y + y); }
// From the middle of a screen of this size, to the left and up
static inline Vec2 FromMiddle(const int &w, const int &h, int x, int y) { return Vec2(w / 2 - x, h / 2 - y); }

#define MENU_FILE "Game/Screens/Generic/Menu/TrackSelectionScreen.cpp"
typedef int int32;

class CTokensUpdated : public IEvent {};
class CBossUpdatedEvent : public IEvent {};
class CollectibleRewardIndexUpdated : public IEvent {};

// Draws the entries from the edges to the middle.
class CCenterDistScrollSorter : public IScrollerOrder {
public:
  virtual void Sort(const std::vector<CBaseScrollerItem *> &items, std::vector<unsigned> &order);
};

struct SBezier {
  Vec2 p1, p2, p3, p4;
  SBezier() : p1(0, 0), p2(0, 0), p3(0, 0), p4(0, 0) {}
  Vec2 At(float t) const {
    Vec2 a = Lerp(p1, p2, t);
    Vec2 b = Lerp(p2, p3, t);
    Vec2 c = Lerp(p3, p4, t);
    Vec2 d = Lerp(a, b, t);
    Vec2 e = Lerp(b, c, t);
    return Lerp(d, e, t);
  }
};

class CTrackSelectionScreen : public CBloonsBaseScreen,
                              public CDynamicScrollerDelegate,
                              public IButtonDelegate,
                              public CObserver<CMonkeyMoneyUpdated>,
                              public CObserver<CTokensUpdated>,
                              public CObserver<CBossUpdatedEvent>,
                              public CObserver<CollectibleRewardIndexUpdated> {
public:
  CTrackSelectionScreen(CGameSystemPointers *systems);  // 0x6dd050
  virtual ~CTrackSelectionScreen();                // 0x6dd49c
  virtual void Init(IScreenData *data);            // 0x6de544
  virtual void Uninit();                           // 0x6f0b48
  virtual void vf9();                              // 0x6f4a58
  virtual void vf10();                             // 0x6f3518
  virtual void vf11();                             // 0x6f4a5c
  virtual void OnChildClosed(const std::string &name, bool unknown);  // 0x6f4ba0
  virtual void UpdateFixedStep(const float &dt);   // 0x6edccc
  virtual void vf18(const STimeStep &step);        // 0x6ed868
  virtual void vf19();                             // 0x6de288
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6f0f48
  virtual void OnMiddle(CDynamicScroller *list, int item);  // 0x6f39a4
  virtual void OnTap(CDynamicScroller *list, int item);     // 0x6f3e08
  virtual void OnTouch(CDynamicScroller *list, int item);   // 0x6f4330
  virtual void On(CMonkeyMoneyUpdated *event);     // 0x6f44b0
  virtual void On(CTokensUpdated *event);          // 0x6f46e4
  virtual void On(CBossUpdatedEvent *event, bool *stop);  // 0x6f4974
  virtual void On(CollectibleRewardIndexUpdated *event);  // 0x6f4994

  CMainButton *CreateButton(std::string name, std::string sprite, std::string icon, std::string text, Vec2 at);  // 0x6dda0c
  void DrawButtons();                              // 0x6de45c
  void LoadJsonTrackList(const std::string &file, std::vector<Vec3> &colours, bool coopList);  // 0x6e5f38
  void AddCrucible(CBTD5SpecialEvents::TheCrucibleEvent *event);  // 0x6e74dc
  void AddMixNMatch(CBTD5SpecialEvents::MixNMatchEvent *event);   // 0x6e8248
  void AddBloonvasion(CBTD5SpecialEvents::BloonvasionEvent *event);  // 0x6e910c
  void CreateScroller();                           // 0x6e9db8
  void PlaceEventButtons();                        // 0x6ea41c
  void UpdateTimers();                             // 0x6ea79c
  void RefreshCollectibles(bool force);            // 0x6ebc04
  void RefreshBossButton(bool force);              // 0x6ebd10
  void RefreshHunt(bool force);                    // 0x6ec2fc
  void RefreshPreferredMonkey(bool force);         // 0x6ec438
  void RefreshCrucible(bool force);                // 0x6ec754
  void RefreshMixNMatch(bool force);               // 0x6ec9b4
  void RefreshMonkeyTeam(bool force);              // 0x6ecec4
  void UpdateEventButtons(const float &dt);        // 0x6ed184
  void ShowPopups();                               // 0x6ef2b0
  void ScrollToTarget(const float &dt);            // 0x6efc14
  void AnimateButtons(const float &dt);            // 0x6efcf4
  void OpenBloonvasion();                          // 0x6f08b0
  void SetMastery(bool on);                        // 0x6f27c8
  void RefreshItems(bool mastery);                 // 0x6f28b0
  bool IsPlayable(STrackInfo info, bool mastery);  // 0x6f3008
  std::string GetTrackUnlockText(int32 pack, int32 index, int32 requirement, bool unlocked);  // 0x6f3140
  bool IsUnlocked(std::string track, int pack, int index, int requirement, const std::vector<std::string> &towers, const unsigned &rank);  // 0x6f36a0
  void ShowPack(const std::string &name, int pack, Vec3 colour);  // 0x6f3800
  void ScrollToPack(int pack);                     // 0x6f43c8
  bool IsUnlocked(STrackInfo info) { return IsUnlocked(info.track, info.pack, info.index, info.requirement, info.towers, info.rank); }
  void ShowCollectibleInfo(int button);            // 0x6f4f8c
  bool IsCoop() const { return coop; }

  CBossManager *bosses;                            // +0x240
  CBloonvasionManager *bloonvasion;
  CTheCrucibleManager *crucible;
  CMixNMatchManager *mixNMatch;
  CPreferredMonkeyManager *preferredMonkeys;
  CMonkeyTeamManager *monkeyTeams;
  CPlayerProfile *profile;                         // +0x270
  CSprite *rear, *front;                           // +0x278
  CCompoundSprite *cogs;                           // +0x288
  void *unknown290;
  CDynamicScroller *scroller;                      // +0x298
  float lastPixels;
  int selected;                                    // +0x2a4, when a touch began
  int unknown2a8;
  bool scrolling;                                  // +0x2ac, by itself to `target`
  int target;
  float sinceMove;                                 // +0x2b4
  std::string startTrack;                          // +0x2b8
  std::vector<EMedal> unlocked;                    // +0x2d0, medals that were won, from CTrackSelectData
  int unknown2e8;
  int transition2ec, transition2f0, transition2f4, transition2f8;
  SBezier path;                                    // +0x2fc, of a reward's icon
  bool unknown31c, unknown31d, unknown31e, unknown31f, unknown320, unknown321;  // from CTrackSelectData
  boost::shared_ptr<CFont> mapNameFont, font36, font24, font30Black, font24Black, font22Grey;  // +0x328
  CTextObject *bestRound, *bestDifficulty;         // +0x388
  CSpriteButtonExtra *moneyBar, *tokenBar;         // +0x398
  CSpriteButton *homeButton;                       // +0x3a8
  CSprite *unknown3b0;
  CPoppingObject *masteryHolder;                   // +0x3b8
  CMainButton *masteryButton;                      // +0x3c0
  CSprite *light, *lightOn, *padlock;              // +0x3c8
  CBuildingName *packName;                         // +0x3e0
  CCompoundSprite *glow;                           // +0x3e8
  struct SCounts {
    int maps;
    int mapsInPack[5], played[5], unknown1c[5], unknown1d[5], impoppable[5], hard[5], medium[5], easy[5];
    int GetPercent(int pack) const {
      int medals = impoppable[pack] + hard[pack] + medium[pack] + easy[pack] + unknown1c[pack];
      return medals ? medals / (float)(mapsInPack[pack] * 5) * 100 : 0;
    }
  } counts;                                        // +0x3f0
  std::vector<int> ranks[5];                       // +0x498, that unlock the maps of a pack
  CStatsPanel *stats;                              // +0x510
  std::vector<CMapSelectItem *> items;             // +0x518
  bool coop, waiting, bossOpen, bloonvasionOpen;   // +0x530
  bool bossDone, unknown535;
  bool collectibleOn, bloonvasionOn, crucibleOn, mixNMatchOn, huntOn, huntAvailable, preferredMonkeyOn;  // +0x536
  bool monkeyTeamOn;                               // +0x53d
  CSpriteButton *previousButton, *nextButton;      // +0x540
  STimeStep lastRefresh, lastStep;                 // +0x550
  CSpriteButton *collectibleButton;                // +0x5b0
  CSprite *collectibleSprite, *collectible5c0;
  CTextObject *collectibleTimer;                   // +0x5c8
  CBasePositionableObject *collectible5d0;
  CSprite *collectible5d8, *collectible5e0;  // +0x5d0, the reward that flies there
  int transition5e8, transition5ec, transition5f0;
  CBasePositionableObject *iconHolder;                   // +0x5f8
  CPoppingObject *leftHolder, *rightHolder;        // +0x600
  CSprite *leftIcon, *rightIcon;                   // +0x610
  CSpriteButton *bossButton;                       // +0x620
  CSprite *bossGlow, *bossIcon, *bossTick;         // +0x628
  CTextObject *bossText, *boss648;                 // +0x640
  CSprite *boss650;
  int transition658, transition65c, transition660;
  CSpriteButton *huntButton;                       // +0x668
  CSprite *huntSprite;
  CBasePositionableObject *hunt678;
  CSprite *hunt680, *hunt688;
  CTextObject *huntTimer;                          // +0x690
  CSprite *hunt698;
  int transition6a0;
  CSpriteButton *preferredButton;                  // +0x6a8
  CSprite *preferredSprite;
  CTextObject *preferredTimer;
  CSprite *preferred6c0;
  std::string preferredId;                         // +0x6c8
  int preferredIndex;
  std::string crucibleId;                          // +0x6e8
  int crucibleIndex;
  std::string mixNMatchId;                         // +0x708
  int mixNMatchIndex;
  CSpriteButton *teamButton;                       // +0x728
  CSprite *teamSprite;
  CTextObject *teamTimer;
  CSprite *team740;
  std::string teamId;                              // +0x748
  int teamIndex;
  bool unknown764;
  int shownPack;                                   // +0x768
  bool movingByItself;                             // +0x76c
  int unknown770;
  bool unknown774, unknown775;                     // which pop-ups were shown
  class CUnlockCard *card;                         // +0x778
  bool unknown780;
  bool hasTimers;                                  // +0x781
  float sinceTimers, timersEvery;                  // +0x784
  std::string eventTexture;                        // +0x790
  std::string mapIcon;                             // +0x7a8
  bool unknown7c0;
  std::string huntJson;                            // +0x7c8
};

class CUnlockCard : public CBasePositionableObject {
public:
  void Finish();                                   // 0x4e7d28, names are guesses
  bool IsOver();                                   // 0x4e7d38
};

CTrackSelectionScreen::CTrackSelectionScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("TrackSelectionScreen", s), bosses(s->bosses), bloonvasion(s->bloonvasion), crucible(s->crucible),
      mixNMatch(s->mixNMatch), preferredMonkeys(s->preferredMonkeys), monkeyTeams(s->monkeyTeams), profile(s->profile), rear(0),
      front(0), cogs(0), unknown290(0), scroller(0), unknown2a8(0), scrolling(false), target(0),
      sinceMove(0), unknown2e8(0), transition2ec(-1), transition2f0(-1), transition2f4(-1), transition2f8(-1),
      unknown31c(false), unknown31d(false), unknown31e(false), unknown31f(false), unknown320(false), unknown321(false),
      bestRound(0), moneyBar(0), tokenBar(0), homeButton(0), unknown3b0(0), masteryHolder(0), masteryButton(0), light(0),
      lightOn(0), padlock(0), glow(0), coop(false), waiting(false), bossOpen(false), bloonvasionOpen(false), bossDone(false),
      unknown535(false), collectibleOn(false), bloonvasionOn(false), crucibleOn(false), mixNMatchOn(false), huntOn(false),
      huntAvailable(false), preferredMonkeyOn(false), collectibleButton(0), collectibleSprite(0),
      collectible5c0(0), collectibleTimer(0), collectible5d0(0), collectible5d8(0), collectible5e0(0), transition5e8(-1),
      transition5ec(-1), transition5f0(-1), iconHolder(0), bossButton(0),
      bossGlow(0), bossIcon(0), bossTick(0), bossText(0), boss648(0), boss650(0), transition658(-1), transition65c(-1),
      transition660(-1), huntButton(0), huntSprite(0), hunt678(0), hunt680(0), hunt688(0), huntTimer(0), hunt698(0), transition6a0(-1),
      preferredButton(0), preferredSprite(0), preferredTimer(0), preferred6c0(0), preferredIndex(0), teamButton(0), teamSprite(0),
      teamTimer(0), team740(0), teamIndex(0), unknown764(false), shownPack(-1), movingByItself(false), unknown770(-1),
      unknown774(false), unknown775(false), card(0), unknown780(false), hasTimers(false), sinceTimers(0), timersEvery(60),
      eventTexture(""), mapIcon(""), unknown7c0(false) {
  lastRefresh.unknown8 = 0;
  lastStep.unknown8 = 0;
  previousButton = nextButton = 0;
  leftHolder = rightHolder = 0;
  leftIcon = rightIcon = 0;
}

CTrackSelectionScreen::~CTrackSelectionScreen() {}

CMainButton *CTrackSelectionScreen::CreateButton(std::string name, std::string sprite, std::string icon, std::string text, Vec2 at) {
  CMainButton::SStyle style;
  style.font = fonts->Get("oetztype_22_grey_stroke");
  style.textAt = Vec2(0, 30);
  std::string shown;
  if (systems->loc->Find(text, 0))
    shown = systems->loc->GetText(text, 0).c_str();
  else
    shown = name;
  CMainButton *button = new CMainButton(touch, this, name, text, sprite == "" ? 0 : textures->GetSpriteInfoPtr("newshared", sprite),
                                        icon == "" ? 0 : textures->GetSpriteInfoPtr("shared_sheet", icon), style);
  button->SetLockSprite(1, textures->GetSpriteInfoPtr("shared_sheet", "padlock_shared"), Vec2(0, 0));
  button->SetLockSprite(0, textures->GetSpriteInfoPtr("shared_sheet", "new_sash"), Vec2(-10, -27));
  button->SetPosition(at);
  button->SetLockSprite(2, systems->textures->GetSpriteInfoPtr("map_select", "large_cross"), Vec2(0, 0));
  return button;
}

void CTrackSelectionScreen::vf19() {
  if (rear) rear->Draw(1);
  if (cogs) cogs->Draw(1);
  if (scroller) scroller->Draw(1);
  if (front) front->Draw(1);
  for (unsigned i = 0; i < scroller->GetCount(); i++) ((CMapSelectItem *)scroller->GetItem(i))->UpdateMarks();
  if (iconHolder) iconHolder->Draw(1);
  if (packName) packName->Draw(1);
  if (unknown3b0) unknown3b0->Draw(1);
  if (moneyBar) moneyBar->Draw(1);
  if (tokenBar) tokenBar->Draw(1);
  if (card) card->Draw(1);
  DrawButtons();
  if (unknown2e8) {
    if (collectible5d8) collectible5d8->Draw(1);
    if (collectible5d0) collectible5d0->Draw(1);
  }
  if (unknown31c) {
    if (hunt680) hunt680->Draw(1);
    if (hunt688) hunt688->Draw(1);
  }
  if (stats) stats->Draw();
}

void CTrackSelectionScreen::DrawButtons() {
  homeButton->Draw(1);
  if (masteryHolder) masteryHolder->Draw(1);
  if (previousButton) previousButton->Draw(1);
  if (nextButton) nextButton->Draw(1);
  if (collectibleButton) collectibleButton->Draw(1);
  if (bossButton) bossButton->Draw(1);
  if (huntButton) huntButton->Draw(1);
  if (preferredButton) preferredButton->Draw(1);
  if (teamButton) teamButton->Draw(1);
}

// How far the parts beside the middle reach.
#define SIDE ((CScreen::Instance()->fullWidth - CScreen::Instance()->GetWidth()) / 2)
static inline float GetEventButtonX() {
  float x = CScreen::Instance()->GetWidth() + SIDE - 20;
  if (CScreen::Instance()->narrow) x -= SIDE;
  return x;
}
void CTrackSelectionScreen::PlaceEventButtons() {
  float y = CScreen::Instance()->GetHeight() * 0.875f;
  y -= 20;
  int count = 0;
  if (collectibleButton) count++;
  if (bossButton) count++;
  if (huntButton) count++;
  if (preferredButton) count++;
  if (teamButton) count++;
  if (count > 2) y -= 40;
  if (collectibleButton) {
    collectibleButton->SetPosition(Vec2(GetEventButtonX(), y));
    y += 40;
  }
  if (bossButton) {
    bossButton->SetPosition(Vec2(GetEventButtonX(), y));
    y += 40;
  }
  if (huntButton) {
    huntButton->SetPosition(Vec2(GetEventButtonX(), y));
    y += 40;
  }
  if (preferredButton) {
    preferredButton->SetPosition(Vec2(GetEventButtonX(), y));
    y += 40;
  }
  if (teamButton)
    teamButton->SetPosition(Vec2(GetEventButtonX(), y));
}

static inline void SetScaleTo(CBasePositionableObject *p, const float &s) { p->SetScale(s, s); }
void CTrackSelectionScreen::Init(IScreenData *data) {
  CBloonsBaseScreen::Init(data);
  CObserver<CMonkeyMoneyUpdated>::Observe(systems->events);
  CObserver<CTokensUpdated>::Observe(systems->events);
  CObserver<CBossUpdatedEvent>::Observe(systems->events);
  CObserver<CollectibleRewardIndexUpdated>::Observe(events);
  mapNameFont = fonts->Get("map_name_font");
  font36 = fonts->Get("oetztype_36");
  font24 = fonts->Get("oetztype_24");
  font30Black = fonts->Get("oetztype_30_black_stroke");
  font24Black = fonts->Get("oetztype_24_black_stroke");
  font22Grey = fonts->Get("oetztype_22_grey_stroke");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select_walls");
  StartUsingAsset(CAssetBag::TEXTURE, "map_preview_thumbs");
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "boss_images");
  StartUsingAsset(CAssetBag::TEXTURE, "medal_icons");
  StartUsingAsset(CAssetBag::TEXTURE, "cog_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "flames");

  unsigned long now = CServerTime::Get()->Now();
  CSpecialEvents::SpecialEvent *found = CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kCollectible, now);
  if (found) {
    CBTD5SpecialEvents::CollectibleEvent *event = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(found);
    eventTexture = event->texture.c_str();
    mapIcon = event->mapIcon;
    unknown7c0 = !event->usesDailyMaps;
    StartUsingAsset(CAssetBag::TEXTURE, event->texture);
    StartUsingAsset(CAssetBag::TEXTURE, event->introSheet);
    StartUsingAsset(CAssetBag::TEXTURE, "prize_sheet");
    StartUsingAsset(CAssetBag::TEXTURE, "basic_avatars");
    StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut_avatars_icons");
  }
  CBTD5SpecialEvents::BloonHuntEvent *hunt = dynamic_cast<CBTD5SpecialEvents::BloonHuntEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kBloonHunt, now));
  if (hunt && profile->rank >= hunt->rankUnlock) {
    huntJson = StringHelper::Format("collection_%s.json", hunt->bloonType.c_str());
    StartUsingAsset(CAssetBag::TEXTURE, "bloonhunt_sheet");
    std::string id = hunt->id;
    std::string before = profile->GetHuntId();
    if (id != before) {
      profile->ResetHunt();
      profile->SetHuntId(id);
      profile->SaveTo(systems->files, true, true);
    }
  }
  if (CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kBloonvasion, now)) {
    StartUsingAsset(CAssetBag::TEXTURE, "prize_sheet");
    StartUsingAsset(CAssetBag::TEXTURE, "basic_avatars");
    StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut_avatars_icons");
    StartUsingAsset(CAssetBag::TEXTURE, "quest_icons");
  }
  if (crucible->FindRunning("")) {
    StartUsingAsset(CAssetBag::TEXTURE, "prize_sheet");
    StartUsingAsset(CAssetBag::TEXTURE, "basic_avatars");
    StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut_avatars_icons");
    StartUsingAsset(CAssetBag::TEXTURE, "quest_icons");
    StartUsingAsset(CAssetBag::TEXTURE, "the_crucible");
  }
  if (mixNMatch->FindRunning("")) {
    StartUsingAsset(CAssetBag::TEXTURE, "prize_sheet");
    StartUsingAsset(CAssetBag::TEXTURE, "basic_avatars");
    StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut_avatars_icons");
    StartUsingAsset(CAssetBag::TEXTURE, "quest_icons");
  }
  void *preferredEvent = preferredMonkeys->FindRunning("");
  if (preferredEvent) {
    StartUsingAsset(CAssetBag::TEXTURE, "basic_avatars");
    StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut_avatars_icons");
    SPreferredMonkeyInfo info = preferredMonkeys->GetPreferredMonkeyInfo(0, "");
    if (info.IsActive() && !info.building.empty()) {
      SBuildingInfo *building = systems->buildings->GetInfo(info.building);
      if (building) StartUsingAsset(CAssetBag::TEXTURE, building->sheet);
    }
  }
  void *teamEvent = monkeyTeams->FindRunning("");
  if (teamEvent) {
    StartUsingAsset(CAssetBag::TEXTURE, "basic_avatars");
    StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut_avatars_icons");
  }
  StartUsingAsset(CAssetBag::FONT, "map_name_font");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_grey_stroke");

  std::string file = "tracklist.json";
  if (data) {
    if (SCoopTrackSelectData *coopData = dynamic_cast<SCoopTrackSelectData *>(data)) {
      coop = true;
      waiting = coopData->waiting;
      file = "coop_tracklist.json";
      delete coopData;
    } else {
      CTrackSelectData *selectData = dynamic_cast<CTrackSelectData *>(data);
      startTrack = selectData->track;
      unlocked = selectData->unlocked;
      unknown2e8 = selectData->unknown38;
      unknown31c = selectData->unknown3c;
      unknown31d = selectData->unknown3d;
      unknown31e = selectData->unknown3e;
      unknown31f = selectData->unknown3f;
      unknown320 = selectData->unknown40;
      unknown321 = selectData->unknown41;
      delete selectData;
    }
  }
  glow = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/ScreenDefinitions/MapSelectScreen/",
                                                                     "unlock_rotating_glow_compoundsprite.json", true), 0);
  glow->timeline->Loop(false);
  glow->visible = false;
  std::vector<Vec3> colours;
  LoadJsonTrackList(file, colours, coop);

  const std::string folder = "Assets/JSON/UILayout/";
  rear = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
         textures->GetCompoundSprite(folder, "map_select_rear.json", true), 0);
  front = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
         textures->GetCompoundSprite(folder, "map_select_front.json", true), 0);
  cogs = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2),
         textures->GetCompoundSprite(folder, "rotating_cog_layout.json", true), 0);
  packName = new CBuildingName(mapNameFont, sequencer, 0);
  packName->SetPosition(MovedBy(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2), 0.0f, -114.0f));
  packName->HideLetters();
  bestRound = new CTextObject(Vec2(0, 0), font36, "");
  bestRound->SetPosition(MovedBy(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2), 0.0f, 120.0f));
  bestRound->SetColour(CColour::kText, 0);
  bestDifficulty = new CTextObject(Vec2(0, 0), font36, "");
  bestDifficulty->SetPosition(MovedBy(Vec2(CScreen::Instance()->GetWidth() / 2, CScreen::Instance()->GetHeight() / 2), 0.0f, 140.0f));
  bestDifficulty->SetColour(CColour::kText, 0);
  moneyBar = CreateMoneyBar(this, systems->platform->hasShop, "MonkeyMoney", true);
  stats = new CStatsPanel(systems, this);
  stats->Create(font24, font24Black, colours);

  float y = CScreen::Instance()->GetHeight() * 0.875;
  CSpecialEvents *running = CSpecialEvents::Get();
  if (!coop) {
    CBTD5SpecialEvents::BloonvasionEvent *invasion = dynamic_cast<CBTD5SpecialEvents::BloonvasionEvent *>(
        running->FindRunning(CBTD5SpecialEvents::kBloonvasion, CServerTime::Get()->Now()));
    CBTD5SpecialEvents::TheCrucibleEvent *crucibleEvent = dynamic_cast<CBTD5SpecialEvents::TheCrucibleEvent *>(
        running->FindRunning(CBTD5SpecialEvents::kTheCrucible, CServerTime::Get()->Now()));
    CBTD5SpecialEvents::MixNMatchEvent *mix = dynamic_cast<CBTD5SpecialEvents::MixNMatchEvent *>(
        running->FindRunning(CBTD5SpecialEvents::kMixNMatch, CServerTime::Get()->Now()));
    if (crucibleEvent && !coop) {
      if (startTrack.empty() && !items.empty() && !(profile->tips & 0x1000)) startTrack = items[0]->GetTrack();
      AddCrucible(crucibleEvent);
    } else if (mix && !coop) {
      if (systems->mixNMatch->FindRunning(mix->id)) {
        if (startTrack.empty() && !items.empty() && !(profile->tips & 0x1000)) startTrack = items[0]->GetTrack();
        AddMixNMatch(mix);
      }
    } else if (invasion && !coop) {
      if (startTrack.empty() && !items.empty() && !(profile->tips & 0x1000)) startTrack = items[0]->GetTrack();
      AddBloonvasion(invasion);
    }
    SPreferredMonkeyInfo preferred = preferredMonkeys->GetPreferredMonkeyInfo(0, "");
    if (preferred.IsActive()) {
      preferredId = preferred.id;
      preferredIndex = preferred.index;
    }
    SMonkeyTeamInfo team = monkeyTeams->GetMonkeyTeamInfo(0, "");
    if (team.IsActive()) {
      teamId = team.id;
      teamIndex = team.index;
    }
    if (unknown31e) {
      if (preferred.IsActive()) {
        if (!profile->IsPreferredMonkeyDone(preferred.id, preferred.index)) startTrack = preferred.track;
        profile->masteryOn = false;
      }
    } else if (unknown31f) {
      if (team.IsActive()) {
        if (!profile->IsMonkeyTeamDone(team.id, team.index)) startTrack = team.track;
        profile->masteryOn = false;
      }
    }
  }
  CreateScroller();

  float margin = 5;  // a local starts here and lives to the end; which one is not known
  homeButton = new CSpriteButton(touch, "Home", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_back"), true);
  homeButton->AddAction(SButtonAction(15, 8, this));
  homeButton->SetPosition(homeButton->half + Vec2(5, 5));
  selected = 0;
  previousButton = new CSpriteButton(touch, "PrevMission", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_blue_arrow"), false);
  previousButton->SetParent(scroller);
  previousButton->unknownec = true;
  previousButton->unknowned = true;
  previousButton->SetPosition(RoundHalfUp(Vec2(CScreen::Instance()->GetWidth() * -0.45f, 0)));
  previousButton->SetPosition(RoundHalfUp(Vec2(-CScreen::Instance()->fullWidth * 0.5 + 50, 0)));
  previousButton->AddAction(SButtonAction(15, 4, this));
  nextButton = new CSpriteButton(touch, "NextMission", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_blue_arrow"), false);
  nextButton->SetParent(scroller);
  nextButton->unknownec = true;
  nextButton->unknowned = true;
  nextButton->SetPosition(RoundHalfUp(Vec2(CScreen::Instance()->fullWidth * 0.5 - 50, 0)));
  nextButton->AddAction(SButtonAction(15, 4, this));
  nextButton->SetScaleX(-1);
  if (!coop) {
    int packs = profile->masteryPacks;
    float halfWidth = items[0]->animation->GetScaledWidth() * 0.5f;
    float halfHeight = items[0]->animation->GetScaledHeight() * 0.5f;
    masteryHolder = new CPoppingObject(systems, 0, 6, 1, 0.2f);
    masteryHolder->SetPosition(FromMiddle(CScreen::Instance()->GetWidth(), CScreen::Instance()->GetHeight(), halfWidth + 45, halfHeight * 1.11));
    masteryButton = CreateButton("MasteryToggle", "newshared_button", "", "", Vec2(0, 0));
    masteryButton->SetLocked(1, packs == 0);
    masteryButton->ScaleTo(0.7f);
    masteryHolder->AddChild(masteryButton);
    light = new CSprite(Vec2(20, -6), textures->GetSpriteInfoPtr("newshared", "newshared_button_light"), false);
    CSprite *lightOff = new CSprite(Vec2(14, -16), textures->GetSpriteInfoPtr("newshared", "newshared_lightOFF_small"), false);
    light->AddChild(lightOff);
    light->SetParent(masteryButton);
    lightOn = new CSprite(Vec2(14, -16), textures->GetSpriteInfoPtr("newshared", "newshared_lightON_small"), false);
    lightOn->visible = profile->masteryOn;
    lightOn->SetParent(light);
    CSprite *badge = new CSprite(Vec2(0, -1), textures->GetSpriteInfoPtr("shared_sheet", "mastery_badge"), false);
    SetScaleTo(badge, 1);
    masteryButton->AddChild(badge);
    padlock = new CSprite(Vec2(14, -16), textures->GetSpriteInfoPtr("newshared", "newshared_info"), false);
    SetScaleTo(padlock, 0.7f);
    padlock->visible = false;
    light->AddChild(padlock);
  }

  CBTD5SpecialEvents::CollectibleEvent *collectible = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(
      running->FindRunning(CBTD5SpecialEvents::kCollectible, CServerTime::Get()->Now()));
  if (collectible && (collectible->canShowInCoop || !coop)) {
    hasTimers = true;
    collectibleButton = new CSpriteButton(touch, "CollectibleEvent", Vec2(GetEventButtonX(), y - 20.0f), textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), false);
    collectibleButton->AddAction(SButtonAction(1, 8, this));
    collectibleButton->unknownec = true;
    collectibleButton->unknowned = true;
    collectibleSprite = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "spinning_flare.json", true), 0);
    static_cast<CCompoundSprite *>(collectibleSprite)->timeline->Loop(false);
    collectibleSprite->SetParent(collectibleButton);
    SetScaleTo(collectibleSprite, 0.65f);
    collectibleSprite->visible = false;
    CTextObject *text = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), loc->GetText(collectible->buttonText, 0));
    text->SetParent(collectibleButton);
    text->SetPosition(Vec2(-30, 0));
    text->SetWrap(50, true);
    text->SetColour(CColour::kReward, 0);
    text->SetLayer(1);
    text->Layout();
    SetScaleTo(text, 0.9f);
    float height = collectibleButton->GetScaledHeight();
    float textHeight = text->GetScaledHeight();
    if (textHeight > (float)(height * 0.85)) {
      text->SetWrap(70, true);
      text->Layout();
      if (text->GetScaledWidth() > 50) SetScaleTo(text, 50 / text->GetScaledWidth());
    }
    collectible5c0 = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr(collectible->texture, collectible->uiIcon), false);
    Vec2 iconAt(17 - collectibleButton->GetHalfScaledWidth(), -3);
    collectible5c0->SetParent(collectibleButton);
    collectible5c0->SetPosition(iconAt);
    Vec2 clockAt(26 - collectibleButton->GetHalfScaledWidth(), 20.0f);
    CSprite *clock = new CSprite(Vec2(0, 0) + collectible5c0->GetScaledWidth(), textures->GetSpriteInfoPtr("shared_sheet", "stopwatch_icon"), false);
    clock->SetParent(collectibleButton);
    clock->SetPosition(clockAt);
    clock->SetLayer(1);
    clock->visible = false;
    SetScaleTo(clock, 0.75f);
    clockAt = clockAt + Vec2(clock->GetScaledWidth(), 2);
    collectibleTimer = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), "");
    collectibleTimer->SetParent(collectibleButton);
    collectibleTimer->SetPosition(clockAt);
    collectibleTimer->SetLayer(1);
    collectibleTimer->visible = false;
    SetScaleTo(collectibleTimer, 0.8f);
    collectibleSprite->SetPosition(collectible5c0->GetPosition());
    transition5e8 = sequencer->Create(0, true);
    sequencer->AddStep(transition5e8, 0, 1, 1, 0.2f, 0);
    sequencer->AddStep(transition5e8, 1, 1, 1, 1.5f, 0);
    sequencer->AddStep(transition5e8, 1, 0, 1, 0.2f, 0);
    sequencer->Restart(transition5e8);
    sequencer->Pause(transition5e8);
    float delay = unlocked.size() ? 0.3f : 0;
    if (!(unknown2e8 > 0)) {
      collectibleSprite->SetVisible(profile->HasCollected(collectible->rewardLevels));
    } else {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(0));
      Vec2 size = item->animation->GetScaledSize();
      float x = CScreen::Instance()->GetWidth() / 2;
      float right = size.x * 0.5f;
      x += right;
      float y = CScreen::Instance()->GetHeight() / 2;
      float up = size.y * -0.5f;
      y += up;
      collectible5d0 = new CBasePositionableObject;
      collectible5d0->SetPosition(Vec2(x, y));
      collectible5d8 = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/ScreenDefinitions/MapSelectScreen/",
                                                                               "unlock_rotating_glow_compoundsprite.json", true), 0);
      static_cast<CCompoundSprite *>(collectible5d8)->timeline->Loop(false);
      collectible5d8->SetParent(collectible5d0);
      SetScaleTo(collectible5d8, 0.65f);
      collectible5e0 = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr(collectible->texture, collectible->uiIcon), false);
      collectible5e0->SetParent(collectible5d0);
      path.p1 = Vec2(x, y);
      path.p2 = Vec2(x, y) + Vec2(10, -30);
      path.p3 = Vec2(x, y) + Vec2(30, -10);
      path.p4 = iconAt + collectibleButton->GetPosition();
      collectible5d0->visible = false;
      transition2ec = sequencer->Create(0, true);
      sequencer->AddStep(transition2ec, 0, 0, delay, 0);
      sequencer->AddStep(transition2ec, 0, 0, 1, 0);
      sequencer->AddStep(transition2ec, 0, 1, 1, 3);
      sequencer->Pause(transition2ec);
      transition2f4 = sequencer->Create(0, true);
      sequencer->AddStep(transition2f4, 1, 1, delay, 0);
      sequencer->AddStep(transition2f4, 1, 0, 1, 3);
      sequencer->Pause(transition2f4);
      transition2f0 = sequencer->Create(0, true);
      sequencer->AddStep(transition2f0, 1, 1, delay, 0);
      sequencer->AddStep(transition2f0, 1, 1, 0.8f, 0);
      sequencer->AddStep(transition2f0, 1, 1.6f, 0.4f, 3);
      sequencer->AddStep(transition2f0, 1.6f, 1, 0.4f, 3);
      sequencer->AddStep(transition2f0, 1, 0.5f, 0.3f, 3);
      sequencer->AddStep(transition2f0, 0.5f, 0, 0.1f, 3);
      sequencer->Pause(transition2f0);
      transition2f8 = sequencer->Create(0, true);
      sequencer->AddStep(transition2f8, 1, 1, 1, delay, 0);
      sequencer->AddStep(transition2f8, 1, 1.4f, 1, 0.1f, 3);
      sequencer->AddStep(transition2f8, 1.4f, 1, 1, 0.1f, 3);
      sequencer->AddStep(transition2f8, 1, 1, 1, 0.05f, 3);
      sequencer->AddStep(transition2f8, 1, 1.2f, 1, 0.05f, 3);
      sequencer->AddStep(transition2f8, 1.2f, 1, 1, 0.05f, 3);
      sequencer->AddStep(transition2f8, 1, 1, 1, 1.5f, 0);
      sequencer->Restart(transition2f8);
      sequencer->Pause(transition2f8);
    }
  }

  CBTD5SpecialEvents::BossEvent *bossEvent = bosses->GetEvent();
  if (bossEvent && !coop) {
    hasTimers = true;
    std::string name = bosses->name;
    int type = systems->bloonFactory->names.Find(0, name);
    bossButton = new CSpriteButton(touch, "BossEvent", Vec2(GetEventButtonX(), y - 20.0f), textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), false);
    bossButton->AddAction(SButtonAction(1, 8, this));
    bossButton->unknownec = true;
    bossButton->unknowned = true;
    static_cast<CSprite *>(bossButton)->visible = false;
    bossGlow = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "spinning_flare.json", true), 0);
    static_cast<CCompoundSprite *>(bossGlow)->timeline->Loop(false);
    bossGlow->SetParent(bossButton);
    SetScaleTo(bossGlow, 0.65f);
    std::string lower = ToLower(name.c_str());
    std::string icon = StringHelper::Format("%s_icon", lower.c_str());
    bossIcon = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("map_select", icon), false);
    float x = -bossButton->GetHalfScaledWidth() + bossIcon->GetHalfScaledWidth() + 2;
    bossIcon->SetParent(bossButton);
    bossIcon->SetPosition(Vec2(x, 0.0f));
    bossTick = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("map_select", icon), false);
    bossTick->SetParent(bossButton);
    bossTick->SetPosition(Vec2(x, 0.0f));
    bossTick->visible = false;
    bossText = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), loc->GetText(0xbba, 0));
    bossText->SetParent(bossButton);
    bossText->SetPosition(Vec2(-10, 0));
    SetScaleTo(bossText, 0.9f);
    bossText->SetWrap(55, true);
    bossText->SetColour(bosses->GetTextColourForBossType(type), 0);
    bossText->SetLayer(0);
    SetScaleTo(bossText, 0.9f);
    bossText->Layout();
    float height = bossButton->GetScaledHeight();
    float textHeight = bossText->GetScaledHeight();
    if (textHeight > (float)(height * 0.85)) {
      bossText->SetWrap(70, true);
      bossText->Layout();
      if (bossText->GetScaledWidth() > 50) SetScaleTo(bossText, 50 / bossText->GetScaledWidth());
    }
    Vec2 clockAt(26 - bossButton->GetHalfScaledWidth(), 20.0f);
    boss650 = new CSprite(Vec2(0, 0) + bossIcon->GetScaledWidth(), textures->GetSpriteInfoPtr("shared_sheet", "stopwatch_icon"), false);
    boss650->SetParent(bossButton);
    boss650->SetPosition(clockAt);
    boss650->SetLayer(1);
    boss650->visible = false;
    SetScaleTo(boss650, 0.75f);
    clockAt = clockAt + Vec2(boss650->GetScaledWidth(), 2);
    boss648 = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), "");
    boss648->SetParent(bossButton);
    boss648->SetPosition(clockAt);
    boss648->SetLayer(1);
    boss648->visible = false;
    SetScaleTo(boss648, 0.8f);
    bossGlow->SetPosition(bossIcon->GetPosition());
    transition658 = sequencer->Create(0, true);
    sequencer->AddStep(transition658, 0, 1, 1, 0.2f, 0);
    sequencer->AddStep(transition658, 1, 1, 1, 1.5f, 0);
    sequencer->AddStep(transition658, 1, 0, 1, 0.2f, 0);
    sequencer->Restart(transition658);
    sequencer->Pause(transition658);
    transition65c = sequencer->Create(0, true);
    sequencer->AddStep(transition65c, 1, 0, 1, 0.3f, 0);
    sequencer->AddStep(transition65c, 0, 0, 1, 0.3f, 0);
    sequencer->Restart(transition65c);
    sequencer->Pause(transition65c);
    transition660 = sequencer->Create(0, true);
    sequencer->AddStep(transition660, 0, 1, 1, 0.3f, 0);
    sequencer->Restart(transition660);
    sequencer->Pause(transition660);
  }

  if (hunt && !coop && profile->rank >= hunt->rankUnlock) {
    hasTimers = true;
    std::string icon = StringHelper::Format("collection_%s", hunt->bloonType.c_str());
    huntButton = new CSpriteButton(touch, "BloonHuntEvent", Vec2(GetEventButtonX(), y - 20.0f), textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), false);
    huntButton->AddAction(SButtonAction(1, 8, this));
    huntButton->unknownec = true;
    huntButton->unknowned = true;
    huntSprite = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "spinning_flare.json", true), 0);
    static_cast<CCompoundSprite *>(huntSprite)->timeline->Loop(false);
    huntSprite->SetParent(huntButton);
    SetScaleTo(huntSprite, 0.65f);
    CSprite *picture = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("bloonhunt_sheet", icon.c_str()), false);
    float x = 17 - huntButton->GetHalfScaledWidth();
    picture->SetParent(huntButton);
    picture->SetPosition(Vec2(x, -3.0f));
    SetScaleTo(picture, 0.75f);
    huntSprite->SetPosition(Vec2(x, -3.0f));
    CTextObject *text = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), loc->GetText(0xbce, 0));
    text->SetParent(huntButton);
    text->SetPosition(Vec2(-10, 0));
    SetScaleTo(text, 0.9f);
    text->SetWrap(55, true);
    text->SetColour(CColour::kGold, 0);
    if (unknown31c) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(0));
      Vec2 size = item->animation->GetScaledSize();
      float x = CScreen::Instance()->GetWidth() / 2;
      float right = size.x * 0.5f;
      x += right;
      float y = CScreen::Instance()->GetHeight() / 2;
      float up = size.y * -0.5f;
      y += up;
      hunt678 = new CBasePositionableObject;
      hunt678->SetPosition(Vec2(x, y));
      hunt680 = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/ScreenDefinitions/MapSelectScreen/",
                                                                               "unlock_rotating_glow_compoundsprite.json", true), 0);
      static_cast<CCompoundSprite *>(hunt680)->timeline->Loop(false);
      hunt680->SetParent(hunt678);
      SetScaleTo(hunt680, 0.65f);
      hunt688 = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("bloonhunt_sheet", icon.c_str()), false);
      hunt688->SetParent(hunt678);
      float delay = unlocked.size() ? 0.3f : 0;
      hunt678->visible = false;
      transition6a0 = sequencer->Create(0, true);
      sequencer->AddStep(transition6a0, 0, 0, delay, 0);
      sequencer->AddStep(transition6a0, 0, 0, 1, 0);
      sequencer->AddStep(transition6a0, 0, 1, 1, 3);
      sequencer->AddStep(transition6a0, 1, 0.8f, 0.2f, 3);
      sequencer->AddStep(transition6a0, 0.8f, 1, 0.2f, 3);
      sequencer->AddStep(transition6a0, 1, 0.8f, 0.2f, 3);
      sequencer->AddStep(transition6a0, 0.8f, 1, 0.2f, 3);
      sequencer->AddStep(transition6a0, 1, 0.8f, 0.2f, 3);
      sequencer->AddStep(transition6a0, 0.8f, 1, 0.2f, 3);
      sequencer->AddStep(transition6a0, 1, 0, 0.5f, 3);
      sequencer->Restart(transition6a0);
      sequencer->Pause(transition6a0);
    }
    Vec2 clockAt(26 - huntButton->GetHalfScaledWidth(), 20.0f);
    hunt698 = new CSprite(Vec2(0, 0) + picture->GetScaledWidth(), textures->GetSpriteInfoPtr("shared_sheet", "stopwatch_icon"), false);
    hunt698->SetParent(huntButton);
    hunt698->SetPosition(clockAt);
    hunt698->SetLayer(1);
    hunt698->visible = false;
    SetScaleTo(hunt698, 0.75f);
    clockAt = clockAt + Vec2(hunt698->GetScaledWidth(), 2);
    huntTimer = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), "");
    huntTimer->SetParent(huntButton);
    huntTimer->SetPosition(clockAt);
    huntTimer->SetLayer(1);
    huntTimer->visible = false;
    SetScaleTo(huntTimer, 0.8f);
  }

  if (preferredEvent && !coop) {
    hasTimers = true;
    preferredButton = new CSpriteButton(touch, "PreferredMonkeyEvent", Vec2(GetEventButtonX(), y - 20.0f), textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), false);
    preferredButton->AddAction(SButtonAction(1, 8, this));
    preferredButton->unknownec = true;
    preferredButton->unknowned = true;
    preferredSprite = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "spinning_flare.json", true), 0);
    static_cast<CCompoundSprite *>(preferredSprite)->timeline->Loop(false);
    preferredSprite->SetParent(preferredButton);
    SetScaleTo(preferredSprite, 0.65f);
    CSprite *picture = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "preferred_monkey_icon"), false);
    float x = 17 - preferredButton->GetHalfScaledWidth();
    picture->SetParent(preferredButton);
    picture->SetPosition(Vec2(x, -3.0f));
    SetScaleTo(picture, 0.65f);
    preferredSprite->SetPosition(picture->GetPosition());
    CTextObject *text = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), loc->GetText(0xbd6, 0));
    text->SetParent(preferredButton);
    text->SetPosition(Vec2(-8, 0));
    SetScaleTo(text, 0.7f);
    text->SetWrap(54 / text->scale.x, true);
    text->SetColour(CColour::kGold, 0);
    Vec2 clockAt(26 - preferredButton->GetHalfScaledWidth(), 20.0f);
    preferred6c0 = new CSprite(Vec2(0, 0) + picture->GetScaledWidth(), textures->GetSpriteInfoPtr("shared_sheet", "stopwatch_icon"), false);
    preferred6c0->SetParent(preferredButton);
    preferred6c0->SetPosition(clockAt);
    preferred6c0->SetLayer(1);
    preferred6c0->visible = false;
    SetScaleTo(preferred6c0, 0.75f);
    clockAt = clockAt + Vec2(preferred6c0->GetScaledWidth(), 2);
    preferredTimer = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), "");
    preferredTimer->SetParent(preferredButton);
    preferredTimer->SetPosition(clockAt);
    preferredTimer->SetLayer(1);
    preferredTimer->visible = false;
    SetScaleTo(preferredTimer, 0.8f);
  }
  if (teamEvent && !coop) {
    hasTimers = true;
    teamButton = new CSpriteButton(touch, "MonkeyTeamEvent", Vec2(GetEventButtonX(), y - 20.0f), textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), false);
    teamButton->AddAction(SButtonAction(1, 8, this));
    teamButton->unknownec = true;
    teamButton->unknowned = true;
    teamSprite = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "spinning_flare.json", true), 0);
    static_cast<CCompoundSprite *>(teamSprite)->timeline->Loop(false);
    teamSprite->SetParent(teamButton);
    SetScaleTo(teamSprite, 0.65f);
    CSprite *picture = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "challenge_monkey_icon"), false);
    float x = 17 - teamButton->GetHalfScaledWidth();
    picture->SetParent(teamButton);
    picture->SetPosition(Vec2(x, -3.0f));
    SetScaleTo(picture, 0.65f);
    teamSprite->SetPosition(picture->GetPosition());
    CTextObject *text = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), loc->GetText(0xbdd, 0));
    text->SetParent(teamButton);
    text->SetPosition(Vec2(-8, 0));
    SetScaleTo(text, 0.7f);
    text->SetWrap(54 / text->scale.x, true);
    text->SetColour(CColour::kGold, 0);
    Vec2 clockAt(26 - teamButton->GetHalfScaledWidth(), 20.0f);
    team740 = new CSprite(Vec2(0, 0) + picture->GetScaledWidth(), textures->GetSpriteInfoPtr("shared_sheet", "stopwatch_icon"), false);
    team740->SetParent(teamButton);
    team740->SetPosition(clockAt);
    team740->SetLayer(1);
    team740->visible = false;
    SetScaleTo(team740, 0.75f);
    clockAt = clockAt + Vec2(team740->GetScaledWidth(), 2);
    teamTimer = new CTextObject(Vec2(0, 0), fonts->Get("oetztype_20_black_stroke"), "");
    teamTimer->SetParent(teamButton);
    teamTimer->SetPosition(clockAt);
    teamTimer->SetLayer(1);
    teamTimer->visible = false;
    SetScaleTo(teamTimer, 0.8f);
  }

  PlaceEventButtons();
  UpdateTimers();
  RefreshCollectibles(false);
  RefreshBossButton(true);
  RefreshHunt(false);
  RefreshPreferredMonkey(false);
  RefreshCrucible(false);
  RefreshMixNMatch(false);
  RefreshMonkeyTeam(false);
  UpdateEventButtons(STimeStep().seconds);
  hasTimers = true;
  sinceTimers = timersEvery + 10;
  OnMiddle(scroller, scroller->middle);
}

void CTrackSelectionScreen::LoadJsonTrackList(const std::string &file, std::vector<Vec3> &colours, bool coopList) {
  CTrackList *list = coopList ? systems->coopTracks : systems->tracks;
  std::vector<CColour> packColours = list->GetDifficultyColours();
  for (size_t i = 0; i < packColours.size(); i++) colours.push_back(Vec3(packColours[i].r, packColours[i].g, packColours[i].b));
  const std::string folder = "Assets/Textures/";
  memset(&counts, 0, sizeof(counts));
  int inPack[5] = {0};
  CPlayerProfile *profile = this->profile;
  SSpriteInfo *eventIcon = 0;
  if (eventTexture != "" && mapIcon != "") eventIcon = textures->GetSpriteInfoPtr(eventTexture, mapIcon);
  std::vector<STrack> tracks = list->GetTracks();
  for (size_t i = 0; tracks.size() > i; i++) {
    const STrack &track = tracks[i];
    int index = inPack[track.difficulty];
    std::string name = systems->loc->GetText(track.name, 0);
    bool isNew = track.isNew;
    std::string thumb = "track_thumbs/" + track.id + "_thumb";
    std::string preview = "preview_" + track.id + "_thumb";
    SSpriteInfo *picture = 0, *previewInfo = 0;
    STextureSheet *texture = textures->GetTexture(thumb);
    if (!texture) texture = textures->AddTexture(folder, thumb, kTextureTypePng, false);
    if (texture) {
      SSpriteInfo *whole = new SSpriteInfo(MakeSpriteInfo(list->GetWidth(), list->GetHeight(), Vec2(0, 0),
                                                          Vec2(list->GetWidth(), list->GetHeight()), Vec2(1, 1), Vec2(0, 0), Vec2(0, 0)));
      whole->texture = texture;
      picture = whole;
      previewInfo = textures->GetSpriteInfoPtr("map_preview_thumbs", preview);
    } else {
      Problem(0, "No thumb texture?", MENU_FILE,
              "void CTrackSelectionScreen::LoadJsonTrackList(const std::string &, std::vector<CVec3> &, bool)", 2761);
    }
    STrackInfo info(track.id + "_thumb", track.id + "_thumb", track.id, "", name, colours[track.difficulty], track.difficulty, index,
                    track.unlockRequirement, -1);
    info.isLocked = track.unknown42;
    info.towers = track.unknown48;
    info.rank = track.rankRequirement;
    std::string saved = track.id;
    if (coop) {
      saved = GetCoopTrackName(saved);
    } else if (systems->profile->masteryOn) {
      saved = GetMasteryTrackName(saved);
    }
    CPlayerProfile::Medals *medals = profile->GetTrack(saved);
    bool unlockedNow = IsUnlocked(track.id, track.difficulty, index, track.unlockRequirement, track.unknown48, track.rankRequirement);
    if (unlockedNow || !track.unknown42) {
      ranks[track.difficulty].push_back(track.rankRequirement);
      CMapSelectItem *item =
          new CMapSelectItem(systems, previewInfo, picture, info, coop, eventIcon, huntJson, unknown7c0, "map_border_compound.json");
      items.push_back(item);
      item->unknown250->visible = track.difficulty == 4;
      item->SetLocked(systems, !unlockedNow, track.unknown42);
      if (unlockedNow) {
        if (track.unknown42 && !this->profile->HasSeen(saved + "_fade")) item->ShowFade();
        if (startTrack == track.id) {
          for (size_t j = 0; j < unlocked.size(); j++) item->SetMedal(unlocked[j]);
        }
      }
      if (isNew && (!medals || medals->round == 0)) item->unlocking = true;
      if (unlockedNow || !track.unknown42) {
        CSprite *bar = new CSprite(Vec2(0, list->GetHeight() * -0.5f) + Vec2(0, 18), textures->GetSpriteInfoPtr("map_select", "difficulty_bar"), false);
        item->SetGlow(glow);
        item->SetTitle(bar);
        boost::shared_ptr<CFont> font = fonts->Get("oetztype_36");
        std::string text;
        if (!item->GetInfoRef().isLocked || IsUnlocked(item->GetInfo())) {
          text = item->unlockText;
        } else {
          text = loc->GetText(1242, 0);
        }
        CTextObject *title = new CTextObject(Vec2(0, -3), font, text);
        bar->AddChild(title);
        float width = bar->GetScaledWidth() - 20;
        title->Layout();
        if (title->GetScaledWidth() > width) {
          float scale = width / title->GetScaledWidth();
          title->SetScale(scale, scale);
        }
        title->SetColour(CColour(item->colour.x, item->colour.y, item->colour.z, 255), 0);
      }
      inPack[track.difficulty]++;
    }
  }
}

void CTrackSelectionScreen::AddCrucible(CBTD5SpecialEvents::TheCrucibleEvent *event) {
  SCrucibleInfo info = crucible->GetRunning(0, "");
  if (event->map == "the_crucible" && info.track == "the_crucible") {
    hasTimers = true;
    if (info.IsActive()) {
      crucibleId = info.id;
      crucibleIndex = info.index;
    }
    const std::string button = "TheCrucibleEvent";
    iconHolder = new CBasePositionableObject;
    iconHolder->SetPosition(packName->GetScreenPosition());
    leftHolder = new CPoppingObject(systems, 0, 6, 1, 0.2f);
    iconHolder->AddChild(leftHolder);
    rightHolder = new CPoppingObject(systems, 0, 6, 1, 0.2f);
    iconHolder->AddChild(rightHolder);
    CSprite *left = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "icon_crucible"), false);
    left->SetParent(leftHolder);
    CSprite *right = new CSprite(Vec2(0, 0), left->GetSpriteInfo(), false);
    right->SetParent(rightHolder);
    leftIcon = left;
    rightIcon = right;
    SSpriteInfo *eventIcon = 0;
    if (eventTexture != "" && mapIcon != "") eventIcon = textures->GetSpriteInfoPtr(eventTexture, mapIcon);
    std::string thumb = "track_thumbs/" + event->map + "_thumb";
    std::string preview = "preview_" + event->map + "_thumb";
    SSpriteInfo *picture = 0, *previewInfo = 0;
    STextureSheet *texture = textures->GetTexture(thumb);
    if (!texture) texture = textures->AddTexture("Assets/Textures/", thumb, kTextureTypePng, false);
    if (texture) {
      SSpriteInfo *whole = new SSpriteInfo(MakeSpriteInfo(250, 180, Vec2(0, 0), Vec2(250, 180), Vec2(1, 1), Vec2(0, 0), Vec2(0, 0)));
      whole->texture = texture;
      picture = whole;
      previewInfo = textures->GetSpriteInfoPtr("map_preview_thumbs", preview);
    }
    STrackInfo track(event->map + "_thumb", event->map + "_thumb", event->map, button, loc->GetText(0xc9c, 0),
                     Vec3(255, 179, 1), -2, -1, -1, -1);
    track.packName = loc->GetText(0xc9d, 0);
    track.icon = right->GetSpriteInfo();
    CMapSelectItem *item =
        new CMapSelectItem(systems, previewInfo, picture, track, coop, eventIcon, huntJson, unknown7c0, "map_border_compound_grey.json");
    item->crucibleId = event->id;
    CSprite *bar = new CSprite(Vec2(0, -73), textures->GetSpriteInfoPtr("newshared", "stone_title_bar"), false);
    item->SetGlow(glow);
    item->SetTitle(bar);
    item->HideMedals();
    CTextObject *title = new CTextObject(Vec2(0, -3), fonts->Get("oetztype_36"), item->unlockText);
    bar->AddChild(title);
    float width = bar->GetScaledWidth() * 0.7;
    title->Layout();
    if (title->GetScaledWidth() > width) {
      float scale = width / title->GetScaledWidth();
      title->SetScale(scale, scale);
    }
    title->SetColour(CColour::kGold, 0);
    items.insert(items.begin(), item);
  }
}

void CTrackSelectionScreen::AddMixNMatch(CBTD5SpecialEvents::MixNMatchEvent *event) {
  SMixNMatchInfo info = mixNMatch->GetRunning(0, "");
  if (!systems->tracks->Has(info.track)) return;
  hasTimers = true;
  std::string border = "map_border_compound_red.json";
  std::string titleBar = "mix_n_match_title_bar";
  std::string icon = "mix_n_match_icon";
  CColour colour = CColour::kGold;
  int packId = 3239, nameId = 3238;
  float titleY = -8, titleWidth = 0.7f;
  if (info.IsActive()) {
    mixNMatchId = info.id;
    mixNMatchIndex = info.index;
    if (info.unknown18) {
      border = "map_border_compound_green.json";
      titleBar = "trick_or_treat_title_bar";
      icon = "icon_trick_or_treat";
      colour = CColour(205, 245, 0, 255);
      packId = 3245;
      nameId = 3244;
      titleY = -2;
      titleWidth = 0.55f;
    } else if (info.unknown19) {
      border = "map_border_compound_striped.json";
      titleBar = "stocking_fillers_title_bar";
      icon = "stocking_fillers_icon";
      colour = CColour(255, 255, 255, 255);
      packId = 3251;
      nameId = 3250;
      titleY = -2;
      titleWidth = 0.55f;
    }
  }
  const std::string button = "MixNMatchEvent";
  iconHolder = new CBasePositionableObject;
  iconHolder->SetPosition(packName->GetScreenPosition());
  leftHolder = new CPoppingObject(systems, 0, 6, 1, 0.2f);
  iconHolder->AddChild(leftHolder);
  rightHolder = new CPoppingObject(systems, 0, 6, 1, 0.2f);
  iconHolder->AddChild(rightHolder);
  CSprite *left = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", icon), false);
  left->SetParent(leftHolder);
  CSprite *right = new CSprite(Vec2(0, 0), left->GetSpriteInfo(), false);
  right->SetParent(rightHolder);
  leftIcon = left;
  rightIcon = right;
  SSpriteInfo *eventIcon = 0;
  if (eventTexture != "" && mapIcon != "") eventIcon = textures->GetSpriteInfoPtr(eventTexture, mapIcon);
  std::string thumb = "track_thumbs/" + info.track + "_thumb";
  std::string preview = "preview_" + info.track + "_thumb";
  SSpriteInfo *picture = 0, *previewInfo = 0;
  STextureSheet *texture = textures->GetTexture(thumb);
  if (!texture) texture = textures->AddTexture("Assets/Textures/", thumb, kTextureTypePng, false);
  if (texture) {
    SSpriteInfo *whole = new SSpriteInfo(MakeSpriteInfo(250, 180, Vec2(0, 0), Vec2(250, 180), Vec2(1, 1), Vec2(0, 0), Vec2(0, 0)));
    whole->texture = texture;
    picture = whole;
    previewInfo = textures->GetSpriteInfoPtr("map_preview_thumbs", preview);
    texture->AddUser();
  }
  STrackInfo track(info.track + "_thumb", info.track + "_thumb", info.track, button, loc->GetText(nameId, 0),
                   Vec3(255, 179, 1), -2, -1, -1, -1);
  track.packName = loc->GetText(packId, 0);
  track.icon = right->GetSpriteInfo();
  CMapSelectItem *item =
      new CMapSelectItem(systems, previewInfo, picture, track, coop, eventIcon, huntJson, unknown7c0, border);
  item->mixNMatchId = event->id;
  item->SetMixNMatchCycle(mixNMatch->GetCycle());
  CSprite *bar = new CSprite(Vec2(0, -73), textures->GetSpriteInfoPtr("newshared", titleBar), false);
  item->SetGlow(glow);
  item->SetTitle(bar);
  item->HideMedals();
  CTextObject *title = new CTextObject(Vec2(0, titleY), fonts->Get("oetztype_36"), item->unlockText);
  bar->AddChild(title);
  float width = bar->GetScaledWidth() * titleWidth;
  title->Layout();
  if (title->GetScaledWidth() > width) {
    float scale = width / title->GetScaledWidth();
    title->SetScale(scale, scale);
  }
  title->SetColour(colour, 0);
  items.insert(items.begin(), item);
}

void CTrackSelectionScreen::AddBloonvasion(CBTD5SpecialEvents::BloonvasionEvent *event) {
  if (event->track == "bloonvasion") {
    hasTimers = true;
    const std::string button = "BloonvasionEvent";
    CColour colour(80, 24, 0, 255);
    iconHolder = new CBasePositionableObject;
    iconHolder->SetPosition(packName->GetScreenPosition());
    leftHolder = new CPoppingObject(systems, 0, 6, 1, 0.2f);
    iconHolder->AddChild(leftHolder);
    rightHolder = new CPoppingObject(systems, 0, 6, 1, 0.2f);
    iconHolder->AddChild(rightHolder);
    CSprite *left = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "bloonvasion_icon"), false);
    left->SetParent(leftHolder);
    CSprite *right = new CSprite(Vec2(0, 0), left->GetSpriteInfo(), false);
    right->SetParent(rightHolder);
    leftIcon = left;
    rightIcon = right;
    SSpriteInfo *eventIcon = 0;
    if (eventTexture != "" && mapIcon != "") eventIcon = textures->GetSpriteInfoPtr(eventTexture, mapIcon);
    std::string thumb = "track_thumbs/" + event->track + "_thumb";
    std::string preview = "preview_" + event->track + "_thumb";
    SSpriteInfo *picture = 0, *previewInfo = 0;
    STextureSheet *texture = textures->GetTexture(thumb);
    if (!texture) texture = textures->AddTexture("Assets/Textures/", thumb, kTextureTypePng, false);
    if (texture) {
      SSpriteInfo *whole = new SSpriteInfo(MakeSpriteInfo(250, 180, Vec2(0, 0), Vec2(250, 180), Vec2(1, 1), Vec2(0, 0), Vec2(0, 0)));
      whole->texture = texture;
      picture = whole;
      previewInfo = textures->GetSpriteInfoPtr("map_preview_thumbs", preview);
    }
    STrackInfo track(event->track + "_thumb", event->track + "_thumb", event->track, button, loc->GetText(2992, 0),
                     Vec3(255, 179, 1), -2, -1, -1, -1);
    track.packName = loc->GetText(2995, 0);
    track.icon = right->GetSpriteInfo();
    CMapSelectItem *item =
        new CMapSelectItem(systems, previewInfo, picture, track, coop, eventIcon, huntJson, unknown7c0, "map_border_compound_gold.json");
    item->bloonvasionId = event->id;
    CCompoundSprite *bar = new CCompoundSprite(
        Vec2(0, -73), textures->GetCompoundSprite("Assets/JSON/UILayout/Bloonvasion/", "bloonvasion_title_bar.json", true), 0);
    bar->timeline->Loop(false);
    item->SetGlow(glow);
    item->SetTitle(bar);
    item->HideMedals();
    CTextObject *title = new CTextObject(Vec2(0, -3), fonts->Get("oetztype_36"), item->unlockText);
    bar->AddChild(title);
    float width = bar->GetScaledWidth() - 20;
    title->Layout();
    if (title->GetScaledWidth() > width) {
      float scale = width / title->GetScaledWidth();
      title->SetScale(scale, scale);
    }
    title->SetColour(colour, 0);
    items.insert(items.begin(), item);
  }
}

void CTrackSelectionScreen::CreateScroller() {
scroller = new CDynamicScroller((CGameSystemPointers *)&textures, Vec2((float)(CScreen::Instance()->GetWidth() / 2), CScreen::Instance()->GetHeight() / 2), Vec2(CScreen::Instance()->GetWidth(), CScreen::Instance()->GetHeight() / 2));
  scroller->SetLimit(1, Vec2(0.5f, 0));
  scroller->snaps = true;
  scroller->AddDelegate(this);
  scroller->SetSpacing(Vec2(240, 0));
  scroller->unknown1f8 = true;
  CCenterDistScrollSorter *order = new CCenterDistScrollSorter;
  scroller->SetOrder(order);
  unsigned count = items.size();
  for (unsigned i = 0; i < count; i++) scroller->Add(items[i]);
  if (startTrack != "") {
    for (unsigned i = 0; i < count; i++) {
      if (startTrack == dynamic_cast<CMapSelectItem *>(scroller->GetItem(i))->GetTrack()) {
        scroller->ScrollTo(-(int)i);
        break;
      }
    }
  } else {
    unsigned first = 0;  // the event's own entry stands before it
    if (crucible->isRunning) {
      if (!unknown320) {
        SCrucibleInfo info = crucible->GetInfo(crucibleIndex, crucibleId);
        if (profile->IsCrucibleDone(info.id, info.index) && scroller->GetCount() != 0) {
          CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(0));
          if (!item->GetCrucibleId().empty()) first = 1;
        }
      }
    } else if (mixNMatch->isRunning) {
      if (!unknown321) {
        SMixNMatchInfo info = mixNMatch->GetInfo(mixNMatchIndex, mixNMatchId);
        if (profile->IsMixNMatchDone(info.id, info.index) && scroller->GetCount() != 0) {
          CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(0));
          if (!item->GetMixNMatchId().empty()) first = 1;
        }
      }
    } else if (bloonvasion->isRunning) {
      if (bloonvasion->GetDay(profile->bloonvasionRound) >= 6 && scroller->GetCount() != 0) {
        CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(0));
        if (!item->GetBloonvasionId().empty()) first = 1;
      }
    }
    scroller->ScrollTo(-(float)first);
  }
  scroller->Update(STimeStep().seconds);
  lastPixels = scroller->pixels;
  CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(0));
  glow->SetPosition(item->glowPoint->GetScreenPosition());
  RefreshItems(!coop && systems->profile->masteryOn);
}

void CTrackSelectionScreen::UpdateTimers() {
  if (!collectibleButton && !bossButton && !huntButton && !preferredButton && !teamButton &&
      crucibleId == "" && crucibleIndex == -1 && mixNMatchId == "" && mixNMatchIndex == -1)
    return;
  unsigned long now = CServerTime::Get()->Now();
  unsigned long clock = serverClock.time;
  CBTD5SpecialEvents::BossEvent *boss = bosses->GetEvent();
  CBTD5SpecialEvents::CollectibleEvent *collectible = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kCollectible, now));
  CBTD5SpecialEvents::BloonvasionEvent *invasion = dynamic_cast<CBTD5SpecialEvents::BloonvasionEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kBloonvasion, now));
  CBTD5SpecialEvents::BloonHuntEvent *hunt = dynamic_cast<CBTD5SpecialEvents::BloonHuntEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kBloonHunt, now));
  CBTD5SpecialEvents::TheCrucibleEvent *crucibleEvent = dynamic_cast<CBTD5SpecialEvents::TheCrucibleEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kTheCrucible, now));
  CBTD5SpecialEvents::MixNMatchEvent *mix = dynamic_cast<CBTD5SpecialEvents::MixNMatchEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kMixNMatch, now));
  CBTD5SpecialEvents::PreferredMonkeyEvent *preferred = dynamic_cast<CBTD5SpecialEvents::PreferredMonkeyEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kPreferredMonkey2, now));
  if (!preferred)
    preferred = dynamic_cast<CBTD5SpecialEvents::PreferredMonkeyEvent *>(
        CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kPreferredMonkey, now));
  CBTD5SpecialEvents::MonkeyTeamEvent *team = dynamic_cast<CBTD5SpecialEvents::MonkeyTeamEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kMonkeyTeam, now));
  bool bossSoon = false, collectibleSoon = false, huntSoon = false, preferredSoon = false, teamSoon = false;
  bool crucibleSoon = false, mixSoon = false;
  if (boss && bossButton) {
    bool isWaiting = bosses->IsWaiting();
    std::string text = "";
    unsigned long next = profile->bossStart;
    unsigned long left = boss->end > now ? (boss->end - now) / 1000 : 0;
    if (!isWaiting) next += bosses->length;
    unsigned long until = (next - now) / 1000;
    if (until > left) {
      until = left;
      unknown535 = isWaiting;
    }
    if (isWaiting) {
      text = StringHelper::Format("%s", systems->loc->GetClockText(until).c_str());
      bossText->SetText(systems->loc->GetText(0xbc9, 0));
    } else {
      bossText->SetText(systems->loc->GetText(0xbba, 0));
      if (until < 60)
        text = systems->loc->GetText(0xbc5, 0);
      else
        text = "";
    }
    if (unknown535) {
      boss648->SetText("");
      boss648->visible = false;
      boss650->visible = false;
    } else {
      if (boss648) {
        boss648->SetText(text);
        boss648->visible = isWaiting;
      }
      if (boss650) boss650->visible = isWaiting;
      bossSoon = until < 3600;
    }
  }
  long seconds = clock / 1000;
  if (collectible && collectibleButton) {
    collectibleOn = true;
    if (!collectible->usesDailyMaps) {
      long next = profile->collectEventEnd;
      collectibleTimer->SetVisible(next > seconds);
      if (next > seconds) {
        int left = std::max((int)(next - seconds), 0);
        collectibleTimer->SetText(loc->GetClockText(left));
        collectibleSoon = left < 3600;
      }
    }
  } else {
    collectibleOn = false;
  }
  bloonvasionOn = invasion != 0;
  if (crucibleEvent) {
    crucibleOn = true;
    int end = crucible->GetRunning(0, "").end / 1000;
    int left = end - (int)(now / 1000);
    crucibleSoon = left < 3600;
  } else {
    crucibleOn = false;
  }
  if (mix) {
    mixNMatchOn = true;
    int end = mixNMatch->GetRunning(0, "").end / 1000;
    int left = end - (int)(now / 1000);
    mixSoon = left < 3600;
  } else {
    mixNMatchOn = false;
  }
  if (hunt && huntButton) {
    huntOn = true;
    long next = profile->nextHunt;
    huntTimer->SetVisible(next > seconds);
    if (next > seconds) {
      unsigned long untilEnd = hunt->end > now ? (hunt->end - now) / 1000 : 0;
      int left = std::max((int)(next - seconds), 0);
      if (left < untilEnd) {
        huntTimer->SetText(loc->GetClockText(left));
        huntAvailable = false;
        huntSoon = left < 3600;
      } else {
        huntOn = false;
        huntAvailable = false;
        RefreshHunt(false);
      }
    } else {
      huntAvailable = true;
    }
  } else {
    huntOn = false;
  }
  if (preferred && preferredButton) {
    preferredMonkeyOn = true;
    SPreferredMonkeyInfo info = preferredMonkeys->GetInfo(preferredIndex, preferredId);
    if (profile->IsPreferredMonkeyDone(preferredId, preferredIndex)) {
      bool changes = info.end < preferred->end;
      if (changes) {
        preferredTimer->visible = true;
        int end = preferredMonkeys->GetPreferredMonkeyInfo(0, "").end / 1000;
        int left = std::max(end - (int)(now / 1000), 0);
        preferredTimer->SetText(loc->GetClockText(left));
        preferredSoon = left < 3600;
      } else {
        preferredMonkeyOn = false;
        RefreshPreferredMonkey(false);
      }
    } else {
      preferredTimer->visible = false;
    }
  } else {
    preferredMonkeyOn = false;
  }
  if (team && teamButton) {
    monkeyTeamOn = true;
    SMonkeyTeamInfo info = monkeyTeams->GetInfo(teamIndex, teamId);
    if (profile->IsMonkeyTeamDone(teamId, teamIndex)) {
      bool changes = info.end < team->end;
      if (changes) {
        teamTimer->visible = true;
        int end = monkeyTeams->GetMonkeyTeamInfo(0, "").end / 1000;
        int left = std::max(end - (int)(now / 1000), 0);
        teamTimer->SetText(loc->GetClockText(left));
        teamSoon = left < 3600;
      } else {
        monkeyTeamOn = false;
        RefreshMonkeyTeam(false);
      }
    } else {
      teamTimer->visible = false;
    }
  } else {
    monkeyTeamOn = false;
  }
  timersEvery = bossSoon || collectibleSoon || huntSoon || preferredSoon || teamSoon || crucibleSoon || mixSoon ? 1 : 60;
}

void CTrackSelectionScreen::RefreshCollectibles(bool force) {
  if (!collectibleOn) return;
  long now = serverClock.time / 1000;
  long next = profile->nextCollectDay;
  long end = profile->collectEventEnd;
  bool started = (end != 0) & (next <= now);
  if (!started || end >= now) return;
  profile->UpdateCollectDay();
  if (!coop && !systems->profile->masteryOn) {
    for (int i = 0; i < scroller->GetCount(); i++) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
      if (item) {
        item->CreateCollectible();
        item->SetCollectible(item->isCollectible);
      }
    }
  }
}

void CTrackSelectionScreen::RefreshBossButton(bool force) {
  if (!bossButton) return;
  std::string name = bosses->name;
  int type = bosses->type;
  name = ToLower(name.c_str());
  std::string icon = StringHelper::Format("%s_icon", name.c_str());
  bool isWaiting = bosses->IsWaiting();
  if (bossDone == isWaiting && !force) return;
  if (unknown535) {
    bossButton->visible = false;
    if (bossGlow) bossGlow->visible = false;
    if (bossButton) bossButton->SetDisabled(true);
    return;
  }
  if (!bossButton->visible) bossButton->visible = true;
  bossDone = isWaiting;
  if (bossIcon && bossTick) {
    bossIcon->SetSprite(textures->GetSpriteInfoPtr("map_select", icon), true);
    bossTick->SetSprite(textures->GetSpriteInfoPtr("map_select", icon), true);
    if (isWaiting) {
      bossTick->SetOwnColour({0.02f, 0, 0.121f, 100});
      bossTick->visible = true;
    } else {
      bossTick->visible = false;
    }
  }
  if (!bossText) return;
  if (isWaiting) {
    bossText->SetText(systems->loc->GetText(0xbc9, 0));
    bossText->SetColour(CColour(0x60, 0x84, 0x1a, 0xff), 0);
  } else {
    bossText->SetText(systems->loc->GetText(0xbba, 0));
    bossText->SetColour(bosses->GetDefaultTextColour(type), 0);
  }
  float width = 55;
  bossText->SetWrap(width, true);
  SetScaleTo(bossText, 0.9f);
  bossText->Layout();
  double height = bossButton->GetScaledHeight() * 0.85;
  if (bossText->GetScaledHeight() > (float)height) {
    bossText->SetWrap(75, true);
    bossText->Layout();
    if (bossText->GetScaledWidth() > width) {
      SetScaleTo(bossText, width / (bossText->GetScaledWidth() + 15));
    }
  }
  if (bossGlow) bossGlow->visible = !isWaiting;
  if (bossButton) bossButton->SetDisabled(isWaiting);
}

void CTrackSelectionScreen::RefreshHunt(bool force) {
  bool on = !coop && !systems->profile->masteryOn && huntAvailable;
  for (int i = 0; i < scroller->GetCount(); i++) {
    CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
    if (item) {
      item->CreateCollectible();
      item->SetHunt(on && item->isHunt);
    }
  }
}

void CTrackSelectionScreen::RefreshPreferredMonkey(bool force) {
  SPreferredMonkeyInfo info = preferredMonkeys->GetInfo(preferredIndex, preferredId);
  if (info.IsActive()) {
    bool done = profile->IsPreferredMonkeyDone(info.id, info.index);
    if (!info.building.empty()) {
      SBuildingInfo *building = systems->buildings->GetInfo(info.building);
      if (building) StartUsingAsset(CAssetBag::TEXTURE, building->sheet);
    }
    for (unsigned i = 0; i < scroller->GetCount(); i++) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
      if (item->GetTrack() == info.track && !done)
        item->SetPreferredMonkey(&info);
      else
        item->SetPreferredMonkey(0);
    }
  }
}

void CTrackSelectionScreen::RefreshCrucible(bool force) {
  if (!crucibleOn) return;
  SCrucibleInfo info = crucible->GetInfo(crucibleIndex, crucibleId);
  if (info.IsActive()) {
    bool done = profile->IsCrucibleDone(info.id, info.index);
    for (unsigned i = 0; i < scroller->GetCount(); i++) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
      if (item->GetTrack() == info.track) {
        item->SetCrucible(&info, done);
        item->UpdateMarks();
      } else {
        item->SetCrucible(0, false);
        item->UpdateMarks();
      }
    }
  }
}

void CTrackSelectionScreen::RefreshMixNMatch(bool force) {
  if (!mixNMatchOn) return;
  SMixNMatchInfo info = mixNMatch->GetInfo(mixNMatchIndex, mixNMatchId);
  if (info.IsActive()) {
    bool done = profile->IsMixNMatchDone(info.id, info.index);
    int outdated = -1;
    for (unsigned i = 0; i < scroller->GetCount(); i++) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
      if (item->GetButton() == "MixNMatchEvent") {
        if (item->GetTrack() != info.track) {
          outdated = i;
        } else {
          item->SetMixNMatch(&info, done);
          item->UpdateMarks();
        }
      } else {
        item->SetMixNMatch(0, false);
        item->UpdateMarks();
      }
    }
    if (outdated >= 0) {
      CMapSelectItem *item = items[outdated];
      if (item->animation && item->animation->sheet && item->animation->sheet->state == 3) item->animation->sheet->Release();
      scroller->Remove(item);
      items.erase(items.begin() + outdated);
      delete item;
      CBTD5SpecialEvents::MixNMatchEvent *event = dynamic_cast<CBTD5SpecialEvents::MixNMatchEvent *>(
          CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kMixNMatch, CServerTime::Get()->Now()));
      if (systems->mixNMatch->FindRunning(event->id)) {
        AddMixNMatch(event);
        scroller->Insert(items[0], 0);
      }
    }
  }
}

void CTrackSelectionScreen::RefreshMonkeyTeam(bool force) {
  SMonkeyTeamInfo info = monkeyTeams->GetInfo(teamIndex, teamId);
  if (info.IsActive()) {
    bool done = profile->IsMonkeyTeamDone(info.id, info.index);
    for (unsigned i = 0; i < scroller->GetCount(); i++) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
      if (item->GetTrack() == info.track && !done)
        item->SetMonkeyTeam(&info);
      else
        item->SetMonkeyTeam(0);
    }
  }
}

// The time that is left of an event, name is a guess.
void CTrackSelectionScreen::ScrollToTarget(const float &dt) {
  float at = scroller->offset;
  float distance = scroller->GetItem(target)->offset;
  float to = at + (float)Clamp((double)(distance * -5.f * dt), -Abs(distance), Abs(distance));
  scroller->ScrollTo(to);
  scroller->snaps = false;
  scroller->Update(dt);
  scroller->snaps = true;
  if (scroller->middle == target) scrolling = false;
}

void CTrackSelectionScreen::OpenBloonvasion() {
  CSpecialEvents *events = CSpecialEvents::Get();
  unsigned long now = CServerTime::Get()->Now();
  if (events->IsRunning(CBTD5SpecialEvents::kBloonvasion, now)) {
    if (profile->masteryOn) SetMastery(false);
    Add(new CBloonvasionScreen(systems), 0, -1, 0);
    touch->Reset();
    bloonvasionOpen = true;
    int at = -1;
    for (unsigned i = 0; i < items.size(); i++) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
      if (item && item->GetButton() == "Bloonvasion") {
        at = i;
        break;
      }
    }
    if (at != -1 && scroller->middle != at) {
      target = at;
      scrolling = true;
      movingByItself = true;
    }
  }
}

template <class T> static void Delete(T *&p) {
  if (p) {
    delete p;
    p = 0;
  }
}
// The buttons of the events. One goes away when its event ends.
void CTrackSelectionScreen::UpdateEventButtons(const float &dt) {
  unsigned long now = CServerTime::Get()->Now();
  CSpecialEvents *events = CSpecialEvents::Get();
  bool hasCollectible = false;
  if (collectibleButton) {
    if (events->IsRunning(CBTD5SpecialEvents::kCollectible, now)) {
      collectibleButton->Update(dt);
      collectibleButton->UpdateTouches(dt);
      hasCollectible = true;
    } else {
      collectibleSprite = 0;
      collectibleButton->DeleteChildren();
      Delete(collectibleButton);
    }
  }
  bool hasBoss = false;
  if (bossButton) {
    if (events->IsRunning(CBTD5SpecialEvents::kBoss, now)) {
      bossButton->Update(dt);
      bossButton->UpdateTouches(dt);
      hasBoss = true;
    } else {
      bossGlow = 0;
      bossButton->DeleteChildren();
      Delete(bossButton);
    }
  }
  bool hasHunt = false;
  if (huntButton) {
    if (events->IsRunning(CBTD5SpecialEvents::kBloonHunt, now) && huntOn) {
      huntButton->UpdateAll(dt);
      huntButton->UpdateTouches(dt);
      hasHunt = true;
    } else {
      huntSprite = 0;
      huntButton->DeleteChildren();
      Delete(huntButton);
    }
  }
  bool hasPreferred = false;
  if (preferredButton) {
    if (preferredMonkeys->FindRunning("") && preferredMonkeyOn) {
      preferredButton->UpdateAll(dt);
      preferredButton->UpdateTouches(dt);
      hasPreferred = true;
    } else {
      preferredSprite = 0;
      preferredButton->DeleteChildren();
      Delete(preferredButton);
    }
  }
  bool hasTeam = false;
  if (teamButton) {
    if (monkeyTeams->FindRunning("") && monkeyTeamOn) {
      teamButton->UpdateAll(dt);
      teamButton->UpdateTouches(dt);
      hasTeam = true;
    } else {
      teamSprite = 0;
      teamButton->DeleteChildren();
      Delete(teamButton);
    }
  }
  bool hasCrucible = crucibleId != "" && crucibleIndex != -1;
  bool hasMixNMatch = mixNMatchId != "" && mixNMatchIndex != -1;
  hasTimers = hasCollectible || hasBoss || hasHunt || hasPreferred || hasTeam || hasCrucible || hasMixNMatch;
}

void CTrackSelectionScreen::vf18(const STimeStep &step) {
  homeButton->Update(step.seconds);
  homeButton->UpdateTouches(step.seconds);
  if (masteryButton) masteryButton->UpdateTouches(step.seconds);
  UpdateEventButtons(step.seconds);
  if (tokenBar) tokenBar->Update(step.seconds);
  if (tokenBar) tokenBar->UpdateTouches(step.seconds);
  if (moneyBar) moneyBar->Update(step.seconds);
  if (moneyBar) moneyBar->UpdateTouches(step.seconds);
  if (stats) stats->UpdateInput(step.seconds);
  if (touch->touches == 1) {
    if (stats->open) {
      SRect area = stats->GetArea();
      Vec2 at = touch->GetPosition(0, 1);
      if (touch->IsTouched(0, 2) && !area.Contains(at)) {
        stats->open = false;
        stats->SetOpen(false);
      }
      return;
    }
    if (previousButton) previousButton->UpdateTouches(step.seconds);
    if (nextButton) nextButton->UpdateTouches(step.seconds);
  }
  for (unsigned i = 0; i < items.size(); i++) {
    CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
    if (item) item->touched = false;
  }
  if (state != 3 && scroller) {
    scroller->UpdateInput(step.seconds);
    if (touch->IsTouched(0, 8) && scroller->middle == selected) {
      float seconds = touch->GetTime(0, 3) - touch->GetTime(0, 0);
      float moved = touch->GetPosition(0, 3).x - touch->GetPosition(0, 0).x;
      float speed = moved / seconds;
      if (speed >= 500) {
        if (scroller->middle > 0) {
          scrolling = true;
          target = scroller->middle - 1;
        }
      } else if (speed <= -500) {
        if (scroller->middle < scroller->GetCount() - 1) {
          scrolling = true;
          target = scroller->middle + 1;
        }
      }
    }
    if (scroller->dragging)
      scrolling = false;
    else
      selected = scroller->middle;
  }
  lastStep = step;
  if (previousButton && touch->IsKey(0x105, 8)) {
    SButtonEvent event;
    OnButton(previousButton, event);
  }
  if (nextButton && touch->IsKey(0x106, 8)) {
    SButtonEvent event;
    OnButton(nextButton, event);
  }
  if (touch->IsKey(0x109, 8) || touch->IsKey(0x10b, 8)) OnTap(scroller, selected);
}

static void Enable(CSpriteButton *&button, bool on) {
  if (!button->IsDisabled() && !on) {
    button->SetDisabled(true);
    button->SetAlpha((unsigned char)125, 4);
  } else if (button->IsDisabled() && on) {
    button->SetDisabled(false);
    button->SetAlpha((unsigned char)255, 4);
  }
}
void CTrackSelectionScreen::UpdateFixedStep(const float &dt) {
  CBaseScreen::UpdateFixedStep(dt);
  if (masteryHolder) masteryHolder->UpdateAll(dt);
  scroller->SetEnabled(!scrolling && !movingByItself);
  if (previousButton) previousButton->Update(dt);
  if (nextButton) nextButton->Update(dt);
  ShowPopups();
  for (size_t i = 0; i < unlocked.size(); i++) {
    if (unlocked[i] != 0 && !GetScreenCount()) {
      unlocked.pop_back();
      for (unsigned j = 0; j < items.size(); j++) {
        CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(j));
        if (item->GetTrack() == startTrack) {
          item->StartUnlock();
          unknown770 = j;
          break;
        }
      }
    }
  }
  if (unknown764 && unknown770 == scroller->middle) {
    for (unsigned i = 0; i < items.size(); i++) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
      if (item->GetTrack() == startTrack && item->IsUnlocking() && unknown780) {
        unknown764 = false;
        unknown780 = false;
      }
    }
  }
  if (rear) rear->Update(dt);
  if (cogs) cogs->Update(dt);
  if (front) front->Update(dt);
  if (stats) stats->Update(dt);
  if (scroller) {
    if (scrolling)
      ScrollToTarget(dt);
    else
      scroller->Update(dt);
    float moved = scroller->pixels - lastPixels;
    float seconds = dt;
    lastPixels = scroller->pixels;
    if (cogs) {
      for (unsigned i = 0; i < cogs->sprites.size(); i++) {
        if (cogs->sprites[i]->kind == 2) {
          CSpriteTimeline *timeline = dynamic_cast<CCompoundSprite *>(cogs->sprites[i])->timeline;
          timeline->SetTime(1 - fmodf(scroller->offset, 1), false);
        }
      }
    }
    for (unsigned i = 0; i < items.size(); i++)
      dynamic_cast<CMapSelectItem *>(scroller->GetItem(i))->Rock(seconds * (moved * 0.25f) * 100);
  }
  sinceMove += dt;
  for (size_t i = 0; i < items.size(); i++) {
    CMapSelectItem *item = items[i];
    if (item->isShown) {
      if ((!scrolling && !scroller->animating) || sinceMove > 0.5f) {
        if (item->animation && item->animation->sheet && (item->animation->sheet->state == 0 || item->animation->sheet->state == 5))
          STextureSheet::Load(item->animation->sheet->name);
        if (i == (unsigned)scroller->middle && items[i]->IsNew() && IsUnlocked(items[i]->GetInfo())) {
          items[i]->PlayUnlock();
          std::string id = items[i]->GetTrack() + (coop ? "_coop" : "");
          profile->SetViewedScreenHelp(id + "_fade", true);
          profile->SaveTo(files, true, true);
        }
      }
    } else if (item->animation && item->animation->sheet && item->animation->sheet->state == 3 && item->animation->sheet->users != 1) {
      STextureSheet::Unload(item->animation->sheet->name);
    }
  }
  if (!screens->FindBelow("GameModeScreen") && !screens->FindBelow("GameModeAddonScreen")) {
    homeButton->visible = true;
    if (packName->IsHidden() && !movingByItself) {
      packName->Show();
      if (iconHolder) {
        CMapSelectItem *item = items[scroller->middle];
        if (item->GetIcon()) {
          leftHolder->Show();
          rightHolder->Show();
          leftIcon->SetSprite(item->GetIcon(), true);
          rightIcon->SetSprite(item->GetIcon(), true);
        }
      }
    }
    for (size_t i = 0; i < items.size(); i++) {
      float low = items[i]->touched ? 0.2f : 0;
      items[i]->darkness = Clampf(items[i]->darkness + -3 * dt, low, 1);
    }
  } else {
    float darkness = items[scroller->middle]->darkness + 3 * dt;
    darkness = Clampf(darkness, 0, 1);
    items[scroller->middle]->darkness = darkness;
    CBaseScreen *mode = screens->FindWithSelf("GameModeScreen");
    CBaseScreen *addon = screens->FindWithSelf("GameModeAddonScreen");
    if (mode) {
      if (mode->state == 2) homeButton->visible = false;
    } else if (addon) {
      if (addon->state == 2) homeButton->visible = false;
    } else {
      homeButton->visible = true;
    }
  }
  packName->Update(dt);
  if (iconHolder) iconHolder->UpdateAll(dt);
  if (glow) {
    glow->Update(dt);
    CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(scroller->middle));
    float away = Abs(item->GetScroller()->GetTotalPosition().x - item->GetTotalPosition().x);
    float part = Clamp((double)(away / 60), 0.0, 1.0);
    glow->SetAlpha(Lerp(1, 0, part), 4);
    if (item->unlocking) {
      glow->SetPosition(item->glowPoint->GetScreenPosition());
      glow->visible = true;
    } else {
      glow->visible = false;
    }
    if (packName->IsShown() && item->unlocking) {
      if (!packName->IsFading()) packName->FadeIn();
    } else if (packName->IsFading()) {
      packName->Stop();
      packName->FadeOut();
    }
  }
  bool mouse = touch->HasMouse();
  int count = scroller->GetCount();
  if (previousButton) {
    previousButton->visible = mouse;
    Enable(previousButton, scroller->middle != 0 && mouse);
  }
  if (nextButton) {
    nextButton->visible = mouse;
    Enable(nextButton, scroller->middle != count - 1 && mouse);
  }
  if (card) {
    card->Update(dt);
    if (card->IsOver()) unknown780 = true;
  }
  AnimateButtons(dt);
  sinceTimers += dt;
  if (hasTimers && sinceTimers >= timersEvery) {
    UpdateTimers();
    if (collectibleOn) RefreshCollectibles(false);
    if (huntOn) RefreshHunt(false);
    if (crucibleOn) RefreshCrucible(false);
    if (mixNMatchOn) RefreshMixNMatch(false);
    RefreshBossButton(false);
    sinceTimers = 0;
  }
  if (!bossOpen) bosses->Update(dt);
  if (!bloonvasionOpen) bloonvasion->Update(dt);
  crucible->Update(dt);
  mixNMatch->Update(dt);
  preferredMonkeys->Update(dt);
  monkeyTeams->Update(dt);
  SPreferredMonkeyInfo preferred = preferredMonkeys->GetPreferredMonkeyInfo(0, "");
  if (preferred.IsActive() && (preferred.id != preferredId || preferred.index != preferredIndex)) {
    preferredId = preferred.id;
    preferredIndex = preferred.index;
    RefreshPreferredMonkey(false);
  }
  SCrucibleInfo crucibleInfo = crucible->GetRunning(0, "");
  if (crucibleInfo.IsActive() && (crucibleInfo.id != crucibleId || crucibleInfo.index != crucibleIndex)) {
    crucibleId = crucibleInfo.id;
    crucibleIndex = crucibleInfo.index;
    hasTimers = true;
    sinceTimers = timersEvery + 10;
    RefreshCrucible(false);
  }
  SMixNMatchInfo mix = mixNMatch->GetRunning(0, "");
  if (mix.IsActive() && (mix.id != mixNMatchId || mix.index != mixNMatchIndex)) {
    mixNMatchId = mix.id;
    mixNMatchIndex = mix.index;
    hasTimers = true;
    sinceTimers = timersEvery + 10;
    RefreshMixNMatch(false);
  }
  SMonkeyTeamInfo team = monkeyTeams->GetMonkeyTeamInfo(0, "");
  if (team.IsActive() && (team.id != teamId || team.index != teamIndex)) {
    teamId = team.id;
    teamIndex = team.index;
    RefreshMonkeyTeam(false);
  }
}

// One pop-up at a time: the mastery mode, the event with collectibles, then the event maps that were unlocked.
void CTrackSelectionScreen::ShowPopups() {
  if ((unknown774 && unknown775) || screenCount) return;
  bool show = !unknown774 && !IsCoop();
  if (show) {
    unknown774 = true;
    int before = profile->masteryPacks;
    if (systems->mastery->Update()) {
      SMasteryUnlockData data(profile->masteryPacks, before);
      Add(GetScreenForParadigm("MasteryUnlockPopupScreen", CScreen::Instance()->device, systems), &data, -1, 0);
    }
    int packs = profile->masteryPacks;
    if (masteryButton) masteryButton->SetLocked(1, packs == 0);
    if (padlock) padlock->visible = packs == 0;
    return;
  }
  CBTD5SpecialEvents::CollectibleEvent *event = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kCollectible, CServerTime::Get()->Now()));
  if (event && event->id != profile->GetCollectEvent()) {
    profile->ResetCollected();
    profile->collectEvent = event->id;
    profile->SaveTo(files, true, true);
    SInfoBoxPopUpData data;
    data.title = loc->GetText(event->title, 0);
    data.text = loc->GetText(event->intro, 0);
    data.unknownc0 = 0;
    data.textAt = Vec2(0, -35);
    CSprite *sprite = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr(event->introSheet, event->introTexture), false);
    sprite->SetPosition(Vec2(0, 128));
    sprite->SetAnchor(0, 4);
    data.picture = sprite;
    data.sheets.push_back(event->introSheet);
    Add(GetScreenForParadigm("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
    return;
  }
  unknown775 = true;
  std::vector<SMapUnlock> maps;
  for (unsigned i = 0; i < items.size(); i++) {
    CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
    if (IsUnlocked(item->GetInfo())) {
      if (item->GetPack() > 0 && !profile->HasViewedMapUnlock(item->GetTrack()) && !coop) {
        profile->SetViewedMapUnlock(item->GetTrack(), true);
        SMapUnlock map;
        map.map = item->GetTrack();
        maps.push_back(map);
      }
    }
  }
  if (!maps.empty()) {
    profile->SaveTo(files, true, true);
    SMapUnlockBundleData data;
    data.maps = maps;
    Add(GetScreenForParadigm("MapUnlockPopupScreen", CScreen::Instance()->device, systems), &data, -1, 0);
  }
}

// Moves what stands on the events' buttons.
void CTrackSelectionScreen::AnimateButtons(const float &dt) {
  if (collectibleSprite) collectibleSprite->Update(dt);
  if (sequencer->IsMoving(transition2f8) && collectible5c0) {
    float scale = sequencer->Value(transition2f8);
    collectible5c0->SetScale(scale, scale);
  }
  if (transition5e8 != -1 && collectibleSprite) {
    if (sequencer->IsPaused(transition5e8)) {
      if (collectibleSprite->visible) {
        CBTD5SpecialEvents::CollectibleEvent *event = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(
            CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kCollectible, CServerTime::Get()->Now()));
        if (event && !profile->HasCollected(event->rewardLevels)) {
          sequencer->Restart(transition5e8);
          sequencer->Resume(transition5e8);
          sequencer->Update(transition5e8, 1);
        }
      }
    } else {
      float alpha = sequencer->Value(transition5e8);
      collectibleSprite->SetTint({1, 1, 1, alpha});
      if (sequencer->IsOver(transition5e8)) {
        sequencer->Pause(transition5e8);
        collectibleSprite->visible = false;
      }
    }
  }
  if (unknown2e8) {
    if (GetScreenCount()) {
      sequencer->Pause(transition2ec);
      sequencer->Pause(transition2f4);
      sequencer->Pause(transition2f0);
    } else if (sequencer->IsDone(transition2ec)) {
      unknown2e8 = 0;
      collectible5d0->visible = false;
      sequencer->Resume(transition2f8);
      if (collectibleSprite) {
        collectibleSprite->visible = true;
        CBTD5SpecialEvents::CollectibleEvent *event = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(
            CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kCollectible, CServerTime::Get()->Now()));
        if (event && profile->HasCollected(event->rewardLevels)) {
          collectibleSprite->SetTint({1, 1, 1, 1});
        } else {
          sequencer->Restart(transition5e8);
          sequencer->Resume(transition5e8);
          collectibleSprite->SetTint({1, 1, 1, 0});
        }
      }
    } else if (sequencer->IsMoving(transition2ec)) {
      if (collectible5d8) collectible5d8->Update(dt);
      float part = sequencer->Value(transition2ec);
      Vec2 at = path.At(part);
      collectible5d0->SetPosition(at);
      float alpha = sequencer->Value(transition2f4);
      collectible5d8->SetAlpha(alpha, 4);
      float scale = sequencer->Value(transition2f0);
      collectible5e0->SetScale(scale, scale);
    } else {
      sequencer->Resume(transition2ec);
      sequencer->Resume(transition2f4);
      sequencer->Resume(transition2f0);
      collectible5d0->visible = true;
    }
  }
  if (bossGlow) bossGlow->Update(dt);
  if (huntSprite) huntSprite->Update(dt);
  if (transition660 != -1 && transition65c != -1) {
    if (sequencer->IsMoving(transition660)) {
      float scale = sequencer->Value(transition660);
      bossIcon->SetScale(scale, scale);
      bossTick->SetScale(scale, scale);
      bossGlow->SetScale(scale * 0.65, scale * 0.65);
      bossText->SetScale(scale, scale);
    } else {
      if (sequencer->IsMoving(transition65c)) {
        float scale = sequencer->Value(transition65c);
        bossIcon->SetScale(scale, scale);
        bossTick->SetScale(scale, scale);
        bossGlow->SetScale(scale * 0.65, scale * 0.65);
        bossText->SetScale(scale, scale);
      }
      if (sequencer->IsDone(transition65c)) {
        RefreshBossButton(true);
        sequencer->Resume(transition660);
      }
    }
  }
  if (unknown31c) {
    if (sequencer->IsMoving(transition6a0)) {
      float scale = sequencer->Value(transition6a0);
      hunt680->SetScale(scale, scale);
      hunt688->SetScale(scale, scale);
    } else if (sequencer->IsDone(transition6a0)) {
      unknown31c = false;
    } else {
      sequencer->Resume(transition6a0);
      hunt678->visible = true;
    }
  }
  if (unknown31d && !GetScreenCount()) {
    unknown31d = false;
    if (profile->GetBloonvasionId() == bloonvasion->GetRunningId()) OpenBloonvasion();
  }
}

#define STOP(t) if (t != -1) sequencer->DeleteTransition(t)
void CTrackSelectionScreen::Uninit() {
  CBaseScreen::Uninit();
  if (card) {
    card->Finish();
    Delete(card);
  }
  for (size_t i = 0; i < items.size(); i++) {
    CSprite *animation = items[i]->animation;
    if (animation && animation->sheet) {
      animation->sheet->Release();
      STextureSheet::Unload(animation->sheet->name);
    }
  }
  if (iconHolder) {
    iconHolder->DeleteChildren();
    delete iconHolder;
    iconHolder = 0;
  }
  leftIcon = rightIcon = 0;
  leftHolder = rightHolder = 0;
  Delete(packName);
  Delete(stats);
  Delete(rear);
  Delete(front);
  Delete(cogs);
  Delete(scroller);
  Delete(bestRound);
  Delete(bestDifficulty);
  Delete(unknown3b0);
  Delete(moneyBar);
  Delete(tokenBar);
  homeButton->DeleteChildren();
  Delete(homeButton);
  if (masteryHolder) {
    masteryHolder->DeleteChildren();
    delete masteryHolder;
    masteryHolder = 0;
    masteryButton = 0;
  }
  Delete(previousButton);
  Delete(nextButton);
  STOP(transition2ec);
  STOP(transition2f4);
  STOP(transition2f0);
  STOP(transition2f8);
  STOP(transition5e8);
  STOP(transition5f0);
  STOP(transition5ec);
  if (collectibleButton) {
    collectibleSprite = 0;
    collectibleButton->DeleteChildren();
    delete collectibleButton;
    collectibleButton = 0;
  }
  STOP(transition658);
  STOP(transition660);
  STOP(transition65c);
  if (bossButton) {
    bossGlow = 0;
    bossButton->DeleteChildren();
    delete bossButton;
    bossButton = 0;
  }
  if (huntButton) {
    huntSprite = 0;
    huntButton->DeleteChildren();
    delete huntButton;
    huntButton = 0;
  }
  STOP(transition6a0);
}

void CTrackSelectionScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  const std::string &name = button->name;
  bool mastery = profile->masteryOn;
  if (previousButton == button || nextButton == button) {
    if (stats->open) return;
    if (lastRefresh.unknown8 + 0.15f <= lastStep.unknown8) {
      int from = scroller->middle;
      if (scrolling) from = target;
      from += previousButton == button ? -1 : 1;
      int count = scroller->GetCount();
      lastRefresh = lastStep;
      from = std::max(from, 0);
      target = from < count ? from : count - 1;
      scrolling = true;
    }
  }
  if (name == "Home") {
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "Back") {
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "Special") {
  } else if (name == "Prev") {
    if (scroller->middle != 0 && !scrolling) {
      scrolling = true;
      target = scroller->middle - 1;
    }
  } else if (name == "Next") {
    if (scroller->middle != scroller->GetCount() - 1 && !scrolling) {
      scrolling = true;
      target = scroller->middle + 1;
    }
  } else if (name == "MonkeyMoney" && systems->platform->hasShop) {
    ShowNotEnoughMoney(this, this, 0, true);
  } else if (name == "Tokens" && systems->platform->hasShop) {
    ShowNotEnoughTokens(this, this, 0);
  } else if (name == "MasteryToggle" && !coop) {
    if (profile->masteryPacks) {
      if (masteryButton && lightOn) {
        SetMastery(!profile->masteryOn);
        touch->Reset();
      }
    } else {
      CSprite *sprite = new CSprite(Vec2(0, -80), textures->GetSpriteInfoPtr("shared_sheet", "mastery_badge"), false);
      SInfoBoxPopUpData data;
      data.titleId = 2870;
      data.textId = 2871;
      data.picture = sprite;
      Add(GetScreenForParadigm("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
      touch->Reset();
    }
  } else if (name == "CollectibleEvent") {
    CSpecialEvents *events = CSpecialEvents::Get();
    unsigned long now = CServerTime::Get()->Now();
    if (events->IsRunning(CBTD5SpecialEvents::kCollectible, now)) {
      if (mastery) SetMastery(false);
      ScriptedScreenData data;
      data.script = "Assets/Scripts/collectionEvent_popup.lua";
      Add(new ScriptedScreen(systems), &data, -1, 0);
      touch->Reset();
      int at = -1;
      for (unsigned i = 0; i < items.size(); i++) {
        CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
        if (profile->GivesCollectibles(item->GetTrack())) {
          at = i;
          break;
        }
      }
      if (at != -1 && scroller->middle != at) {
        target = at;
        scrolling = true;
        movingByItself = true;
      }
    }
  } else if (name == "BloonvasionEvent") {
    OpenBloonvasion();
  } else if (name == "TheCrucibleEvent") {
    SCrucibleInfo info = crucible->GetInfo(crucibleIndex, crucibleId);
    if (info.IsActive() && CServerTime::Get()->Now() < info.end) {
      if (profile->IsCrucibleDone(crucibleId, crucibleIndex)) {
        SAlertScreenData data;
        data.title = systems->loc->GetText(0xca2, 0);
        data.text = systems->loc->GetText(0xca3, 0);
        screens->Add(GetScreenForParadigm("AlertScreen", CScreen::Instance()->device, systems), &data, -2, 0);
      } else {
        if (mastery) SetMastery(false);
        for (unsigned i = 0; i < items.size(); i++) {
          CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
          if (item->GetTrack() == info.track) {
            STransitionScreenData data;
            data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
            data.data = crucible->BuildGamePacket(crucibleIndex);
            data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
            screens->Add(new CTransitionScreen(systems), &data, -1, 0);
            break;
          }
        }
      }
    }
  } else if (name == "MixNMatchEvent") {
    SMixNMatchInfo info = mixNMatch->GetInfo(mixNMatchIndex, mixNMatchId);
    if (info.IsActive() && CServerTime::Get()->Now() < info.end) {
      if (profile->IsMixNMatchDone(mixNMatchId, mixNMatchIndex)) {
        SAlertScreenData data;
        data.title = systems->loc->GetText(0xca2, 0);
        data.text = systems->loc->GetText(0xca9, 0);
        if (info.unknown18)
          data.text = systems->loc->GetText(0xcaf, 0);
        else if (info.unknown19)
          data.text = systems->loc->GetText(0xcb5, 0);
        screens->Add(GetScreenForParadigm("AlertScreen", CScreen::Instance()->device, systems), &data, -2, 0);
      } else {
        if (mastery) SetMastery(false);
        for (unsigned i = 0; i < items.size(); i++) {
          CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
          if (item->GetTrack() == info.track) {
            if (!item->isLocked) {
              STransitionScreenData data;
              data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
              data.data = mixNMatch->BuildGamePacket(mixNMatchIndex, info.track);
              data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
              screens->Add(new CTransitionScreen(systems), &data, -1, 0);
            }
            break;
          }
        }
      }
    }
  } else if (name == "BossEvent") {
    CBTD5SpecialEvents::BossEvent *boss = bosses->GetEvent();
    if (boss) {
      SBossFightPopUpData *data = new SBossFightPopUpData(boss->id, false);
      CBaseScreen *screen = GetScreenForParadigm("BossFightPopUp", CScreen::Instance()->device, systems);
      if (screen) {
        bossOpen = true;
        Add(screen, data, -1, 0);
      }
    }
  } else if (name == "BloonHuntEvent") {
    CSpecialEvents *events = CSpecialEvents::Get();
    unsigned long now = CServerTime::Get()->Now();
    if (events->IsRunning(CBTD5SpecialEvents::kBloonHunt, now) && huntAvailable) {
      if (mastery) SetMastery(false);
      int at = -1;
      for (unsigned i = 0; i < items.size(); i++) {
        CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
        if (profile->HasHunt(item->GetTrack())) {
          at = i;
          break;
        }
      }
      if (at != -1 && scroller->middle != at) {
        target = at;
        scrolling = true;
        movingByItself = true;
      }
    }
  } else if (name == "PreferredMonkeyEvent") {
    SPreferredMonkeyInfo info = preferredMonkeys->GetInfo(preferredIndex, preferredId);
    if (info.IsActive()) {
      bool showInfo = profile->IsPreferredMonkeyDone(preferredId, preferredIndex);
      if (!showInfo) {
        if (mastery) SetMastery(false);
        for (unsigned i = 0; i < items.size(); i++) {
          CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
          if (item->GetTrack() == info.track) {
            int at = i;
            bool isThere = scroller->middle == at;
            if (at != -1 && !isThere) {
              target = at;
              scrolling = true;
              movingByItself = true;
            } else if (at != -1 || isThere) {
              showInfo = true;
            }
            break;
          }
        }
      }
      if (showInfo) {
        CBTD5SpecialEvents::PreferredMonkeyEvent *event = preferredMonkeys->FindRunning(info.id);
        SInfoBoxPopUpData data = GetEventInfo(systems, event);
        Add(GetScreenForParadigm("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
      }
    }
  } else if (name == "MonkeyTeamEvent") {
    SMonkeyTeamInfo info = monkeyTeams->GetInfo(teamIndex, teamId);
    if (info.IsActive()) {
      bool showInfo = profile->IsMonkeyTeamDone(teamId, teamIndex);
      if (!showInfo) {
        if (mastery) SetMastery(false);
        for (unsigned i = 0; i < items.size(); i++) {
          CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
          if (item->GetTrack() == info.track) {
            int at = i;
            bool isThere = scroller->middle == at;
            if (at != -1 && !isThere) {
              target = at;
              scrolling = true;
              movingByItself = true;
            } else if (at != -1 || isThere) {
              showInfo = true;
            }
            break;
          }
        }
      }
      if (showInfo) {
        CBTD5SpecialEvents::MonkeyTeamEvent *event = monkeyTeams->FindRunning(info.id);
        SInfoBoxPopUpData data = GetEventInfo(systems, event);
        Add(GetScreenForParadigm("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
      }
    }
  }
}

void CTrackSelectionScreen::SetMastery(bool on) {
  if (on) {
    masteryButton->SetColour(CColour(255, 255, 255, 255), 4);
    lightOn->visible = true;
  } else {
    masteryButton->SetColour(CColour::kGrey, 4);
    lightOn->visible = false;
  }
  profile->masteryOn = on;
  RefreshItems(on);
}

void CTrackSelectionScreen::RefreshItems(bool mastery) {
  memset(&counts, 0, sizeof(counts));
  for (unsigned i = 0; i < items.size(); i++) {
    CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
    item->SetMastery(mastery);
    bool isBloonvasion = !item->GetBloonvasionId().empty();
    bool isCrucible = !item->GetCrucibleId().empty();
    bool isMixNMatch = !item->GetMixNMatchId().empty();
    item->medalBar->visible = !(isBloonvasion || isCrucible) && !isMixNMatch && mastery;
    std::string track = item->GetTrack();
    if (coop)
      track = GetCoopTrackName(track);
    else if (systems->profile->masteryOn)
      track = GetMasteryTrackName(track);
    bool showsCollectible = !coop && !systems->profile->masteryOn;
    if (item->isCollectible) item->SetCollectible(showsCollectible);
    bool showsHunt = !coop && !systems->profile->masteryOn;
    if (item->isHunt) item->SetHunt(showsHunt && !unknown31c);
    CPlayerProfile::Medals *medals = profile->GetTrack(track);
    bool playable = isBloonvasion || isCrucible || isMixNMatch || IsPlayable(item->GetInfo(), mastery);
    bool impoppable = false, hard = false, medium = false, easy = false, unknown1c = false, unknown1d = false;
    if (medals) {
      impoppable = medals->impoppable;
      hard = medals->hard;
      medium = medals->medium;
      easy = medals->easy;
      unknown1c = medals->unknown1c;
      unknown1d = medals->unknown1d;
    }
    counts.maps++;
    unsigned pack = item->GetPack();
    if (pack < 5) {
      counts.mapsInPack[pack]++;
      counts.played[pack] += impoppable || hard || medium || easy;
      counts.impoppable[pack] += impoppable;
      counts.hard[pack] += hard;
      counts.medium[pack] += medium;
      counts.easy[pack] += easy;
      counts.unknown1c[pack] += unknown1c;
      counts.unknown1d[pack] += unknown1d;
    }
    if (medals) {
      if (medals->impoppable) item->AddMedal(32);
      if (medals->hard) item->AddMedal(8);
      if (medals->medium) item->AddMedal(4);
      if (medals->easy) item->AddMedal(1);
      if (medals->unknown1c) item->AddMedal(16);
      if (medals->unknown1d) item->AddMedal(64);
    }
    item->SetLocked(systems, !playable, item->GetInfoRef().isLocked);
    if (!playable) {
      std::string text = GetTrackUnlockText(item->GetInfoRef().pack, item->GetInfoRef().index, item->GetInfoRef().requirement,
                                            item->GetInfoRef().isLocked);
      item->SetUnlockText(text);
    }
  }
  CStatsPanel::SPercents percents;
  for (int i = 0; i < 5; i++) percents.packs[i] = counts.GetPercent(i);
  stats->SetPercents(percents);
  stats->SetMastery(mastery);
  RefreshHunt(false);
}

bool CTrackSelectionScreen::IsPlayable(STrackInfo info, bool mastery) {
  if (IsUnlocked(info.track, info.pack, info.index, info.requirement, info.towers, info.rank)) return true;
  if (!mastery) {
    if (profile->GivesCollectibles(info.track)) return true;
    if (profile->HasHunt(info.track) && profile->nextHunt <= (long)(serverClock.time / 1000)) return true;
  }
  return false;
}

std::string CTrackSelectionScreen::GetTrackUnlockText(int32 pack, int32 index, int32 requirement, bool unlocked) {
  std::string text;
  if (unlocked) return "";
  if (!coop && systems->profile->masteryOn && pack >= 0 && index >= 0) {
    std::string key = StringHelper::Format("LOC_TRACK_UNLOCKMASTERY_%d", pack + 1);
    return systems->loc->GetText(key, 0);
  }
  switch (pack) {
  case 1: {
    int left = requirement - counts.played[0];
    if (left > 1) {
      text = systems->loc->GetText(1244, 0);
    } else {
      text = systems->loc->GetText(1243, 0);
    }
    return StringHelper::Format(text, left);
  }
  case 2: {
    int left = requirement - counts.played[1];
    if (left > 1) {
      text = systems->loc->GetText(1246, 0);
    } else {
      text = systems->loc->GetText(1245, 0);
    }
    return StringHelper::Format(text, left);
  }
  case 3:
    text = systems->loc->GetText(1247, 0);
    return StringHelper::Format(text, ranks[3][index]);
  case 4:
    text = systems->loc->GetText(1248, 0);
    return StringHelper::Format(text, ranks[4][index]);
  }
  NKAssertReporter::Instance()->Report(MENU_FILE, __PRETTY_FUNCTION__, 3280, "Found no unlock text for pack: %d, index: %d", pack, index);
  return "";
}

void CTrackSelectionScreen::vf10() {
  CBloonsBaseScreen::vf10();
  if (screenCount) return;
  if (screens->FindBelow("AlertScreen")) return;
  if (screens->FindBelow("GameModeScreen")) return;
  if (screens->FindBelow("LoadingScreen")) return;
  if (stats->open) {
    stats->open = false;
    stats->SetOpen(false);
    return;
  }
  SButtonEvent event;
  OnButton(homeButton, event);
}

bool CTrackSelectionScreen::IsUnlocked(std::string track, int pack, int index, int requirement, const std::vector<std::string> &towers,
                                       const unsigned &rank) {
  if (!coop && systems->profile->masteryOn) return pack < profile->masteryPacks;
  for (unsigned i = 0; i < towers.size(); i++) {
    unsigned long tower = systems->towerFactory->names.Find(0, towers[i]);
    if (!profile->HasSeenTower(tower)) return false;
  }
  switch (pack) {
  case 3:
    if ((unsigned)profile->rank < rank) return false;
    break;
  case 4:
    if ((unsigned)profile->rank < rank) return false;
    break;
  case 1:
    if (counts.played[0] < requirement) return false;
    break;
  case 2:
    if (counts.played[1] < requirement) return false;
    break;
  }
  return true;
}

// Numbers of texts.
extern const int kPackNames[];                     // 0x24c5c4
extern const int kLastDifficulty;                  // 0x24c590, 5
extern const int kDifficultyNames[];               // 0x24c594
void CTrackSelectionScreen::ShowPack(const std::string &name, int pack, Vec3 colour) {
  if (!name.empty()) {
    packName->SetName(name);
  } else {
    std::string text = systems->loc->GetText(kPackNames[pack], 0);
    packName->SetName(text);
  }
  packName->SetScale(1, 1);
  packName->SetColour(CColour(colour.x, colour.y, colour.z, 255), 0);
  packName->Layout();
  float scale = 1;
  int width = items[0]->animation->GetScaledWidth() + 20;
  float full = packName->GetScaledWidth();
  CBuildingName *sign = packName;
  if (full > width) scale = width / sign->GetScaledWidth();
  sign->SetScale(scale, scale);
}

void CTrackSelectionScreen::OnMiddle(CDynamicScroller *list, int i) {
  sinceMove = 0;
  if (i < 0 || !scroller) return;
  if (mapNameFont) {
    CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
    Vec3 colour = item->GetColour();
    int pack = item->GetPack();
    if (masteryHolder) {
      if (pack < 0) {
        masteryHolder->Hide();
        masteryButton->SetDisabled(true);
      } else {
        masteryHolder->Show();
        masteryButton->SetDisabled(false);
      }
    }
    if (movingByItself) {
      if (target == scroller->middle) movingByItself = false;
    }
    if (!movingByItself) {
      CMapSelectItem *before = dynamic_cast<CMapSelectItem *>(scroller->GetItem(scroller->middleBefore));
      if (before->IsUnlockingNow()) before->unlocking = false;
    }
    if (shownPack != pack && !movingByItself) {
      ShowPack(item->info.packName, pack, colour);
      packName->Show();
      shownPack = pack;
      if (iconHolder) {
        if (item->GetIcon()) {
          leftHolder->Show();
          rightHolder->Show();
          leftIcon->SetSprite(item->GetIcon(), true);
          rightIcon->SetSprite(item->GetIcon(), true);
          float left = -packName->half.x * packName->scale.x;
          leftHolder->SetX(left - leftIcon->GetHalfScaledWidth() - 4);
          rightHolder->SetX(packName->GetHalfScaledWidth() + rightIcon->GetHalfScaledWidth() + 4);
        } else {
          leftHolder->Hide();
          rightHolder->Hide();
        }
      }
    }
    CPlayerProfile::Medals *medals = profile->GetTrack(item->GetTrack());
    if (medals) {
      std::string round = StringHelper::Format(systems->loc->GetText(0x1ec, 0), medals->round);
      unsigned text = kDifficultyNames[Clamp(medals->difficulty, 0, kLastDifficulty)];
      std::string name = systems->loc->GetText(text, 0);
      bestRound->SetPosition(Vec2(0, 0));
      bestRound->SetText(round);
      bestDifficulty->SetPosition(Vec2(0, 0));
      bestDifficulty->SetText(name);
      bestRound->visible = true;
      bestRound->SetColour(CColour::kText, 0);
      bestDifficulty->visible = true;
      bestDifficulty->SetColour(CColour::kText, 0);
    } else {
      bestRound->visible = false;
      bestDifficulty->visible = false;
    }
  }
  CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
}

void CTrackSelectionScreen::OnTap(CDynamicScroller *list, int i) {
  if (i < 0 || scrolling || !scroller || scroller->middle != i || scroller->animating) return;
  if (stats->open) {
    stats->open = false;
    stats->SetOpen(false);
    return;
  }
  if (waiting) return;
  CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
  if (!IsPlayable(item->GetInfo(), !coop && systems->profile->masteryOn) && !systems->profile->allUnlocked) {
    item->OnLockedTap();
    return;
  }
  if (!item->GetButton().empty()) {
    CBaseButton button(touch, item->GetButton(), false);
    OnButton(&button, SButtonEvent());
    return;
  }
  if (leftHolder) leftHolder->Hide();
  if (rightHolder) rightHolder->Hide();
  packName->Hide();
  SGameModeScreenPacket packet;
  packet.track = item->GetTrack();
  packet.extreme = item->GetPack() == 4;
  packet.coop = coop;
  packet.mastery = !coop && systems->profile->masteryOn;
  packet.masteryLevel = item->GetPack() + 1;
  SPreferredMonkeyInfo preferred = preferredMonkeys->GetInfo(preferredIndex, preferredId);
  if (preferred.IsActive() && !profile->IsPreferredMonkeyDone(preferred.id, preferred.index) && item->GetTrack() == preferred.track) {
    packet.preferredMonkey.id = preferred.id;
    packet.preferredMonkey.cycle = preferred.index;
  }
  SMonkeyTeamInfo team = monkeyTeams->GetInfo(teamIndex, teamId);
  if (team.IsActive() && !profile->IsMonkeyTeamDone(team.id, team.index) && item->GetTrack() == team.track) {
    packet.monkeyTeam.id = team.id;
    packet.monkeyTeam.cycle = team.index;
  }
  screens->Add(GetScreenForParadigm("GameModeScreen", CScreen::Instance()->device, systems), &packet, 5, 0);
}

void CTrackSelectionScreen::OnTouch(CDynamicScroller *list, int i) {
  if (scroller->middle != i) return;
  CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
  if (item) item->touched = true;
}

void CTrackSelectionScreen::ScrollToPack(int pack) {
  CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(scroller->middle));
  if (item->GetPack() == pack && item->GetIndex() == 0) return;
  for (size_t i = 0; i < items.size(); i++) {
    if (items[i]->info.pack == pack) {
      target = i;
      scrolling = true;
      movingByItself = true;
      if (item->GetPack() != pack) {
        packName->Hide();
        if (leftHolder) leftHolder->Hide();
        if (rightHolder) rightHolder->Hide();
      }
      return;
    }
  }
}

void CTrackSelectionScreen::On(CMonkeyMoneyUpdated *event) {
  if (GetShared178() && moneyBar) {
    moneyBar->SetText("$" + FormatNumber(profile->monkeyMoney, loc->GetText(2, 0)));
  }
}
void CTrackSelectionScreen::On(CTokensUpdated *event) {
  if (GetShared178() && tokenBar) tokenBar->SetText(StringHelper::Format("%llu", profile->tokens).c_str());
}
void CTrackSelectionScreen::On(CBossUpdatedEvent *event, bool *stop) { sequencer->Resume(transition65c); }
void CTrackSelectionScreen::On(CollectibleRewardIndexUpdated *event) {
  if (!coop && !systems->profile->masteryOn) {
    for (int i = 0; i < scroller->GetCount(); i++) {
      CMapSelectItem *item = dynamic_cast<CMapSelectItem *>(scroller->GetItem(i));
      if (item) {
        item->CreateCollectible();
        item->SetCollectible(item->isCollectible);
      }
    }
  }
}

void CTrackSelectionScreen::vf9() {}
void CTrackSelectionScreen::vf11() {
  if (previousButton) previousButton->SetPosition(RoundHalfUp(Vec2(-CScreen::Instance()->fullWidth * 0.5 + 50, 0)));
  if (nextButton) nextButton->SetPosition(RoundHalfUp(Vec2(CScreen::Instance()->fullWidth * 0.5 - 50, 0)));
  scroller->SetWidth(CScreen::Instance()->fullWidth);
  if (moneyBar) moneyBar->PlaceInCorner();
  PlaceEventButtons();
  CBloonsBaseScreen::vf11();
}
void CTrackSelectionScreen::OnChildClosed(const std::string &name, bool unknown) {
  if (name == "BossFightPopUp")
    bossOpen = false;
  else if (name == "CBloonvasionScreen")
    bloonvasionOpen = false;
}

void CTrackSelectionScreen::ShowCollectibleInfo(int button) {
  CBTD5SpecialEvents::CollectibleEvent *event = dynamic_cast<CBTD5SpecialEvents::CollectibleEvent *>(
      CSpecialEvents::Get()->FindRunning(CBTD5SpecialEvents::kCollectible, CServerTime::Get()->Now()));
  SInfoBoxPopUpData data;
  data.title = loc->GetText(event->title, 0);
  data.text = loc->GetText(event->intro, 0);
  data.unknownc0 = 0;
  data.textAt = Vec2(0, -35);
  CSprite *sprite = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr(event->introSheet, event->introTexture), false);
  sprite->SetPosition(Vec2(0, 128));
  sprite->SetAnchor(0, 4);
  data.picture = sprite;
  data.sheets.push_back(event->introSheet);
  CBaseScreen *on = screens->Find("ScriptedScreen");
  if (on)
    on->Add(GetScreenForParadigm("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
  else
    Add(GetScreenForParadigm("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
}

template <class T> static int IndexOf(const std::vector<T> &list, const T &value) {
  typename std::vector<T>::const_iterator at = std::find(list.begin(), list.end(), value);
  return at == list.end() ? -1 : int(at - list.begin());
}
// The items furthest from the middle come first, so that the middle one is drawn last.
void CCenterDistScrollSorter::Sort(const std::vector<CBaseScrollerItem *> &items, std::vector<unsigned> &order) {
  order.clear();
  std::vector<CBaseScrollerItem *> used;
  size_t n = items.size();
  if (n == 0) return;
  order.resize(n);
  for (int at = 0; used.size() < n; at++) {
    int best = 0;
    float most = 0;
    for (size_t i = 0; i < items.size(); i++) {
      float distance = fabsf(items[i]->pixels);
      if (distance >= most && IndexOf(used, items[i]) == -1) {
        most = distance;
        best = i;
      }
    }
    order[at] = best;
    used.push_back(items[best]);
  }
}
