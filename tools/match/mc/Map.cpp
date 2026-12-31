// A track.
// MATCH 0x7b9a68 _ZN4CMapC2EP13BattleSystems
// MATCH 0x7b9ca8 _ZN4CMapD2Ev
// MATCH 0x7b9e6c _ZN4CMap11AddModifierEP16CMapMaskModifier
// MATCH 0x7b9e80 _ZNK4CMap4FitsEP10CBaseTowerPP16CMapMaskModifier
// MATCH 0x7b9f78 _ZNK4CMap4FitsERK5CVec2fbbbPP16CMapMaskModifier
// MATCH 0x7ba130 _ZNK4CMap4FitsERK9FloatRectbbbPP16CMapMaskModifier
// MATCH 0x7ba304 _ZNK4CMap9IsOutsideERK5CVec2f
// MATCH 0x7ba358 _ZN4CMap10DrawLayer8Ev
// MATCH 0x7ba384 _ZN4CMap10DrawLayer4Ev
// MATCH 0x7ba390 _ZN4CMap10DrawLayer2Ev
// MATCH 0x7ba39c _ZN4CMap10DrawLayer1Ev
// MATCH 0x7ba3cc _ZNK4CMap10KeepInsideERK5CVec2
// MATCH 0x7ba440 _ZNK4CMap9GetOriginEv
// MATCH 0x7ba44c _ZN4CMap4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiRK5CVec2b
// NEAR  0x7ba6a4 _ZNK4CMap9GetBoundsEv
// NEAR  0x7ba8a0 _ZN4CMap14LoadDefinitionER12CJSONWrapperib
// MATCH 0x7bab40 _ZN4CMap6UpdateERKf
// MATCH 0x7bab48 _ZN4CMap14RemoveModifierEP16CMapMaskModifier
// MATCH 0x7bab58 _ZN4CMap6GetGapEv
// MATCH 0x7bac34 _ZN4CMap13LoadModifiersER19JSON_PropertyReaderRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEEb
// MATCH 0x7bae88 _ZN4CMap11LoadMarkersER19JSON_PropertyReaderRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEE
// MATCH 0x7bbdec _ZN4CMap12LoadTexturesER19JSON_PropertyReaderRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEE
// MATCH 0x7bcd78 _ZNSt6__ndk16vectorIN4CMap6MarkerENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x7bcf18 _ZNSt6__ndk16vectorIN4CMap6MarkerENS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x7bbcc4 _ZN4CMap11LoadEffectsER19JSON_PropertyReaderRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEE
// MATCH 0x7bc07c _ZN4CMap10LoadTowersER19JSON_PropertyReaderRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEE
#include "bloon_manager.h"
#include "logger.h"
#include "map.h"
#include "math_helper.h"
#include "path_manager.h"
#include "status_effect.h"
#include "text_object.h"
#include "tower_manager.h"

CMap::CMap(BattleSystems *s)
    : systems(s), props(0), mask(0), effects(0) {
  mask = new CMapMask;
  props = new CPropManager;
  props->systems = s;
  music = "MCity_MvM.mp3";
}
CMap::~CMap() {
  if (props) {
    delete props;
    props = 0;
  }
  if (mask) {
    delete mask;
    mask = 0;
  }
}
void CMap::AddModifier(CMapMaskModifier *m) {
  if (m && mask) mask->AddModifier(m);
}

bool CMap::Fits(CBaseTower *t, CMapMaskModifier **on) const {
  if (t->isRound) {
    const CVec2 &at = t->GetPosition();
    float radius = t->GetRadius();
    TowerGround ground = t->GetGround();
    if (!Fits(at, radius, ground.land, t->inWater, ground.track, on)) return false;
  } else {
    PlaceRect p = t->GetPlace();
    FloatRect place(p.x, p.x + p.width, p.y, p.y + p.height);
    TowerGround ground = t->GetGround();
    if (!Fits(place, ground.land, t->inWater, ground.track, on)) return false;
  }
  return !systems->towers->IsTaken(t);
}
bool CMap::Fits(const CVec2 &at, float radius, bool land, bool water, bool track, CMapMaskModifier **on) const {
  CVec2 p = at / GetScreenSize().scale;
  float r = radius / GetScreenSize().scale;
  if (track) return mask->IsAny(p, r, kGroundTrack, on);
  if (land && water) return !mask->IsAny(p, r, kGroundBlocked, 0);
  if (IsOutside(p, r)) return false;
  if (water) {
    if (!mask->IsAll(p, r, kGroundWater, on)) return false;
  } else if (land) {
    if (mask->IsAny(p, r, kGroundWater, on)) return false;
  } else {
    return false;
  }
  return !mask->IsAny(p, r, kGroundBlocked, 0);
}
bool CMap::Fits(const FloatRect &place, bool land, bool water, bool track, CMapMaskModifier **on) const {
  FloatRect p(place.left / GetScreenSize().scale, place.right / GetScreenSize().scale,
              place.top / GetScreenSize().scale, place.bottom / GetScreenSize().scale);
  if (track) return mask->IsAny(p, kGroundTrack, on);
  if (land && water) return !mask->IsAny(p, kGroundBlocked, 0);
  if ((p.right >= bounds.right) | (p.left < bounds.left) | (p.top < bounds.top)) return false;
  if (p.bottom >= bounds.bottom) return false;
  if (water) {
    if (!mask->IsAll(p, kGroundWater, on)) return false;
  } else if (land) {
    CMapMaskModifier *m = 0;
    bool wet = mask->IsAny(p, kGroundWater, &m);
    if (on && !*on && m) *on = m;
    if (wet) return false;
  } else {
    return false;
  }
  return !mask->IsAny(p, kGroundBlocked, 0);
}
bool CMap::IsOutside(const CVec2 &at, float radius) const {
  if ((at.x + radius >= bounds.right) | (at.x - radius < bounds.left) | (at.y - radius < bounds.top)) return true;
  return at.y + radius >= bounds.bottom;
}

void CMap::DrawLayer8() {
  props->Draw(8);
  mask->Draw();
}
void CMap::DrawLayer4() { props->Draw(4); }
void CMap::DrawLayer2() { props->Draw(2); }
void CMap::DrawLayer1() {
  props->Draw(1);
  props->Draw(16);
}

static inline CVec2 ClampTo(const CVec2 &p, FloatRect b) {
  return CVec2(Clamp(p.x, b.left, b.right), Clamp(p.y, b.top, b.bottom));
}
CVec2 CMap::KeepInside(const CVec2 &at) const { return ClampTo(at, bounds); }
CVec2 CMap::GetOrigin() const { return mask->origin; }

bool CMap::Load(const std::string &n, int resumed, const CVec2 &offset, bool reversed) {
  name = n;
  CJSONWrapper json(systems->files);
  std::string folder = "Assets/JSON/LevelDefinitions/";
  bool ok = systems->paths->Load(folder + n, offset, reversed);
  if (!LoadMapMask(folder + n + ".mask", *mask, (CBaseFileIO *)systems->files)) ok = false;
  else mask->origin = offset;
  ok &= props->Load(n, offset);
  bounds = GetBounds();
  LoadDefinition(json, resumed, reversed);
  return ok;
}

FloatRect CMap::GetBounds() const {
  FloatRect b(GetScreenSize().device == 1 ? 0 : GetScreenSize().width / 2 - 240,
              GetScreenSize().device == 1 ? 445 : GetScreenSize().width / 2 + 240, 0, 320);
  if (GetScreenSize().device == 0 && GetScreenSize().width / GetScreenSize().scale >= GetScreenSize().wideWidth) {
    SSpriteInfo *hud = systems->textures->GetSpriteInfoPtr("in_game_hud", "side_hud_bg");
    float width = GetScreenSize().width - hud->width + GetGap();
    float left = fmaxf(mask->origin.x, 0);
    b = FloatRect(left, fminf(width, 480) + left, 0, 320);
  }
  return b;
}

void CMap::Update(const float &dt) { props->Unknown90f04c(dt); }
void CMap::RemoveModifier(CMapMaskModifier *m) {
  if (mask) mask->RemoveModifier(m);
}

float CMap::GetGap() {
  if (GetScreenSize().unknown60) {
    float gap = 48 - (GetScreenSize().width - 568) / 2;
    if ((GetScreenSize().unknown44 - GetScreenSize().width) / 2 < gap)
      gap = (GetScreenSize().unknown44 - GetScreenSize().width) / 2;
    return gap;
  }
  if (GetScreenSize().width > 568) return 48 - (GetScreenSize().width - 568) / 2;
  return 48;
}

void CMap::LoadDefinition(CJSONWrapper &json, int resumed, bool reversed) {
  json_spirit::mObject object = json.ReadObject("Assets/JSON/LevelDefinitions/" + name + ".map");
  JSON_PropertyReader reader;
  CBloonManager *bloons = systems->bloons;
  CPathManager *paths = systems->paths;
  reader.SetObject(object);
  int spawn = -1;
  try {
    if (reader.TryRead(spawn, "BossSpawn")) bloons->bossPath = paths->GetPath(spawn);
    else bloons->bossPath = paths->GetPath();
  } catch (const std::exception &) {  // the type is a guess
    bloons->bossPath = paths->GetPath();
  }
  LoadModifiers(reader, object, reversed);
  LoadMusic(reader, object);
  LoadMarkers(reader, object);
  LoadEffects(reader, object);
  LoadTextures(reader, object);
  if (!resumed) LoadTowers(reader, object);
}

void CMap::LoadModifiers(JSON_PropertyReader &reader, const json_spirit::mObject &object, bool reversed) {
  reader.SetObject(const_cast<json_spirit::mObject &>(object));
  json_spirit::mArray modifiers;
  if (reader.TryRead(modifiers, "Modifiers")) {
    CPathModifierFactory factory;
    for (size_t i = 0; i < modifiers.size(); ++i) {
      const json_spirit::mValue &element = modifiers[i];
      if (element.type() == json_spirit::obj_type) {
        IPathModifier *m = factory.Create(element.get_obj(), reversed);
        if (m) systems->paths->AddModifier(m);
      } else {
        Logger::Get().Log("Game/Objects/Maps/Map.cpp", __PRETTY_FUNCTION__, 0x194,
                          "Map modifiers array element %d is not an object", i);
      }
    }
  }
}

void CMap::LoadMarkers(JSON_PropertyReader &reader, const json_spirit::mObject &object) {
  CVec2 origin = GetOrigin();
  reader.SetObject(const_cast<json_spirit::mObject &>(object));
  json_spirit::mArray rows;
  if (GetScreenSize().device == 1) {
    if (!reader.TryRead(rows, "ipadEntryMarkers")) reader.TryRead(rows, "entryMarkers");
  } else {
    reader.TryRead(rows, "entryMarkers");
  }
  for (unsigned i = 0; i < rows.size(); ++i) {
    reader.SetArray(rows);
    json_spirit::mArray row;
    reader.ReadElementValue(row, i);
    reader.SetArray(row);
    std::vector<double> at;
    float angle = 0;
    reader.ReadElementValue(at, 0);
    reader.ReadElementValue(angle, 1);
    markers.push_back(Marker(CVec2(origin.x + (float)at[0], origin.y + (float)at[1]), angle));
  }

  reader.SetObject(const_cast<json_spirit::mObject &>(object));
  json_spirit::mArray reverseRows;
  if (GetScreenSize().device == 1) {
    if (!reader.TryRead(reverseRows, "ipadReverseEntryMarkers")) reader.TryRead(reverseRows, "reverseEntryMarkers");
  } else {
    reader.TryRead(reverseRows, "reverseEntryMarkers");
  }
  for (unsigned i = 0; i < reverseRows.size(); ++i) {
    reader.SetArray(reverseRows);
    json_spirit::mArray row;
    reader.ReadElementValue(row, i);
    reader.SetArray(row);
    std::vector<double> at;
    float angle = 0;
    reader.ReadElementValue(at, 0);
    reader.ReadElementValue(angle, 1);
    reverseMarkers.push_back(Marker(CVec2(origin.x + (float)at[0], origin.y + (float)at[1]), angle));
  }

  reader.SetObject(const_cast<json_spirit::mObject &>(object));
  json_spirit::mArray ftRows;
  if (reader.TryRead(ftRows, "FTentryMarkers")) {
    for (unsigned i = 0; i < ftRows.size(); ++i) {
      reader.SetArray(ftRows);
      json_spirit::mArray row;
      reader.ReadElementValue(row, i);
      reader.SetArray(row);
      std::vector<double> at;
      float angle = 0;
      reader.ReadElementValue(at, 0);
      reader.ReadElementValue(angle, 1);
      ftMarkers.push_back(Marker(CVec2(origin.x + (float)at[0], origin.y + (float)at[1]), angle));
    }
  } else {
    ftMarkers = markers;
  }

  reader.SetObject(const_cast<json_spirit::mObject &>(object));
  json_spirit::mArray ftReverseRows;
  if (reader.TryRead(ftReverseRows, "FTreverseEntryMarkers")) {
    for (unsigned i = 0; i < ftReverseRows.size(); ++i) {
      reader.SetArray(ftReverseRows);
      json_spirit::mArray row;
      reader.ReadElementValue(row, i);
      reader.SetArray(row);
      std::vector<double> at;
      float angle = 0;
      reader.ReadElementValue(at, 0);
      reader.ReadElementValue(angle, 1);
      ftReverseMarkers.push_back(Marker(CVec2(origin.x + (float)at[0], origin.y + (float)at[1]), angle));
    }
  } else {
    ftReverseMarkers = reverseMarkers;
  }
}

void CMap::LoadTextures(JSON_PropertyReader &reader, const json_spirit::mObject &object) {
  reader.SetObject(const_cast<json_spirit::mObject &>(object));
  json_spirit::mArray names;
  if (reader.TryRead(names, "ExtraTextures")) {
    for (unsigned i = 0; i < names.size(); ++i) {
      reader.SetArray(names);
      std::string texture;
      reader.ReadElementValue(texture, i);
      textures.push_back(texture);
    }
  }
}

namespace {
const std::string kEffects[] = {"Fireworks"};
}
void CMap::LoadEffects(JSON_PropertyReader &reader, const json_spirit::mObject &object) {
  reader.SetObject(object);
  CFlagStringConvertor names;
  names.RegisterCategory(0, kEffects, 1, CFlagStringConvertor::kFlags);
  reader.TryRead(effects, "Effects", names, 0);
}

// The towers that stand on the map from the start of a new game.
void CMap::LoadTowers(JSON_PropertyReader &reader, const json_spirit::mObject &object) {
  reader.SetObject(object);
  json_spirit::mObject start;
  if (!reader.TryRead(start, "OnNewGame")) return;
  reader.SetObject(start);
  json_spirit::mArray towers;
  if (!reader.TryRead(towers, "Towers")) return;
  for (unsigned i = 0; i < towers.size(); ++i) {
    reader.SetArray(towers);
    json_spirit::mObject one;
    reader.ReadElement(one, i);
    reader.SetObject(one);
    std::string type;
    reader.Read(type, "Type");
    std::vector<double> position;
    reader.Read(position, "Position");
    float rotation = 0;
    reader.TryRead(rotation, "Rotation");
    std::vector<int> upgrades;
    reader.Read(upgrades, "Upgrades");
    unsigned long round = 0;
    reader.TryRead(round, "RoundToUnlock");
    std::string text;
    reader.TryRead(text, "ChildText");

    systems->towerTypes->side = 0;
    CBaseTower *t = systems->towerTypes->Make(type + ".tower");
    t->MoveTo(CVec2((float)position[0] + mask->origin.x, (float)position[1] + mask->origin.y));
    if (rotation != 0) {
      t->SetAngle(rotation);
      t->SetMuzzleAngle(ToRadians(rotation));
    }
    t->unknown125 = false;
    t->roundToUnlock = round;
    for (int n = 0; n < upgrades[0]; ++n) systems->towers->Upgrade(t, 0, false);
    for (int n = 0; n < upgrades[1]; ++n) systems->towers->Upgrade(t, 1, false);
    t->SetShadow(CColour(0, 0, 0, 0x40));
    systems->towers->Add(t);
    if (!text.empty())
      t->sprite->AddChild(new CTextObject(CVec2(static_cast<const CVec2 &>(CVec2(6, 7))),
                                          systems->fonts->Get("oetztype_24_black_stroke"), text));
  }
}
