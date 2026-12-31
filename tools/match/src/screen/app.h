// CApp, the framework's application, and what CBloonsTD5Game adds to it. Class names, DownloadMissingDLC, SetRequiredDLCState,
// ApplicationDidBecomeActive, DidReceiveMemoryWarning, SetupSprites, ProductPurchased, SetSubscriptionContent and LockCheck
// are in the binary; the other names are ours.
#pragma once
#include <ctime>
#include <map>
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include "events.h"
#include "analytics.h"

bool Problem(int level, const char *text, const char *file, const char *function, int line);  // 0x752920
#define APP_FILE "$BUILD/BaseApplication/AppClass/AppClass.h"  // see BUILD in match.py

class CGameSystemPointers;
// Where files come from: folders and .jet archives.
class CFileSources {
public:
  void Add(int kind, const std::string &path);                // 0x79c108
  void SetReady(bool on);                                     // 0x79bc88, name is a guess
};
class CFileSystem {
public:
  virtual ~CFileSystem();
  std::string GetPath(int where, const std::string &name);    // 0x758e84, name is a guess
  void *Open(const std::string &path, int mode, int kind);    // 0x759228
  char pad8[0x20 - 0x8];
  CFileSources sources;                                       // +0x20
};
class CLoc;

// The time of a frame. The last two are changed by the server's time.
struct STimeStep {
  float dt;
  char pad4[0x20 - 0x4];
  unsigned long unknown20;
  unsigned long now;                      // +0x28, milliseconds
};
extern STimeStep timeStep;                // 0xbd88a0

class CAppVersion {
public:
  std::string GetName() const { return name; }
  int GetNumber() const;                  // 0x87a2d4, 10000 * major + 100 * minor + patch
  std::string ToString() const;           // 0x87a598, "%d.%d"
  unsigned char major, minor, patch;
  std::string name;                       // +0x8
};
struct SVersion {
  std::string GetName() const { return name; }
  int unknown0;
  int build;                              // +0x4
  std::string name;                       // +0x8
};
struct SAppInfo {
  char pad0[0x118];
  SVersion version;                       // +0x118
};
class CInput {
public:
  bool HasMouse() const;                  // 0x7afd58
  bool IsKey(int key, int state) const;   // 0x7af32c
  bool IsMouse(int button, int state) const;  // 0x7af354
  bool IsTouched(int finger, int state) const;  // 0x7af2d0
  Vec2 GetPosition(int finger, int when) const;  // 0x7af2e8
};
class CScreenManager {
public:
  virtual ~CScreenManager();
#define V(n) virtual void vf##n();
  V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
  virtual void Back();                    // slot 10, name is a guess
#undef V
  void Add(class CBaseScreen *screen, void *data, float z, const int &flags);  // 0x75dcf4
  class CBaseScreen *Find(const std::string &name);  // 0x75d7c8
  template <class T> T *Find(const std::string &name) { return dynamic_cast<T *>(Find(name)); }
};
struct SProductInfo;
// What the store tells.
class IStoreDelegate {
public:
  virtual ~IStoreDelegate() {}
  virtual void ProductsLoaded() {}
  virtual void ProductsFailed() {}
  virtual void PurchaseFailed(const SProductInfo &product) {}
  virtual void ProductPurchased(std::string id) {}
  virtual void PurchaseCancelled(std::string id) {}
  virtual void PurchasesRestored() {}
  virtual void RestoreFailed() {}
  virtual void Unknown9() {}
};
class CStoreInterface {
public:
  int GetState();                               // 0x83ab24
  void SetReady();                              // 0x83b898, name is a guess
  void SetName(std::string name);               // 0x83ab00, name is a guess
  void SetProducts(const std::vector<struct SProductDefinition> &products);  // 0x83ab74
  virtual ~CStoreInterface();
  void AddDelegate(IStoreDelegate *delegate);   // 0x83b8a4
  void RemoveDelegate(IStoreDelegate *delegate);  // 0x83ba1c
};
// Records videos where there is a library for it; here there is none.
class IEveryplayDelegate;
class CEveryplayInterface {
public:
  CEveryplayInterface() : unknown8(false), unknown9(false), unknowna(false), delegate(0) {}
  virtual ~CEveryplayInterface() {}
  virtual void SetDelegate(IEveryplayDelegate *d) { delegate = d; }
  virtual void vf3() {}
  virtual void vf4() {}
  virtual void vf5() {}
  virtual void vf6() {}
  virtual void vf7() {}
  virtual bool vf8() { return false; }
  virtual bool vf9() { return false; }
  virtual void vf10() {}
  virtual bool vf11() { return true; }
  virtual void vf12() {}
  virtual void vf13() {}
  virtual void vf14() {}
  virtual void vf15() {}
  virtual bool vf16() { return false; }
  virtual void vf17() {}
  virtual void vf18() {}
  virtual bool vf19() { return false; }
  virtual void vf20() {}
  virtual bool vf21() { return false; }
  virtual bool vf22() { return vf21() && unknowna; }
  virtual void vf23() { unknowna = false; }
  virtual void vf24() {}
  virtual bool vf25() { return false; }
  virtual void vf26() {}
  virtual bool vf27() { return false; }
  virtual void vf28() {}
  virtual void vf29() {}
  virtual void vf30() {}
  virtual void vf31() {}
  virtual void vf32() {}
  virtual void vf33() {}
  virtual void vf34() {}
  virtual void vf35() {}
  virtual void vf36() {}
  virtual void vf37() {}
  virtual void vf38() {}
  virtual void vf39() { unknown8 = true; }
  virtual void vf40() { unknown8 = false; }
  virtual bool vf41() { return unknown8; }
  virtual bool vf42() { return false; }
  virtual bool vf43() { return unknown9; }
  virtual void vf44() {}
  virtual void vf45() {}
  bool unknown8, unknown9, unknowna;
  IEveryplayDelegate *delegate;           // +0x10
};

// A message of a co-op game.
static unsigned long lastMessageId;       // 0xb84258
class CNetworkMessage {
public:
  CNetworkMessage() : id(0), unknown28(0), unknown30(0), unknown38(false), unknown39(false) { id = ++lastMessageId; }
  virtual ~CNetworkMessage() {}
  virtual bool vf2() { return true; }
  std::vector<char> data;
  unsigned long id;                       // +0x20
  long unknown28, unknown30;
  bool unknown38, unknown39;
};
class CNetworkConnection {
public:
  bool IsAlive();                                // 0x7cb290
  bool Receive(CNetworkMessage &message);        // 0x7cb33c, name is a guess
  bool ReceiveFailure(void *&failure);           // 0x7cb358, name is a guess
};

// What the framework and the game's own list of systems both have. The class name is in the binary.
class IBasePointers {
public:
  void AddInterface(const int &kind, class CInterface *i) { (*interfaces)[kind] = i; }
  class CTextureManager *textures;        // +0x8
  void *textureLoader;                    // +0x10
  CInput *input;                          // +0x18
  SAppInfo *info;                         // +0x20
  class CFontManager *fonts;              // +0x28
  CFileSystem *files;                     // +0x30
  CScreenManager *screens;                // +0x38
  char pad40[0x58 - 0x40];
  CStoreInterface *store;                 // +0x58
  class CSocial *social;                  // +0x60
  char pad68[0x78 - 0x68];
  CNetworkConnection *connection;         // +0x78
  char pad80[0x98 - 0x80];
  CEveryplayInterface *everyplay;         // +0x98
  class CHttp *http;                      // +0xa0, name is a guess
  std::map<int, class CInterface *> *interfaces;  // +0xa8
  char padb0[0xb8 - 0xb0];
  CLoc *loc;                              // +0xb8
  char padc0[0xc8 - 0xc0];
  CEventManager *events;                  // +0xc8
  char padd0[0xd8 - 0xd0];
  class ScriptingSystem *scripting;       // +0xd8
};

class CApp : public IBasePointers {
public:
  enum eRequiredDLCState {};
  CApp();                                 // 0x74e504
  virtual ~CApp();
  virtual std::string GetName();          // slot 2
  virtual void vf3();
  virtual bool Setup();                   // slot 4
  virtual void Create();                  // slot 5
  virtual void Update();                  // slot 6
  virtual void vf7();
  virtual void ApplicationWillResignActive();  // slot 8
  virtual void vf9();
  virtual void ApplicationDidBecomeActive();   // slot 10
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14() {}
  virtual void vf15();
  virtual int GetNetworkState();          // slot 16
  virtual void vf17();
  virtual void DidReceiveMemoryWarning();  // slot 18
  virtual void vf19();
  virtual void vf20();
  virtual bool vf21() { return false; }
  virtual void vf22();
  virtual bool vf23() { return false; }
  virtual bool vf24() { return false; }
  virtual void DownloadMissingDLC() { Problem(0, "Calling unimplemented method.", APP_FILE, __PRETTY_FUNCTION__, 0x109); }
  virtual void vf26() {}
  virtual int vf27() { return -1; }
  virtual void SetRequiredDLCState(eRequiredDLCState) { Problem(0, "Calling unimplemented method.", APP_FILE, __PRETTY_FUNCTION__, 0x134); }
  virtual void vf29();
  virtual void SetupSprites();            // slot 30
  virtual void vf31();
  virtual void UpdateTime();              // slot 32

  char pade0[0xe8 - 0xe0];
  class CTimerTracker *timers;            // +0xe8
  class CTimerTrackerGraph *timerGraph;   // +0xf0
  char padf8[0x118 - 0xf8];
  CAppVersion version;                    // +0x118
  char pad138[0x188 - 0x138];
};
