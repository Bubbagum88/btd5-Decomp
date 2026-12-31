// CMap: a track, with where towers can stand on it.
// MATCH 0x455bc8 _GLOBAL__sub_I_Map.cpp
// MATCH 0x456194 _ZN4CMapC2EP19CGameSystemPointers
// MATCH 0x4562ec _ZN4CMapD2Ev
// MATCH 0x4563a0 _ZN4CMap11AddModifierEP16CMapMaskModifier
// MATCH 0x4563b4 _ZNK4CMap4FitsEP10CBaseTowerPP16CMapMaskModifier
// MATCH 0x456480 _ZNK4CMap4FitsERK4Vec2fbbbPP16CMapMaskModifier
// MATCH 0x456700 _ZNK4CMap4FitsERK9FloatRectbbbPP16CMapMaskModifier
// NEAR  0x4569b4 _ZNK4CMap9IsOutsideERK4Vec2f
// MATCH 0x4569f8 _ZNK4CMap9IsOnWaterEP10CBaseTowerPP16CMapMaskModifier
// MATCH 0x456b14 _ZN4CMap10DrawLayer8Ev
// MATCH 0x456b34 _ZN4CMap10DrawLayer4Ev
// MATCH 0x456b40 _ZN4CMap10DrawLayer2Ev
// MATCH 0x456b4c _ZN4CMap10DrawLayer1Ev
// MATCH 0x456b70 _ZNK4CMap10KeepInsideERK4Vec2
// MATCH 0x456bd8 _ZNK4CMap9GetOriginEv
// MATCH 0x456be4 _ZN4CMap4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiRK4Vec2bb
// MATCH 0x456e60 _ZNK4CMap9GetBoundsEv
// MATCH 0x457020 _ZN4CMap14LoadDefinitionER12CJSONWrapperibRK4Vec2
// MATCH 0x4574c4 _ZN4CMap6UpdateEv
// MATCH 0x4574cc _ZN4CMap14RemoveModifierEP16CMapMaskModifier
// MATCH 0x4574dc _ZN4CMap6GetGapEv
// MATCH 0x4575b8 _ZN4CMap13LoadModifiersER19JSON_PropertyReaderRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEEb
// MATCH 0x4577d0 _ZN4CMap11LoadMarkersER19JSON_PropertyReaderRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEE
// MATCH 0x4584a8 _ZN4CMap10LoadTowersER19JSON_PropertyReaderRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEERK4Vec2
// MATCH 0x458aac _ZN4CMap12GetSideScaleEf
// MATCH 0x458b0c _ZNSt6__ndk16vectorIN4CMap6MarkerENS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x39d940 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorISW_EEEEPvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1U_T2_NS3_5bool_ILb0EEET3_PT_PT0_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/effect_names.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "../loaders/json_read.h"
#include "../loaders/name_tables.h"
#include "map.h"
#include "screen.h"
#include "systems.h"

namespace Math {
float ClampFloat(const float &v, const float &low, const float &high);  // 0x821dcc
}
class CTextureManager {
public:
  struct SpriteInfo { char pad0[0x28]; float width; };
  SpriteInfo *GetSpriteInfoPtr(const std::string &sheet, const std::string &name);
};

CMap::CMap(CGameSystemPointers *s)
    : systems(s), props(0), mask(0), effects(0) {
  mask = new CMapMask;
  props = new CPropManager;
  props->systems = s;
  music = "main.mp3";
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
    if (!Fits(t->GetPosition(), t->radius, t->onLand, t->onWater, t->onTrack, on)) return false;
  } else {
    PlaceRect p = t->GetPlace();
    if (!Fits(FloatRect(p.x, p.x + p.width, p.y, p.y + p.height), t->onLand, t->onWater, t->onTrack, on)) return false;
  }
  return !systems->towers->IsTaken(t);
}
bool CMap::Fits(const Vec2 &at, float radius, bool land, bool water, bool track, CMapMaskModifier **on) const {
  Vec2 p = at / GetScreenSize().scale;
  float r = radius / GetScreenSize().scale;
  if (track) return mask->IsAny(p, r, kGroundTrack, on);
  if (!(land && water)) {
    if (IsOutside(p, r)) return false;
    if (!systems->rules->waterTowerCrucible) {
      if (water) {
        if (!mask->IsAll(p, r, kGroundWater, on)) return false;
      } else if (land) {
        if (mask->IsAny(p, r, kGroundWater, on)) return false;
      } else {
        return false;
      }
    } else if (land) {
      if (mask->IsAll(p, r, kGroundWater, on)) {
        // In the water crucible only so many towers that use it fit close to each other.
        std::vector<CBaseTower *> near;
        systems->towers->FindInCircle(p, systems->rules->crucibleRangeCheck, near);
        unsigned count = 0;
        std::vector<CBaseTower *>::iterator i = near.begin();
        for (; i != near.end(); ++i)
          if ((*i)->usesCrucible && ++count >= systems->rules->crucibleLimit) break;
        if (i != near.end()) return false;
      } else if (mask->IsAny(p, r, kGroundWater, on)) {
        return false;
      }
    } else {
      return false;
    }
  }
  return !mask->IsAny(p, r, kGroundBlocked, 0);
}
bool CMap::Fits(const FloatRect &place, bool land, bool water, bool track, CMapMaskModifier **on) const {
  FloatRect p(place.left / GetScreenSize().scale, place.right / GetScreenSize().scale,
              place.top / GetScreenSize().scale, place.bottom / GetScreenSize().scale);
  if (track) return mask->IsAny(p, kGroundTrack, on);
  if (!(land && water)) {
    if (p.left < bounds.left || p.top < bounds.top || p.right >= bounds.right || p.bottom >= bounds.bottom) return false;
    if (!systems->rules->waterTowerCrucible) {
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
    } else if (land) {
      if (mask->IsAll(p, kGroundWater, on)) {
        float x = p.left, y = p.top;
        Vec2 half((p.right - x) * 0.5f, (p.bottom - y) * 0.5f);
        std::vector<CBaseTower *> near;
        systems->towers->FindInCircle(Vec2(x + half.x, y + half.y), systems->rules->crucibleRangeCheck, near);
        unsigned count = 0;
        std::vector<CBaseTower *>::iterator i = near.begin();
        for (; i != near.end(); ++i)
          if ((*i)->usesCrucible && ++count >= systems->rules->crucibleLimit) break;
        if (i != near.end()) return false;
      } else {
        CMapMaskModifier *m = 0;
        bool wet = mask->IsAny(p, kGroundWater, &m);
        if (on && !*on && m) *on = m;
        if (wet) return false;
      }
    } else {
      return false;
    }
  }
  return !mask->IsAny(p, kGroundBlocked, 0);
}
bool CMap::IsOutside(const Vec2 &at, float radius) const {
  if ((at.x - radius < bounds.left) | (at.y - radius < bounds.top) | (at.x + radius >= bounds.right)) return true;
  return at.y + radius >= bounds.bottom;
}
bool CMap::IsOnWater(CBaseTower *t, CMapMaskModifier **on) const {
  if (t->isRound) {
    Vec2 p = t->GetPosition() / GetScreenSize().scale;
    float r = t->radius / GetScreenSize().scale;
    return mask->IsAll(p, r, kGroundWater, on);
  }
  PlaceRect p = t->GetPlace();
  FloatRect whole(p.x, p.x + p.width, p.y, p.y + p.height);
  FloatRect place(whole.left / GetScreenSize().scale, whole.right / GetScreenSize().scale,
                  whole.top / GetScreenSize().scale, whole.bottom / GetScreenSize().scale);
  return mask->IsAll(place, kGroundWater, on);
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

static inline Vec2 ClampTo(const Vec2 &p, FloatRect b) {
  return Vec2(Math::ClampFloat(p.x, b.left, b.right), Math::ClampFloat(p.y, b.top, b.bottom));
}
Vec2 CMap::KeepInside(const Vec2 &at) const { return ClampTo(at, bounds); }
Vec2 CMap::GetOrigin() const { return mask->origin; }

bool CMap::Load(const std::string &n, int resumed, const Vec2 &offset, bool reversed, bool unknown) {
  name = n;
  CJSONWrapper json(systems->files);
  std::string folder = "Assets/JSON/LevelDefinitions/" + n + "/";
  bool ok = systems->paths->Load(folder + n, offset, reversed, unknown);
  if (!CMapMaskHelper::Load(folder + n + ".mask", *mask, (CBaseFileIO *)systems->files)) ok = false;
  else mask->origin = offset;
  bool loaded = props->Load(n, offset);
  bounds = GetBounds();
  LoadDefinition(json, resumed, reversed, offset);
  return ok && loaded;
}

FloatRect CMap::GetBounds() const {
  FloatRect b(GetScreenSize().width / 2 - 240.f, GetScreenSize().width / 2 + 240.f, 0, 320);
  if (GetScreenSize().device == 0 && GetScreenSize().width / GetScreenSize().scale >= GetScreenSize().wideWidth) {
    CTextureManager::SpriteInfo *hud = systems->textures->GetSpriteInfoPtr("in_game_hud", "side_hud_bg");
    float width = GetScreenSize().width - hud->width + GetGap();
    float left = fmaxf(mask->origin.x, 0);
    b = FloatRect(left, fminf(width, 480) + left, 0, 320);
  }
  return b;
}

void CMap::Update() { props->Update(); }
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

static void LoadEffects(JSON_PropertyReader &reader, const json_spirit::mObject &object, unsigned &effects) {
  reader.SetObject(object);
  CFlagStringConvertor names;
  names.RegisterCategory(0, kEffectNames, 3, CFlagStringConvertor::kFlags);
  reader.TryRead(effects, "Effects", names, 0);
}

void CMap::LoadDefinition(CJSONWrapper &json, int resumed, bool reversed, const Vec2 &offset) {
  json_spirit::mObject object = json.ReadObject("Assets/JSON/LevelDefinitions/" + name + "/" + name + ".map");
  JSON_PropertyReader reader;
  CBloonManager *bloons = systems->bloons;
  CPathManager *paths = systems->paths;
  try {
    reader.SetObject(object);
    int spawn = -1;
    if (reader.TryRead(spawn, "BossSpawn")) bloons->bossPath = paths->GetPath(spawn, -1, true);
    else bloons->bossPath = paths->GetPath();
  } catch (const std::exception &) {  // the type is a guess
    bloons->bossPath = paths->GetPath();
  }
  LoadModifiers(reader, object, reversed);
  LoadMusic(reader, object);
  LoadMarkers(reader, object);
  LoadEffects(reader, object, effects);
  if (!resumed) LoadTowers(reader, object, offset);
}

void CMap::LoadModifiers(JSON_PropertyReader &reader, const json_spirit::mObject &object, bool reversed) {
  reader.SetObject(object);
  json_spirit::mArray modifiers;
  if (reader.TryRead(modifiers, "Modifiers")) {
    CPathModifierFactory factory;
    for (size_t i = 0; i < modifiers.size(); ++i) {
      json_spirit::mValue &element = modifiers[i];
      if (element.type() == json_spirit::obj_type) {
        json_spirit::mObject &o = element.get_obj();
        IPathModifier *m = factory.Create(o, reversed);
        if (m) systems->paths->AddModifier(m);
      } else {
        Logger::Get().Log("Game/Objects/Maps/Map.cpp", __PRETTY_FUNCTION__, 0x1f6,
                          "Map modifiers array element %d is not an object", (int)i);
      }
    }
  }
}

void CMap::LoadMarkers(JSON_PropertyReader &reader, const json_spirit::mObject &object) {
  Vec2 origin = mask->origin;

  reader.SetObject(object);
  json_spirit::mArray rows;
  reader.TryRead(rows, "entryMarkers");
  for (unsigned i = 0; i < rows.size(); ++i) {
    reader.SetArray(rows);
    json_spirit::mArray row;
    reader.ReadElement(row, i);
    reader.SetArray(row);
    std::vector<double> at;
    float angle = 0;
    reader.ReadElement(at, 0);
    reader.ReadElement(angle, 1);
    markers.push_back(Marker(Vec2(at[0] + mask->origin.x, at[1] + mask->origin.y), angle));
  }

  reader.SetObject(object);
  json_spirit::mArray reverseRows;
  reader.TryRead(reverseRows, "reverseEntryMarkers");
  for (unsigned i = 0; i < reverseRows.size(); ++i) {
    reader.SetArray(reverseRows);
    json_spirit::mArray row;
    reader.ReadElement(row, i);
    reader.SetArray(row);
    std::vector<double> at;
    float angle = 0;
    reader.ReadElement(at, 0);
    reader.ReadElement(angle, 1);
    reverseMarkers.push_back(Marker(Vec2(at[0] + origin.x, at[1] + origin.y), angle));
  }

  reader.SetObject(object);
  json_spirit::mArray ftRows;
  if (reader.TryRead(ftRows, "FTentryMarkers")) {
    for (unsigned i = 0; i < ftRows.size(); ++i) {
      reader.SetArray(ftRows);
      json_spirit::mArray row;
      reader.ReadElement(row, i);
      reader.SetArray(row);
      std::vector<double> at;
      float angle = 0;
      reader.ReadElement(at, 0);
      reader.ReadElement(angle, 1);
      ftMarkers.push_back(Marker(Vec2(at[0] + origin.x, at[1] + origin.y), angle));
    }
  } else {
    ftMarkers = markers;
  }

  reader.SetObject(object);
  json_spirit::mArray ftReverseRows;
  if (reader.TryRead(ftReverseRows, "FTreverseEntryMarkers")) {
    for (unsigned i = 0; i < ftReverseRows.size(); ++i) {
      reader.SetArray(ftReverseRows);
      json_spirit::mArray row;
      reader.ReadElement(row, i);
      reader.SetArray(row);
      std::vector<double> at;
      float angle = 0;
      reader.ReadElement(at, 0);
      reader.ReadElement(angle, 1);
      ftReverseMarkers.push_back(Marker(Vec2(at[0] + origin.x, at[1] + origin.y), angle));
    }
  } else {
    ftReverseMarkers = reverseMarkers;
  }
}

// The towers that stand on the map from the start of a new game.
void CMap::LoadTowers(JSON_PropertyReader &reader, const json_spirit::mObject &object, const Vec2 &offset) {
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
    std::vector<int> upgrades;
    reader.Read(upgrades, "Upgrades");
    CBaseTower *t = systems->towerFactory->Make(type + ".tower", 0);
    t->MoveTo(Vec2(position[0], position[1]) + offset);
    t->unknown135 = false;
    for (unsigned n = 0; n < upgrades[0]; ++n) systems->towers->Upgrade(t, 0, false);
    for (unsigned n = 0; n < upgrades[1]; ++n) systems->towers->Upgrade(t, 1, false);
    t->SetShadow(CColour(0, 0, 0, 0x40));
    systems->towers->Add(t);
  }
}

float CMap::GetSideScale(float width) {
  if (GetScreenSize().unknown60) return (GetScreenSize().unknown44 - GetScreenSize().width) * 0.5f / width + 1;
  return 1;
}
