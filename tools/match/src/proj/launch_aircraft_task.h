#pragma once
#include "tower_manager.h"

class CLaunchAircraftTask : public CWeaponTask {
public:
  CLaunchAircraftTask(CWeaponFactory *w);          // 0x5740b4
  virtual ~CLaunchAircraftTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  void End();
  void Launch(CAircraft *a);
  void FireChildren(CBloon *bloon, Vec2 at, Vec2 direction);
  void MakePath(SGraphNode &p);

  std::string type;                   // +0x1a0
  Vec2 place;                         // +0x1b8
  bool atPlace;                       // +0x1c0, else where the shot starts
  int path;                           // +0x1c4
  bool spreads;                       // +0x1c8, evenly on the path with those that fly already
  bool reloads;                       // +0x1c9
  struct Area {
    Vec2 x, y;                        // from, to
  };
  std::vector<Area> points;           // +0x1d0, a path through a random point of each
  bool ownPath;                       // +0x1e8
  int most;                           // +0x1ec, at once, -1 = no limit
  bool homing;                        // +0x1f0
  boost::random::minstd_rand0 random;           // +0x1f4, seeds the aircraft
};

// Notes for crash reports.
class CCrashLog {
public:
  static CCrashLog *Get();                         // 0x770200
  void Set(const std::string &key, const std::string &value);  // 0x770ac4
};
class StringHelper {
public:
  template <class T> static std::string Format(const std::string &format, T value);
};
