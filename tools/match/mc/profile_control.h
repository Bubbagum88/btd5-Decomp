// Saves the player's profile from time to time. CProfileControl, SaveThread, CSaveStarted, CSaveEnded and LocalSettings are in the
// binary, the other names are ours.
#pragma once
#include <vector>
#include <boost/thread/lock_types.hpp>
#include <boost/thread/mutex.hpp>
#include "file_system.h"
#include "game_event.h"

class CPlayerProfile;
class CProfile_CityState;
typedef CFileSystem CBaseFileIO;
typedef EventBus CEventManager;

class CProfileControl {
public:
  CProfileControl(CPlayerProfile *p)
      : profile(p), requested(false), saving(false), lastUpload(0), uploadInterval(300), urgency(0), intervalRead(false) {}
  void SaveNow(CBaseFileIO *files, CEventManager *bus);   // 0x7f5b30
  void Request(int u) {
    requested = true;
    urgency = std::max(urgency, u);
  }

private:
  void SaveThread(CBaseFileIO *files, CEventManager *bus, const std::string &path, CPlayerProfile *copy,
                  const std::vector<CProfile_CityState> &cities);   // 0x7f89dc
  double GetUploadInterval();       // 0x7f98f0

public:
  CPlayerProfile *profile;
  bool requested;                   // +0x8
  bool saving;                      // +0x9
  boost::mutex mutex;               // +0xc
  double lastUpload;                // +0x38, 0 = never
  double uploadInterval;            // +0x40, seconds
  int urgency;                      // +0x48, 2 and 3 = upload at once
  bool intervalRead;                // +0x4c
};

class CSaveStarted : public GameEvent {
public:
  virtual ~CSaveStarted() {}
};
class CSaveEnded : public GameEvent {
public:
  virtual ~CSaveEnded() {}
};

// sound.settings
struct LocalSettings {
  LocalSettings()
      : music(false), sounds(false), analyticsThrottle(0), lastDlcTime(0), savedCacheTestFile(false), edgeScroll(false),
        cameraKeys(true) {}
  bool Save(CFile *file) const;     // 0x7f9dc4
  bool music, sounds;
  std::string language;             // +0x8
  int analyticsThrottle;            // +0x20
  long lastDlcTime;                 // +0x28
  bool savedCacheTestFile, edgeScroll, cameraKeys;   // +0x30
};
