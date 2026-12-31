// A track: where towers can stand, its props, its entrances. CMap and LoadModifiers are in the binary,
// the other names are ours.
#pragma once
#include "../loaders/json_wrapper.h"
#include "map_mask.h"

class CGameSystemPointers;
class CBaseFileIO;

// Draws the parts of a track. The first part of its layout only.
class CPropManager {
public:
  CPropManager();
  virtual ~CPropManager();
  void Draw(unsigned layers);                              // 0x55dd70
  bool Load(const std::string &name, const Vec2 &offset);  // 0x55e41c
  void Update();                                           // 0x55efe4

  char pad8[0x38];
  CGameSystemPointers *systems;                    // +0x40
  char pad48[0x70];
};

class CMapMaskHelper {
public:
  static const bool Load(const std::string &name, CMapMask &mask, CBaseFileIO *files);  // 0x556418
};

class CMap {
public:
  // An arrow that shows where bloons enter.
  struct Marker {
    Marker(const Vec2 &p, float a) : at(p), angle(a) {}
    Vec2 at;
    float angle;
  };
  CMap(CGameSystemPointers *s);                    // 0x456194
  ~CMap();                                         // 0x4562ec
  void AddModifier(CMapMaskModifier *m);           // 0x4563a0
  // Whether the tower can stand where it is. `on` gets what it stands on.
  bool Fits(CBaseTower *t, CMapMaskModifier **on) const;  // 0x4563b4
  bool Fits(const Vec2 &at, float radius, bool land, bool water, bool track, CMapMaskModifier **on) const;  // 0x456480
  bool Fits(const FloatRect &place, bool land, bool water, bool track, CMapMaskModifier **on) const;        // 0x456700
  bool IsOutside(const Vec2 &at, float radius) const;  // 0x4569b4
  bool IsOnWater(CBaseTower *t, CMapMaskModifier **on) const;  // 0x4569f8
  void DrawLayer8();                               // 0x456b14
  void DrawLayer4();                               // 0x456b34
  void DrawLayer2();                               // 0x456b40
  void DrawLayer1();                               // 0x456b4c, and 16
  Vec2 KeepInside(const Vec2 &at) const;           // 0x456b70
  Vec2 GetOrigin() const;                          // 0x456bd8
  bool Load(const std::string &name, int resumed, const Vec2 &offset, bool reversed, bool unknown);  // 0x456be4
  FloatRect GetBounds() const;                     // 0x456e60
  void Update();                                   // 0x4574c4
  void RemoveModifier(CMapMaskModifier *m);        // 0x4574cc
  static float GetGap();                           // 0x4574dc
  static float GetSideScale(float width);          // 0x458aac, name guessed

private:
  void LoadDefinition(CJSONWrapper &json, int resumed, bool reversed, const Vec2 &offset);  // 0x457020
  void LoadModifiers(JSON_PropertyReader &reader, const json_spirit::mObject &object, bool reversed);  // 0x4575b8
  void LoadMarkers(JSON_PropertyReader &reader, const json_spirit::mObject &object);   // 0x4577d0
  void LoadMusic(JSON_PropertyReader &reader, const json_spirit::mObject &object) {
    reader.SetObject(object);
    reader.TryRead(music, "Music");
  }
  void LoadTowers(JSON_PropertyReader &reader, const json_spirit::mObject &object, const Vec2 &offset);  // 0x4584a8

  std::string name;
  std::string music;                               // +0x18
  CGameSystemPointers *systems;                    // +0x30
  CPropManager *props;                             // +0x38
  CMapMask *mask;                                  // +0x40
  FloatRect bounds;                                // +0x48
  std::vector<Marker> markers, reverseMarkers;     // +0x58
  std::vector<Marker> ftMarkers, ftReverseMarkers;  // +0x88
  unsigned effects;                                // +0xb8
};
