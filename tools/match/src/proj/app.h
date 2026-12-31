// The app: makes everything that a screen can use, runs a frame, and reacts to what the system tells it. CApp and the signatures in
// the asserts are in the binary, the other names are ours.
#pragma once
#include <boost/thread/barrier.hpp>
#include <boost/thread/mutex.hpp>
#include <boost/thread/thread.hpp>
#include <cfloat>
#include <time.h>
#include "base_screen.h"

bool _NKAssert(bool condition, const char *message, const char *file, const char *function, int line);  // 0x752920

struct SVersion {
  SVersion();                                      // 0x87a2c0
  explicit SVersion(int number);                   // 0x87a43c
  int GetNumber() const;                           // 0x87a2d4, 10000 * major + 100 * minor + patch
  std::string GetText() const;                     // 0x87a2f4, "1.2" or "1.2.3"
  void Set(int number);                            // 0x87a4fc
  std::string ToString() const;                    // 0x87a598, "%d.%d"

  unsigned char major, minor, patch;
  int build;                                       // +0x4, the whole number; not set by the default constructor
  std::string text;                                // +0x8
};

// How long the last frame took. Screens get it as the step alone.
struct SFrameTime {
  SFrameTime() { Reset(); }
  void Reset() {
    step = 0;
    total = 0;
    paused = false;
    now = time(0);
    unknown20 = 0;
    unknown28 = 0;
  }

  float step;                                      // s
  double total;                                    // +0x8
  bool paused;                                     // +0x10
  time_t now;                                      // +0x18
  double unknown20, unknown28;
};
extern SFrameTime gFrameTime;                      // 0xbd88a0

struct SNetworkSettings {
  float receiveTimeout, pingInterval;              // s
  unsigned short port;                             // +0x8
  bool watchReachability;
};

class CApp : public CScreenSystems {
public:
  enum eRequiredDLCState { kUnknown };

  CApp();                                          // 0x74e504
  virtual ~CApp();                                 // 0x74e63c
  virtual std::string GetName() = 0;
  virtual bool Init(bool network);                 // 0x74f350
  virtual void Init();                             // 0x74f340
  virtual void InitFiles();                        // 0x74f288
  virtual void Update();                           // 0x74eb40
  virtual void Unknown7();                         // 0x750b80
  virtual void OnPause();                          // 0x74ed68
  virtual void OnResize();                         // 0x74eea8
  virtual void ApplicationDidBecomeActive();       // 0x74eeb8
  virtual void Unknown11();
  virtual void Unknown12(bool transient);
  virtual void Unknown13();
  virtual void Unknown14() {}                      // 0x392728
  virtual void SetReachability(int reachability);  // 0x74f088
  virtual int GetReachability();                   // 0x74f0d8
  virtual int GetNetworkReachability();            // 0x74f22c
  virtual void Unknown18();                        // 0x750b84
  virtual void OnBack();                           // 0x74f268
  virtual void OnRefresh();                        // 0x74f278
  virtual int OnDeepLink(const std::string &uri) { return 0; }
  virtual void CheckJailbreak();                   // 0x750184
  virtual int Unknown23() { return 0; }
  virtual int Unknown24() { return 0; }
  virtual void DownloadMissingDLC() {              // 0x392744
    _NKAssert(false, "Calling unimplemented method.", "$BUILD/Framework/NewFramework/BaseApplication/AppClass/AppClass.h",
              __PRETTY_FUNCTION__, 0x109);
  }
  virtual void Unknown26() {}                      // 0x392768
  virtual int GetRequiredDLCState() { return -1; }  // 0x39276c
  virtual void SetRequiredDLCState(eRequiredDLCState state) {  // 0x392774
    _NKAssert(false, "Calling unimplemented method.", "$BUILD/Framework/NewFramework/BaseApplication/AppClass/AppClass.h",
              __PRETTY_FUNCTION__, 0x134);
  }
  virtual CStoreInterface *CreateStore();          // 0x750b88
  virtual void SetupSprites();                     // 0x74fb94
  virtual void LoadFonts();                        // 0x74fb64
  virtual void Unknown32();                        // 0x750b8c

  const char *GetPlatform();                       // 0x74e4f8
  void StartRenderThread(void *context);           // 0x74e724
  void BeginFrame();                               // 0x74eb94
  void EndFrame();                                 // 0x74ec70
  void Quit();                                     // 0x74efc4
  void CreateNetwork(const SNetworkSettings &settings);  // 0x74f918
  CLegacyNetworkQueue *CreateNetworkQueue(const SNetworkSettings &settings);  // 0x750a44

  class CMemoryTracker *memoryTracker;             // +0xe0
  class CTimerTracker *timerTracker;
  void *unknownf0;
  int reachability;                                // +0xf8
  unsigned frame;
  unsigned nextReachabilityFrame;                  // +0x100
  bool unknown104, unknown105, unknown106;
  bool unmodified, sandboxed;                      // +0x107, no traces of a jailbreak were found
  bool unknown109, unknown10a, unknown10b, unknown10c, unknown10d, unknown10e;
  bool compactSprites;                             // +0x10f
  double maxStep;                                  // +0x110, s
  SVersion version;                                // +0x118
  std::string unknown138, unknown150;
  int unknown168;
  bool usesAssetBundles, active;                   // +0x16c
  boost::thread *renderThread;                     // +0x170
  boost::barrier *barrier;                         // for the render thread and the game's
  boost::mutex *drawing;                           // +0x180
};
