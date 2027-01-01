// The city screen's buttons and bars. CCityHud and CBottomMenu and CMiniEventDisplay are in the binary, the rest of the
// names are ours. Only the members the functions here use are placed; its many observer bases aren't declared.
#pragma once
#include "screen.h"
#include "status_effect.h"
#include "game_event.h"
#include <boost/make_shared.hpp>
#include <deque>
#include <boost/function.hpp>
#include <vector>
#include "bloon_manager.h"
#include "touch_input.h"
#include "binary_heap.h"

struct SideMenuController {};
#define SIDE_MENU_CONTROLLER(Name, size, ...)    \
  struct Name : SideMenuController {             \
    Name(__VA_ARGS__);                           \
    char body[size];                             \
  };
SIDE_MENU_CONTROLLER(SideMenuController_Build, 0xa8, BattleSystems *&, const int &, const int &, const bool &, const bool &)
SIDE_MENU_CONTROLLER(SideMenuController_Decorations, 0xa8, BattleSystems *&, const int &, const int &, const bool &, const bool &, const std::string &)
SIDE_MENU_CONTROLLER(SideMenuController_MyMonkeys, 0x38, BattleSystems *&)
SIDE_MENU_CONTROLLER(SideMenuController_MyTracks, 0x38, BattleSystems *&)
struct SideMenuController_Upgrade : SideMenuController {
  SideMenuController_Upgrade(BattleSystems *systems);
  SideMenuController_Upgrade(BattleSystems *systems, int section, unsigned long unknown10, int unknown18, int unknown1c,
                             bool flag);
  char body[0x68];
};

class CSideMenu {
public:
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void vf25();
  virtual void vf26();
  virtual void vf27();
  virtual void vf28();
  virtual void vf29();
  virtual void vf30();
  virtual void vf31();
  virtual void vf32();
  virtual void vf33();
  virtual void vf34();
  virtual void vf35();
  virtual void vf36();
  virtual void vf37();
  virtual void vf38();
  virtual void vf39();
  virtual void vf40();
  virtual void vf41();
  virtual void vf42();
  virtual void vf43();
  virtual void vf44();
  virtual void vf45();
  virtual void vf46();
  virtual void vf47();
  virtual void vf48();
  virtual void vf49();
  virtual void vf50();
  virtual void vf51();
  virtual void Toggle(int kind);  // slot 52
  virtual bool IsOpen();     // slot 53
  virtual bool IsOpening();  // slot 54
  virtual bool IsBusy();     // slot 55, name guessed
  virtual void SetActive(bool active);  // slot 56, name guessed
  void Input(const float &dt);          // 0xa13874
  bool AllowsTutorial();                // 0xa14f0c, name guessed
  bool IsShowing();          // 0xa14f28
  void Show(boost::shared_ptr<SideMenuController> controller, bool open);  // 0xa10b58
  char pad8[0x24c];
  bool sticky;  // +0x254
};
class CSideMenuShowEvent : public IEvent {
public:
  CSideMenuShowEvent(bool show, int kind = 0) : kind(kind), show(show) {}
  virtual ~CSideMenuShowEvent() {}
  int kind;   // +8
  bool show;  // +0xc
};
struct SSideMenuInit {
  char pad0[8];
  int section, item;
  bool First() const { return first; }
  bool Second() const { return second; }
  bool first, second;  // +0x10
  bool open;           // +0x12
  char pad13[5];
  std::string name;    // +0x18
};

struct SSideMenuInitUpgrade {
  char pad0[8];
  int section;             // +8, -1 for none
  char padc[4];
  unsigned long unknown10;
  int unknown18, unknown1c;
  bool flag;               // +0x20
  bool Flag() const { return flag; }
};
struct SHudListEvent {
  char pad0[8];
  bool add;  // +8
  int value;  // +0xc
};

struct SSpriteInfo;
struct SNotificationPopupData : IScreenData {  // as CGameScreen makes it
  std::string title, text;      // +0x8
  SSpriteInfo *icon;            // +0x38
  float scale;                  // +0x40
  boost::function<void()> done;  // +0x48
};
struct SNotificationEvent {
  char pad0[8];
  SNotificationPopupData data;  // +8
};
struct SNameEvent {
  char pad0[8];
  std::string name;  // +8
  std::string Name() const { return name; }
};

struct SPanelData {
  virtual ~SPanelData() {}
  bool immediate;  // +8, shown at once; not set by this class
};
class CQuest;
class CPlayerTaskManager {
public:
  CQuest *FindQuest(std::string id);  // 0x7597b4
};
struct SQuestPanelData : SPanelData {
  SQuestPanelData() : quest(0), flag18(false) { immediate = true; }
  CQuest *quest;  // +0x10
  bool flag18, flag19, flag1a;
};
class CCloseScreensEvent : public IEvent {
public:
  virtual ~CCloseScreensEvent() {}
};
class CCloseFriendCityEvent : public IEvent {
public:
  virtual ~CCloseFriendCityEvent() {}
};
class __attribute__((visibility("default"))) CCityScreen : public CBaseScreen {
public:
  virtual void vf2();  // not here, so the type info is imported
  char pad[0x8d4 - sizeof(CBaseScreen)];
  bool unknown8d4;  // +0x8d4
};
boost::shared_ptr<SPanelData> MakeMenuPanelData(BattleSystems *systems);  // 0x9da1e0, name guessed
extern __attribute__((visibility("hidden"))) bool g_hudHidden;  // 0x165cc58, name guessed
struct SMonkeyKnowledgeTutorialPanelData : SPanelData {
  SMonkeyKnowledgeTutorialPanelData() {}
};
class CPanelInitEvent : public IEvent {
public:
  CPanelInitEvent(int p, boost::shared_ptr<SPanelData> d)
      : panel(p), data(d), unknown20(false), unknown21(false) {}
  virtual ~CPanelInitEvent() {}
  boost::shared_ptr<SPanelData> Data() const { return data; }
  int panel;  // +8
  boost::shared_ptr<SPanelData> data;
  bool unknown20, unknown21;
};

class CHudPart {  // a widget tree, torn down through slot 9
public:
  virtual ~CHudPart();
  virtual void Show(bool show);
  virtual void vf3();
  virtual void Draw();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void Uninit();
  virtual void vf10();
  virtual void Input(const float &dt);  // slot 11
  virtual void vf12();
  virtual void SetX(float x);
  virtual void vf14();
  virtual void vf15();
  virtual void SetEnabled(bool enabled);
};

class CButtonFace {  // +0x108 of a HUD button
public:
  virtual void f0();
  virtual void f1();
  virtual void f2();
  virtual void f3();
  virtual void f4();
  virtual void f5();
  virtual void f6();
  virtual void f7();
  virtual void f8();
  virtual void f9();
  virtual void f10();
  virtual void f11();
  virtual void f12();
  virtual void SetFaceX(float x);  // slot 13
  virtual void f14();
  virtual void f15();
  virtual void f16();
  virtual void f17();
  virtual void f18();
  virtual void f19();
  virtual void f20();
  virtual void f21();
  virtual void f22();
  virtual void f23();
  virtual void f24();
  virtual void f25();
  virtual void f26();
  virtual void f27();
  virtual void f28();
  virtual void f29();
  virtual void f30();
  virtual void f31();
  virtual void f32();
  virtual void f33();
  virtual const float &FaceX();      // slot 34, name guessed
  virtual void f35();
  virtual void f36();
  virtual void f37();
  virtual float FaceWidth();  // slot 38, name guessed
  static void SetColour(CButtonFace *face, const CColour &colour);  // 0x97482c
};
struct SHudButtonBody : CHudPart {
  char pad8[0x100];
};
struct CHudButton : SHudButtonBody, CButtonFace {  // CButtonFace at +0x108
  float HalfWidth() { return *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x14c) *
                             *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x1c8); }
};
struct SHudButtonState {
  char pad0[0x18];
  bool waiting;  // +0x18
};
class CBottomMenu {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void SetActive(bool active);  // slot 54, name guessed
  void Input(const float &dt);            // 0x89b640
  unsigned opening() const { return *reinterpret_cast<const unsigned *>(reinterpret_cast<const char *>(this) + 0x1a4); }
  void SetOpening(int section);            // 0x89bb58
  void SetSection(int section, bool now);  // 0x89b598
  void SetItem(const void *item);          // 0x89bf94
  void Rebuild();                          // 0x89c0c8
  void Refresh();                          // 0x89c4fc
};
class CMiniEventDisplay {
public:
  void Input(const float &dt);  // 0x8c12f8
  char pad0[0x138];
  bool pressed;  // +0x138
  char pad139[0xcb];
  bool open;     // +0x204
  void SetShown(int unknown, bool shown);  // 0x8c06a4
};
class CCityTutorialButton {  // +0x470, name guessed
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void SetActive(bool active);  // slot 53
  void Input(const float &dt);           // 0x8b5ebc
};
class CHudModal {  // +0x488, name guessed
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual bool IsBlocking();  // slot 50
};
class CHudCrate {  // +0x570, name guessed
public:
  void Input(const float &dt);  // 0x8b8cb4
};
class CHudTicker {
public:
  void Draw();  // 0x8a9254
};
struct SHudEvent {
  char pad0[8];
  bool greyed;  // +8
};
struct SHudSelectEvent {
  char pad0[8];
  char item[1];  // +8
};
struct SHudValueEvent {
  char pad0[8];
  unsigned part;  // +8
  int value;      // +0xc
};
class CHudCounter {
public:
  virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
  virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
  virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
  virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
  virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
  virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
  virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
  virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
  virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
  virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49();
  virtual void Input(const float &dt);  // slot 50
  virtual void SetValue(int value);  // slot 51
  virtual void Close();  // slot 52
  virtual bool IsOpen();     // slot 53
  virtual bool IsOpening();  // slot 54
  virtual void vf55();
  virtual void SetActive(bool active);  // slot 56
  char pad8[0xfc];
  bool modal;  // +0x104
};
struct SSideMenuKindEvent {
  char pad0[8];
  int kind;     // +8
  bool sticky;  // +0xc
};
class CMonkeyAdvisorDisplayEvent : public IEvent {
public:
  CMonkeyAdvisorDisplayEvent(bool unknown, int kind) : unknown(unknown), kind(kind) {}
  virtual ~CMonkeyAdvisorDisplayEvent() {}
  bool unknown;  // +8
  int kind;      // +0xc
};
class CPanelShowEvent : public IEvent {
public:
  CPanelShowEvent(int panel, int kind) : panel(panel), kind(kind) {}
  virtual ~CPanelShowEvent() {}
  int panel, kind;
};

typedef DTS::binary_heap_ordered<CPanelInitEvent *, unsigned long long,
                                 std::vector<std::pair<CPanelInitEvent *, unsigned long long> > > PanelQueue;
// The edges of the screen, in the units the HUD is laid out in.
inline int ScreenLeft() { return -((GetScreenSize().unknown44 - GetScreenSize().width) / 2); }
inline int ScreenRight() { return GetScreenSize().width + (GetScreenSize().unknown44 - GetScreenSize().width) / 2; }

struct SHudQueueView {
  char pad0[0x5f0];
  PanelQueue queue;
};
class CCityHud : public CBloonsBaseScreen {
public:
  virtual void vf2();
  virtual void Input(const float &dt);
  virtual void OnBackPressed();  // slot 10, name guessed
  virtual void Uninit();
  virtual void Draw();
  void SetCounter(const SHudValueEvent *e);     // 0xa9728c
  void ShowMenuItem(const SHudSelectEvent *e);  // 0xa9ae7c
  void CloseMenu();                             // 0xa9aedc
  void RebuildMenu();                           // 0xa9eb18
  void OpenMenu();                              // 0xa9b014
  void RefreshMenu();                           // 0xa9c2e4
  void ShowUpgrades();                          // 0xa9c46c
  void ShowMiniEvent();                         // 0xa9c7a0
  void GreyBuildButton(const SHudEvent *e);     // 0xa9e728
  void GreyQuestButton(const SHudEvent *e);     // 0xa9e878
  void GreyMenuButton(const SHudEvent *e);      // 0xa9e9c8
  void UpdateLayout();                          // 0xa93160
  void InitBuildMenu(const SSideMenuInit *e);        // 0xa9750c
  void InitDecorationMenu(const SSideMenuInit *e);   // 0xa97908
  void InitMyMonkeysMenu();                          // 0xa98290
  void InitMyTracksMenu();                           // 0xa98608
  void InitUpgradeMenu(const SSideMenuInitUpgrade *e);  // 0xa97d00
  void ShowClosedMenu();                                // 0xa996f0
  void ToggleSideMenu(const SSideMenuKindEvent *e);     // 0xa96cb4
  void ChangeList(const SHudListEvent *e);              // 0xa99894
  void ShowNotification(SNotificationEvent *e);         // 0xa9c304
  void SetName(const SNameEvent *e);                    // 0xa9eb84
  void ShowKnowledgeTutorial();                         // 0xa9c48c
  void ShowQuest(const SNameEvent *e);                  // 0xa991c4
  void QueuePanel(const CPanelInitEvent *e);            // 0xa96e54
  bool AnyPanelOpen() {
    std::vector<CHudCounter *> &panels = At<std::vector<CHudCounter *> >(0x5d8);
    for (std::vector<CHudCounter *>::iterator i = panels.begin(); i != panels.end(); ++i)
      if ((*i)->IsOpen()) return true;
    return false;
  }
  __attribute__((always_inline)) bool CanShowNow(const CPanelInitEvent *e) {
    boost::shared_ptr<SPanelData> data = e->Data();
    if (!data) return false;
    return e->Data()->immediate && (e->panel < At<int>(0x5d0) || !AnyPanelOpen());
  }
  bool AnyPanelOpening() {
    std::vector<CHudCounter *> &panels = At<std::vector<CHudCounter *> >(0x5d8);
    for (std::vector<CHudCounter *>::iterator i = panels.begin(); i != panels.end(); ++i)
      if ((*i)->IsOpening()) return true;
    return false;
  }
  bool TutorialAllowed() {
    return !screens->Find("CityTutorialPopup") &&
           (At<CSideMenu *>(0x480) ? At<CSideMenu *>(0x480)->AllowsTutorial() : true);
  }
  void CloseAllPanels();                                // 0xa9ad58
  void PlaceButtons();                                  // 0xa972bc
  template <class T> T &At(unsigned at) { return *reinterpret_cast<T *>(reinterpret_cast<char *>(this) + at); }
};
