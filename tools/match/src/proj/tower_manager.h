// The towers of a battle, and the aircraft, which are towers too. Class names are in the binary,
// member names are ours.
#pragma once
#include "aircraft.h"
#include "path.h"
#include <algorithm>

template <class T> class ObjectManager {
public:
  ObjectManager() : systems(0) {}
  virtual ~ObjectManager() { ObjectManager<T>::Clear(); }
  virtual void Add(T object) { objects.push_back(object); }
  virtual void Remove(T object) {
    typename std::vector<T>::iterator i = std::find(objects.begin(), objects.end(), object);
    if (i != objects.end()) objects.erase(i);
  }
  virtual void Clear() {
    for (typename std::vector<T>::iterator i = objects.begin(); i != objects.end(); ++i) {
      if (*i) {
        delete *i;
        *i = 0;
      }
    }
    objects.clear();
  }
  virtual void Update(const float &dt) {
    for (typename std::vector<T>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->Update(dt);
  }
  virtual void Draw() {
    for (typename std::vector<T>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->Draw();
  }
  virtual void SetSystems(BattleSystems *s) { systems = s; }

  std::vector<T> objects;     // +0x8
  BattleSystems *systems;     // +0x20
};

struct TouchEvent;
class CTowerManager : public ObjectManager<CBaseTower *> {
public:
  CTowerManager();                                 // 0x387dac
  virtual void Add(CBaseTower *t);                 // 0x43ed64
  virtual void Clear();                            // 0x43fa68
  virtual void Update(const float &dt);            // 0x4403dc
  virtual void Draw();                             // 0x43fbbc
  virtual void AddPassive(CBaseTower *t);          // 0x43f594
  virtual void vf9();                              // 0x43f6a4
  virtual void vf10();                             // 0x440abc
  virtual void vf11();                             // 0x4419f8
  virtual void OnTouch(void *unknown, const TouchEvent &event);  // slot 12
  CBaseTower *Find(int id);                        // 0x440a60

  std::vector<CBaseTower *> passive;  // +0x28, not in play yet
  std::vector<CBaseTower *> later;    // +0x40
  struct ToCome {
    float time;
    CBaseTower *tower;
  };
  std::vector<ToCome> toCome;         // +0x58
  bool showsTimers;                   // +0x70
  std::vector<CBaseTower *> all;      // +0x78
  CTowerTargetingFilter filter;       // +0x90
  char padc8[0x28];
};

class CAircraftManager : public CTowerManager {
public:
  CAircraftManager();
  virtual ~CAircraftManager();
  virtual void Add(CBaseTower *t);
  virtual void AddPassive(CBaseTower *t);
  virtual void OnTouch(void *unknown, const TouchEvent &event);
  void AddShapes();
  void AddAllPassive();
  CPath *MakePath();

  CSparseGraph shapes;                // +0xf0, of the paths: a figure eight and a circle
};
class CTowerFactory {
public:
  CBaseTower *Make(std::string type, int side);    // 0x3e2730
};
