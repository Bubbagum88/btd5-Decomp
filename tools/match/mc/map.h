// A track: where towers can stand, its props, its entrances. CMap and LoadModifiers are in the binary,
// the other names are ours.
#pragma once
#include "json_wrapper.h"
#include "map_mask.h"

struct BattleSystems;

// Draws the parts of a track. The first part of its layout only.
class CPropManager {
public:
  CPropManager();                                  // 0x90ddac
  virtual ~CPropManager();
  void Draw(unsigned layers);                      // 0x90e028
  bool Load(const std::string &name, const CVec2 &offset);  // 0x90e708
  void Unknown90f04c(const float &dt);

  char pad8[0x28];
  BattleSystems *systems;                          // +0x30
  char pad38[0x68];
};

class CMap {
public:
  // An arrow that shows where bloons enter.
  struct Marker {
    Marker(const CVec2 &p, float a) : at(p), angle(a) {}
    CVec2 at;
    float angle;
  };
  CMap(BattleSystems *s);                          // 0x7b9a68
  ~CMap();                                         // 0x7b9ca8
  void AddModifier(CMapMaskModifier *m);           // 0x7b9e6c
  // Whether the tower can stand where it is. `on` gets what it stands on.
  bool Fits(CBaseTower *t, CMapMaskModifier **on) const;  // 0x7b9e80
  bool Fits(const CVec2 &at, float radius, bool land, bool water, bool track, CMapMaskModifier **on) const;  // 0x7b9f78
  bool Fits(const FloatRect &place, bool land, bool water, bool track, CMapMaskModifier **on) const;        // 0x7ba130
  bool IsOutside(const CVec2 &at, float radius) const;  // 0x7ba304
  void DrawLayer8();                               // 0x7ba358
  void DrawLayer4();                               // 0x7ba384
  void DrawLayer2();                               // 0x7ba390
  void DrawLayer1();                               // 0x7ba39c, and 16
  CVec2 KeepInside(const CVec2 &at) const;           // 0x7ba3cc
  CVec2 GetOrigin() const;                          // 0x7ba440
  bool Load(const std::string &name, int resumed, const CVec2 &offset, bool reversed);  // 0x7ba44c
  FloatRect GetBounds() const;                     // 0x7ba6a4
  void Update(const float &dt);                     // 0x7bab40
  void RemoveModifier(CMapMaskModifier *m);        // 0x7bab48
  std::string GetName() const { return name; }
  const std::string &GetMusic() const { return music; }
  const FloatRect &GetRect() const { return bounds; }
  unsigned GetEffects() const { return effects; }
  static float GetGap();                           // 0x7bab58

private:
  void LoadDefinition(CJSONWrapper &json, int resumed, bool reversed);  // 0x7ba8a0
  void LoadModifiers(JSON_PropertyReader &reader, const json_spirit::mObject &object, bool reversed);  // 0x7bac34
  void LoadMusic(JSON_PropertyReader &reader, const json_spirit::mObject &object) {
    reader.SetObject(const_cast<json_spirit::mObject &>(object));
    reader.TryRead(music, "Music");
  }
  void LoadMarkers(JSON_PropertyReader &reader, const json_spirit::mObject &object);   // 0x7bae88
  void LoadEffects(JSON_PropertyReader &reader, const json_spirit::mObject &object);   // 0x7bbcc4
  void LoadTextures(JSON_PropertyReader &reader, const json_spirit::mObject &object);  // 0x7bbdec
  void LoadTowers(JSON_PropertyReader &reader, const json_spirit::mObject &object);    // 0x7bc07c

  std::string name;
  std::string music;                               // +0x18
  std::vector<std::string> textures;               // +0x30
  BattleSystems *systems;                          // +0x48
  CPropManager *props;                             // +0x50
  CMapMask *mask;                                  // +0x58
  FloatRect bounds;                                // +0x60
  std::vector<Marker> markers, reverseMarkers;     // +0x70
  std::vector<Marker> ftMarkers, ftReverseMarkers;  // +0xa0
  unsigned effects;                                // +0xd0
};
