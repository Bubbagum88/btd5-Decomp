// The systems that the boss event uses, as far as it does. Class names are in the binary, member names are ours.
#pragma once
#include <string>
#include "json_read.h"
#include "profile.h"
#include "boss_manager.h"

class IEvent {
public:
  virtual ~IEvent() {}
};
struct CBossUpdatedEvent : IEvent {};               // in the binary
class CEventManager {
public:
  void Dispatch(IEvent *event);                     // 0x799920
};
// Settings that the server sends for this version of the app.
class CSkuSettings {
public:
  static CSkuSettings *Get();                       // 0x80b760
  json_spirit::mValue GetValue(const std::string &name, bool inherit);  // 0x80b774
};
struct CBloonFactory {
  char pad0[0x80];
  CFlagStringConvertor names;                       // +0x80
};
struct CGameSystemPointers {
  char pad0[0x30];
  CFileSystem *files;                               // +0x30
  char pad38[0x80];
  CLoc *loc;                                        // +0xb8
  char padc0[8];
  CEventManager *events;                            // +0xc8
  char padd0[0x80];
  CBloonFactory *bloonTypes;                        // +0x150
  char pad158[0x28];
  CPlayerProfile *profile;                          // +0x180
  char pad188[0x28];
  class CGameScreen *screen;                        // +0x1b0, while a game runs
  char pad1b8[0x20];
  CBossManager *bosses;                             // +0x1d8
};
