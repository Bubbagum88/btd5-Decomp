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
#include "ads.h"
#include "asset_bag.h"

class CTextureManager;
class CScreenManager;
class CBaseScreen;

// What every screen gets from the one that holds it. The members of a battle are in CGameSystemPointers.
class CScreenSystems {
public:
  CScreenSystems();                                // 0x75b8f4
  void operator=(const CScreenSystems &o);         // 0x75b91c, returns nothing
  void SetLegacyConnections(class CLegacyNetConnectionManager *c) { legacyConnections = c; }
  void SetConnections(std::shared_ptr<class CConnectionManager> c) { connections = c; }

  CTextureManager *textures;                       // +0x8 of a screen
  class CTextureLoader *textureLoader;
  class CInput *input;                             // +0x18
  class CApp *app;                                 // +0x20
  class CFontManager *fonts;                       // +0x28
  class CBaseFileIO *files;                        // +0x30
  CScreenManager *screens;                         // +0x38
  class CSoundManager *sounds;                     // +0x40
  class CMusicManager *music;
  class CTransitions *transitions;                    // +0x50
  class CStoreInterface *store;                    // +0x58
  class CAchievementScoreInterface *achievements;  // +0x60
  class CDebugXml *debugXml;
  class ILicensing *licensing;                     // +0x70
  class CLegacyNetworkQueue *connection;
  class CLegacyNetConnectionManager *legacyConnections;  // +0x80
  std::shared_ptr<class CConnectionManager> connections;
  class IPlatformServices *platform;               // +0x98, never set
  class IHttpRequestManager *http;
  std::map<std::string, void *> *unknowna8;
  class CDebugStream *stream;                      // +0xb0, the only one that isn't copied
  class CLoc *loc;                                 // +0xb8
  void *unknownc0;
  class CEventManager *events;                     // +0xc8
  void *unknownd0, *unknownd8;
};

class IScreenData {
public:
  virtual ~IScreenData() {}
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
  virtual void screen12() {}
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
class CScreenManager : public CBaseScreen, public IAdListener {
public:
  CScreenManager(CScreenSystems *systems);         // 0x82dbc4
  virtual ~CScreenManager() {}
  virtual void OnAdShown();                        // 0x82dd88
  virtual void OnAdEnded();                        // 0x82dd94, never called: the listener's has parameters
  void Run(const float &dt);                       // 0x82dd20

private:
  bool hidden;                                     // +0x168, behind an advertisement for one
};
