// Screens and the tree that they form. CBaseScreen, CScreenManager, IScreenData and CAssetBag are in the binary,
// member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <boost/make_shared.hpp>
#include <list>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

class CTextureManager;
class CScreenManager;
class CBaseScreen;

// What every screen gets from the one that holds it. The members of a battle are in CGameSystemPointers.
class CScreenSystems {
public:
  CScreenSystems();                                // 0x75b8f4
  CScreenSystems &operator=(const CScreenSystems &o);  // 0x75b91c

  CTextureManager *textures;                       // +0x8 of a screen
  void *unknown10;
  class CInput *input;                             // +0x18
  class CDeviceInfo *deviceInfo;                    // +0x20, the class name is a guess
  class CFontManager *fonts;                       // +0x28
  class CFileSystem *files;                        // +0x30
  CScreenManager *screens;                         // +0x38
  void *unknown40, *unknown48;
  class CTransitions *transitions;                    // +0x50
  class CStoreInterface *store;                    // +0x58
  class CAchievementScoreInterface *social;        // +0x60, member name is ours
  void *unknown68, *unknown70;
  union {
    class CConnection *connection;                 // +0x78
    class CLegacyNetworkQueue *queue;              // its real class
  };
  void *unknown80;
  std::shared_ptr<void> unknown88;
  void *unknown98, *unknowna0;
  std::map<int, class CInviteService *> *inviteServices;  // +0xa8, by EInviteService, the names are guesses
  void *unknownb0;                                 // the only one that isn't copied
  class CLoc *loc;                                 // +0xb8
  void *unknownc0, *unknownc8, *unknownd0, *unknownd8;
};

// The files that a screen uses.
class CAssetBag {
public:
  enum eAssetType { TEXTURE, FONT };                     // the values aren't traced
  CAssetBag(CScreenSystems *systems, const std::string &screen);
  ~CAssetBag();
  void StartUsing(const eAssetType &type, const std::string &name);
  void StopUsingAll();                             // 0x753d8c
  bool IsLoaded();                                 // 0x754600

  void *unknown0[0x18];
};

class IScreenData {
public:
  virtual ~IScreenData() {}
  void Delete() { delete this; }                   // name is a guess, the callers don't check for 0
};

enum EScreenFlags {
  // When a screen is added.
  CLOSES_OTHERS = 1, OUT_OF_ORDER = 2, WAITS = 4, CLOSES_OTHERS_LATER = 0x10,
  // Of a screen: what doesn't reach the screens below it...
  STOPS_UPDATE = 2, STOPS_DRAW = 4, STOPS_INPUT = 8,
  // ...and what it doesn't get itself.
  NO_INPUT = 0x20, NO_UPDATE = 0x40, NO_DRAW = 0x80
};

// EScreenFlags. The object is 8 bytes, the second half is never set.
struct SAddFlags {
  SAddFlags(unsigned v) : value(v) {}
  unsigned value;
  unsigned unused;
};

class CBaseScreen : public CScreenSystems {
public:
  enum EState { NEW, OPENING, ACTIVE, TO_CLOSE, CLOSED, CLOSING, REMOVED };

  CBaseScreen(const std::string &name);            // 0x75d160
  virtual ~CBaseScreen();                          // 0x75d254
  virtual void LoadAssets() {}
  virtual void Init(IScreenData *data);            // 0x75d404
  virtual void Uninit();                           // 0x75d628
  virtual void Show();                             // 0x75d64c
  virtual void Close();                            // 0x75d658
  virtual void OnPause();                          // 0x75d664, these four go to all children, what for is a guess
  virtual void OnResume();                         // 0x75d6a4
  virtual void OnResize();                         // 0x75d6e4
  virtual void OnBack();                           // 0x75d724
  virtual void OnRefresh();                        // 0x75d778
  virtual void OnChildScreen(const std::string &name, bool opens) {}  // names are a guess
  virtual void screen13() {}
  virtual void screen14() {}
  virtual void UpdateOpening(const float &dt);     // 0x75e19c
  virtual void UpdateClosing(const float &dt);     // 0x75e234
  virtual void Update(const float &dt);            // 0x75e25c
  virtual void UpdateInput(const float &dt) {}
  virtual void Draw() {}
  virtual void DrawLast() {}
  virtual bool IsLoaded();                         // 0x75ecb4
  virtual void Adopt(CBaseScreen *child);          // 0x75ded4
  virtual void Remove(CBaseScreen *child);         // 0x75ea10
  virtual void Print(int depth, std::stringstream &out);  // 0x75ecc4

  CBaseScreen *Find(const std::string &name);      // 0x75d7c8, below this one
  void Close(CBaseScreen *screen);                 // 0x75d8e8, with the ones below it
  void Destroy();                                  // 0x75d928
  void CloseOthers(CBaseScreen *screen);           // 0x75d9ac
  void Sort();                                     // 0x75d9f8
  CBaseScreen *FindFromSelf(const std::string &name);  // 0x75db58
  void Add(CBaseScreen *screen, IScreenData *data, float z, const SAddFlags &flags);  // 0x75dcf4
  void ForEach(void (CBaseScreen::*f)());          // 0x75deec
  void SendBack(void (CBaseScreen::*f)());         // 0x75df60
  bool Stops(unsigned flags);                      // 0x75e110
  void UpdateTree(const float &dt);                // 0x75e260
  void UpdateInputTree(const float &dt);        // 0x75e5c0
  void DrawTree();                                 // 0x75e704
  void RemoveClosed();                             // 0x75e85c
  CBaseScreen *FindAny(const std::string &name);   // 0x75e8f0, the same as Find
  void StartUsingAsset(const CAssetBag::eAssetType &type, const std::string &name);  // 0x75ec48

  static bool byOrder;                             // 0xbe87aa
  static bool childrenStop;                        // 0xb6a631

protected:
  bool IsRoot() const { return (const CBaseScreen *)screens == this; }
  void UpdateSelf(const float &dt) {
    if (flags & NO_UPDATE || IsRoot()) return;
    if (state == TO_CLOSE) Close();
    switch (state) {
    case CLOSED:
    case REMOVED: UpdateClosing(dt); break;
    case OPENING: UpdateOpening(dt); break;
    case ACTIVE: Update(dt); break;
    case CLOSING:
      if (IsLoaded()) state = CLOSED;
      break;
    default: break;
    }
  }
  bool IsClosed() const { return state == CLOSED || state == REMOVED; }
  void DrawSelf() {
    if (!(flags & NO_DRAW) && !IsRoot() && state == ACTIVE) Draw();
  }
  void UpdateSelfInput(const float &dt) {
    if (!(flags & NO_INPUT) && !IsRoot() && state == ACTIVE) UpdateInput(dt);
  }

public:
  std::list<CBaseScreen *> children;               // +0xe0
  std::vector<CBaseScreen *> order;                // +0xf8, the last to draw first
  unsigned flags;                                  // +0x110, EScreenFlags
  std::string name;                                // +0x118
  CBaseScreen *parent;                             // +0x130
  EState state;                                    // +0x138
  float z;                                         // +0x13c
  bool showsWhenLoaded;                            // +0x140
  boost::shared_ptr<CAssetBag> assets;             // +0x148
};

// The root of all screens.
class CScreenManager : public CBaseScreen {};
