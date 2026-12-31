// A list of game objects that owns them. The class name is in the binary, member names are ours.
#pragma once
#include <algorithm>
#include <vector>

struct BattleSystems;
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
