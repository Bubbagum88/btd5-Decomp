// BTD5
// MATCH 0x853f18 __cxx_global_array_dtor
// MATCH 0x85403c __cxx_global_array_dtor.25
// MATCH 0x39c2cc _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_ED2Ev
// MATCH 0x39c300 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISJ_EERKT_
// MATCH 0x3a7f28 _ZNSt6__ndk112__deque_baseIPN4Json5ValueENS_9allocatorIS3_EEED2Ev
// MATCH 0x4aae90 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE4findIS7_EENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEERKT_
// MATCH 0x36edb4 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x3a7304 _ZN4Json6ReaderD2Ev
// MATCH 0x3a7ddc _ZNSt6__ndk112__deque_baseIN4Json6Reader9ErrorInfoENS_9allocatorIS3_EEE5clearEv
// MATCH 0x854160 _GLOBAL__sub_I_StageLoader.cpp
// MATCH 0x8543e0 _ZN12CStageLoaderC2Ev
// MATCH 0x8543e4 _ZN12CStageLoaderD2Ev
// MATCH 0x8543e8 _ZN12CStageLoader4LoadEP15CTextureManagerP11CBaseFileIORKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEESC_R15SCompoundSpriteb
// MATCH 0x8548cc _ZN12CStageLoader12LoadVersion1EP15CTextureManagerRKN4Json5ValueERKNSt6__ndk112basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEER15SCompoundSprite
// MATCH 0x856a44 _ZN12CStageLoader12LoadVersion2EP15CTextureManagerRKN4Json5ValueERKNSt6__ndk112basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEER15SCompoundSprite
// MATCH 0x858a40 _ZN12CStageObjectD2Ev
// MATCH 0x858a50 _ZN13CSpriteObjectD0Ev
// MATCH 0x858a74 _ZNK13CSpriteObject9HasSourceEv
// MATCH 0x858a84 _ZN12CStageObjectD0Ev
// MATCH 0x858a88 _ZN15CCompoundObjectD0Ev
// MATCH 0x858aac _ZNK15CCompoundObject9HasSourceEv
// MATCH 0x858abc _ZN9SKeyframeD2Ev
// MATCH 0x858acc _ZN9SKeyframeD0Ev
// MATCH 0x858af0 _ZNSt6__ndk16__sortIR16IsKeyframeBeforePP9SKeyframeEEvT0_S6_T_
// MATCH 0x85910c _ZNSt6__ndk17__sort3IR16IsKeyframeBeforePP9SKeyframeEEjT0_S6_S6_T_
// MATCH 0x859238 _ZNSt6__ndk17__sort5IR16IsKeyframeBeforePP9SKeyframeEEjT0_S6_S6_S6_S6_T_
// MATCH 0x85943c _ZNSt6__ndk127__insertion_sort_incompleteIR16IsKeyframeBeforePP9SKeyframeEEbT0_S6_T_
// Loads the JSON files of sprites made of parts. The names of the class, its functions and SCompoundSprite are in the binary, LoadVersion2
// and the members are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include <json/json.h>
#include <algorithm>
#include <cstring>
#include "assert_reporter.h"
#include "file_io.h"
#include "sprite.h"

class CStageLoader {
public:
  CStageLoader();
  ~CStageLoader();
  bool Load(CTextureManager *textures, CBaseFileIO *files, const std::string &folder, const std::string &name, SCompoundSprite &out, const bool unused);
private:
  void LoadVersion1(CTextureManager *textures, const Json::Value &root, const std::string &folder, SCompoundSprite &out);
  void LoadVersion2(CTextureManager *textures, const Json::Value &root, const std::string &folder, SCompoundSprite &out);
};

CStageLoader::CStageLoader() {}
CStageLoader::~CStageLoader() {}

bool CStageLoader::Load(CTextureManager *textures, CBaseFileIO *files, const std::string &folder, const std::string &name, SCompoundSprite &out,
                        const bool unused) {
  std::string path = folder + name;
  IFile *file = files->OpenFile(path, files->assets, OPEN_READ);
  if (!file) {
    NKAssertReporter::Instance().Report("Graphics/Management/StageLoader.cpp", __PRETTY_FUNCTION__, 38, "CStageLoader: Couldn't load file (%s)",
                                        path.c_str());
    return false;
  }
  std::string text;
  if (!file->ReadString(text)) {
    NKAssertReporter::Instance().Report("Graphics/Management/StageLoader.cpp", __PRETTY_FUNCTION__, 46,
                                        "CStageLoader:: Couldn't read string from file (%s)", path.c_str());
    return false;
  }
  delete file;
  Json::Value root;
  Json::Reader reader;
  bool ok = reader.parse(text, root);
  if (ok) {
    unsigned version = root["stageOptions"].get("Version", 0).asUInt();
    if (version == 1)      LoadVersion1(textures, root, folder, out);
    else
      LoadVersion2(textures, root, folder, out);
  }
  return ok;
}

// The alpha of a keyframe's colour. The original reaches it from the start of the keyframe, not from its colour; how it was written isn't known.
struct SKeyframeAlpha {
  char unknown0[0x2f];
  unsigned char alpha;
};

struct IsKeyframeBefore {
  bool operator()(const SKeyframe *a, const SKeyframe *b) const {
    if (a->time == b->time) return a->index < b->index;
    return a->time < b->time;
  }
};

void CStageLoader::LoadVersion1(CTextureManager *textures, const Json::Value &root, const std::string &folder, SCompoundSprite &out) {
  out.timeline = new CAnimationSystem(0);
  const Json::Value &options = root["stageOptions"];
  float length = options.get("StageLength", 20.0).asDouble();
  out.timeline->length = length;

  std::map<std::string, std::string> textureOf;
  const Json::Value &infos = options["SpriteInfo"];
  for (unsigned i = 0, n = infos.size(); i < n; ++i) {
    const Json::Value &info = infos[i];
    textureOf.insert(std::make_pair(info["SpriteInfo"].asString(), info["Texture"].asString()));
  }

  const Json::Value &actors = root["actors"];
  int count = actors.size();
  for (int i = 0; i < count; ++i) {
    const Json::Value &actor = actors[i];
    int type = actor.get("type", 1).asInt();
    int uid = actor.get("uid", 0).asInt();
    CStageObject *object = 0;
    switch (type) {
    case 1: {
      std::string sprite = actor.get("sprite", "").asString();
      size_t slash = sprite.rfind('/');
      if (slash != std::string::npos) sprite = std::string(sprite.begin() + slash + 1, sprite.end());
      std::string texture = textureOf.find(sprite)->second;
      CSpriteObject *o = new CSpriteObject();
      o->info = textures->GetSpriteInfoPtr(texture, sprite);
      out.texture = o->info->texture;
      object = o;
      break;
    }
    case 2: {
      std::string sprite = actor.get("sprite", "").asString();
      CCompoundObject *o = new CCompoundObject();
      std::string from = folder;
      size_t slash = sprite.rfind('/');
      if (slash != std::string::npos) {
        from = std::string(sprite.begin(), sprite.begin() + (slash + 1));
        sprite = std::string(sprite.begin() + (slash + 1), sprite.end());
      }
      o->def = textures->GetCompoundSprite(from, sprite, true);
      out.texture = o->def->texture;
      object = o;
      break;
    }
    }
    object->id = uid;
    const Json::Value position = actor.get("Position", "");
    object->position = Vec2(position[0u].asDouble(), position[1u].asDouble());
    const Json::Value scale = actor.get("Scale", "");
    object->scale = Vec2(scale[0u].asDouble(), scale[1u].asDouble());
    const Json::Value alignment = actor.get("Alignment", "");
    object->anchorX = alignment[0u].asInt();
    object->anchorY = alignment[1u].asInt();
    object->angle = actor.get("Angle", 0.0).asDouble();
    object->colour.Value() = actor.get("Colour", 0xffffffff).asUInt();
    object->colour.a = (int)(actor.get("Alpha", 0.0).asDouble() * 255.0);
    int flip = actor.get("Flip", 0).asInt();
    object->scale = Vec2(flip & 1 ? -object->scale.x : object->scale.x, flip & 2 ? -object->scale.y : object->scale.y);
    object->visible = actor.get("Shown", true).asBool();
    if (object->anchorX == 5 || object->anchorY == 5) {
      const Json::Value point = actor.get("Point", "");
      object->anchorAt = Vec2(point[0u].asDouble(), point[1u].asDouble());
    }
    out.parts.push_back(object);
  }

  const Json::Value &timelines = root["timelines"];
  count = timelines.size();
  for (unsigned i = 0; i < count; ++i) {
    const Json::Value &timeline = timelines[i];
    unsigned part = timeline.get("spriteuid", 0).asUInt();
    for (unsigned p = 0; p < out.parts.size(); ++p) {
      if (out.parts[p]->id == part) {
        part = p;
        break;
      }
    }
    tKeyframeVector *keys = new tKeyframeVector();
    const Json::Value &stage = timeline["stage"];
    unsigned n = stage.size();
    for (unsigned k = 0; k < n; ++k) {
      const Json::Value &at = stage[k];
      float time = at.get("Time", 0.0).asDouble();
      SKeyframe *key = new SKeyframe();
      key->index = k;
      key->values.angle = at.get("Angle", 0.0).asDouble();
      const Json::Value &position = at["Position"];
      key->values.position = Vec2(position[0u].asDouble(), position[1u].asDouble());
      const Json::Value &scale = at["Scale"];
      key->values.scale = Vec2(scale[0u].asDouble(), scale[1u].asDouble());
      const Json::Value &alignment = at["Alignment"];
      key->values.anchorX = alignment[0u].asInt();
      key->values.anchorY = alignment[1u].asInt();
      key->values.colour.Value() = at.get("Colour", 0xffffffff).asUInt();
      reinterpret_cast<SKeyframeAlpha *>(key)->alpha = (int)(at.get("Alpha", 1.0).asDouble() * 255.0);
      int flip = at.get("Flip", 0).asInt();
      key->values.scale = Vec2(flip & 1 ? -key->values.scale.x : key->values.scale.x, flip & 2 ? -key->values.scale.y : key->values.scale.y);
      key->values.visible = at.get("Shown", true).asBool();
      key->time = time;
      keys->push_back(key);
    }
    // One keyframe for each time.
    std::sort(keys->begin(), keys->end(), IsKeyframeBefore());
    for (size_t k = 0; keys->size() > k; ++k) {
      size_t next = k + 1;
      float time = (*keys)[k]->time;
      while (next < keys->size() && (*keys)[next]->time == time) {
        delete (*keys)[next];
        keys->erase(keys->begin() + next);
      }
      (*keys)[k]->index = k;
    }
    // What changes in the timeline.
    unsigned char flags = 0;
    for (size_t k = 1; k < keys->size(); ++k) {
      const SKeyframeValues &a = (*keys)[k - 1]->values, &b = (*keys)[k]->values;
      if (a.position != b.position) flags |= 1;
      if (a.scale != b.scale) flags |= 2;
      if (a.angle != b.angle) flags |= 4;
      if (a.anchorX != b.anchorX || a.anchorY != b.anchorY) flags |= CHANGES_ANCHORS;
      if (a.colour.Value() != b.colour.Value()) flags |= CHANGES_COLOUR;
      if (a.visible != b.visible) flags |= CHANGES_ONLY_VISIBLE;
    }
    for (size_t k = 0; k < keys->size(); ++k) (*keys)[k]->values.flags = flags;
    out.timeline->Add(part, keys);
  }
  if (const bool differ = actors.size() != timelines.size()) {
    NKAssertReporter::Instance().Report("Graphics/Management/StageLoader.cpp", __PRETTY_FUNCTION__, 598,
                                        "Actor/timeline list size mismatch: %d vs %d in JSON: '%s'.", actors.size(), timelines.size(),
                                        out.name.c_str());
  }

  const Json::Value &events = root["events"];
  count = events.size();
  for (unsigned i = 0; i < count; ++i) {
    const Json::Value &at = events[i];
    STimedEvent *event = new STimedEvent();
    float time = at.get("Time", 0.0).asDouble();
    event->type = at.get("Key", "").asString();
    event->name = at.get("String", "").asString();
    out.timeline->AddEvent(time, event);
  }

  const Json::Value &variables = root["customvariables"];
  count = variables.size();
  for (unsigned i = 0; i < count; ++i) {
    const Json::Value &from = variables[i];
    SCustomVariable *v = new SCustomVariable;
    v->name = from.get("VariableName", "").asString();
    if (v->name.empty()) v->name = from.get("Name", "").asString();
    v->type = from.get("ValueType", 0).asInt();
    if (v->type == 0) v->type = from.get("Type", 0).asInt();
    switch (v->type) {
    case SCustomVariable::FLOAT: v->f = from.get("Value", 0.0).asDouble(); break;
    case SCustomVariable::UNSIGNED: v->u = from.get("Value", 0).asUInt(); break;
    case SCustomVariable::INT: v->i = from.get("Value", 0).asInt(); break;
    case SCustomVariable::POINT: {
      Vec2 *point = new Vec2(0, 0);
      const Json::Value &value = from["Value"];
      point->x = value[0u].asDouble();
      point->y = value[1u].asDouble();
      v->point = point;
      break;
    }
    case SCustomVariable::UNSIGNEDS: {
      std::vector<unsigned> all;
      const Json::Value &value = from["Value"];
      for (unsigned k = 0; k < value.size(); ++k) all.push_back(value[k].asUInt());
      SCustomVariable::SArray<unsigned> *values = new SCustomVariable::SArray<unsigned>(all);
      v->unsigneds = values;
      break;
    }
    case SCustomVariable::FLOATS: {
      std::vector<float> all;
      const Json::Value &value = from["Value"];
      for (unsigned k = 0; k < value.size(); ++k) all.push_back(value[k].asDouble());
      SCustomVariable::SArray<float> *values = new SCustomVariable::SArray<float>(all);
      v->floats = values;
      break;
    }
    }
    out.timeline->AddVariable(v);
  }

  const Json::Value &alignment = root["Alignment"];
  if (!alignment.empty()) {
    out.anchorX = alignment[0u].asInt();
    out.anchorY = alignment[1u].asInt();
    if (out.anchorX == 5 || out.anchorY == 5) {
      const Json::Value point = root.get("Point", "");
      if (point.size() == 2) out.anchorAt = Vec2(point[0u].asDouble(), point[1u].asDouble());
    }
  }
}

void CStageLoader::LoadVersion2(CTextureManager *textures, const Json::Value &root, const std::string &folder, SCompoundSprite &out) {
  out.timeline = new CAnimationSystem(0);
  const Json::Value &options = root["stageOptions"];
  float length = options.get("StageLength", 20.0).asDouble();
  out.timeline->length = length;

  std::map<std::string, std::string> textureOf;
  const Json::Value &infos = options["SpriteInfo"];
  for (unsigned i = 0, n = infos.size(); i < n; ++i) {
    const Json::Value &info = infos[i];
    textureOf.insert(std::make_pair(info["SpriteInfo"].asString(), info["Texture"].asString()));
  }

  const Json::Value &actors = root["actors"];
  int count = actors.size();
  for (int i = 0; i < count; ++i) {
    const Json::Value &actor = actors[i];
    int type = actor.get("type", 1).asInt();
    int uid = actor.get("uid", 0).asInt();
    CStageObject *object = 0;
    switch (type) {
    case 1: {
      std::string sprite = actor.get("sprite", "").asString();
      size_t slash = sprite.rfind('/');
      if (slash != std::string::npos) sprite = std::string(sprite.begin() + slash + 1, sprite.end());
      std::string texture = textureOf.find(sprite)->second;
      CSpriteObject *o = new CSpriteObject();
      o->info = textures->GetSpriteInfoPtr(texture, sprite);
      out.texture = o->info->texture;
      object = o;
      break;
    }
    case 2: {
      std::string sprite = actor.get("sprite", "").asString();
      CCompoundObject *o = new CCompoundObject();
      std::string from = folder;
      size_t slash = sprite.rfind('/');
      if (slash != std::string::npos) {
        from = std::string(sprite.begin(), sprite.begin() + (slash + 1));
        sprite = std::string(sprite.begin() + (slash + 1), sprite.end());
      }
      o->def = textures->GetCompoundSprite(from, sprite, true);
      out.texture = o->def->texture;
      object = o;
      break;
    }
    }
    object->id = uid;
    const Json::Value position = actor.get("Position", "");
    object->position = Vec2(position[0u].asDouble(), position[1u].asDouble());
    const Json::Value scale = actor.get("Scale", "");
    object->scale = Vec2(scale[0u].asDouble(), scale[1u].asDouble());
    const Json::Value alignment = actor.get("Alignment", "");
    object->anchorX = alignment[0u].asInt();
    object->anchorY = alignment[1u].asInt();
    object->angle = actor.get("Angle", 0.0).asDouble();
    object->colour.Value() = 0xffffffff;
    object->colour.a = (int)(actor.get("Alpha", 0.0).asDouble() * 255.0);
    int flip = actor.get("Flip", 0).asInt();
    object->scale = Vec2(flip & 1 ? -object->scale.x : object->scale.x, flip & 2 ? -object->scale.y : object->scale.y);
    object->visible = actor.get("Shown", true).asBool();
    if (object->anchorX == 5 || object->anchorY == 5) {
      const Json::Value point = actor.get("Point", "");
      object->anchorAt = Vec2(point[0u].asDouble(), point[1u].asDouble());
    }
    out.parts.push_back(object);
  }

  const Json::Value &timelines = root["timelines"];
  count = timelines.size();
  for (unsigned i = 0; i < count; ++i) {
    const Json::Value &timeline = timelines[i];
    unsigned part = timeline.get("spriteuid", 0).asUInt();
    for (unsigned p = 0; p < out.parts.size(); ++p) {
      if (out.parts[p]->id == part) {
        part = p;
        break;
      }
    }
    tKeyframeVector *keys = new tKeyframeVector();
    const Json::Value &stage = timeline["stage"];
    unsigned n = stage.size();
    for (unsigned k = 0; k < n; ++k) {
      const Json::Value &at = stage[k];
      float time = at.get("Time", 0.0).asDouble();
      SKeyframe *key = new SKeyframe();
      key->index = k;
      key->values.angle = at.get("Angle", 0.0).asDouble();
      const Json::Value &position = at["Position"];
      key->values.position = Vec2(position[0u].asDouble(), position[1u].asDouble());
      const Json::Value &scale = at["Scale"];
      key->values.scale = Vec2(scale[0u].asDouble(), scale[1u].asDouble());
      const Json::Value &alignment = at["Alignment"];
      key->values.anchorX = alignment[0u].asInt();
      key->values.anchorY = alignment[1u].asInt();
      key->values.colour.Value() = 0xffffffff;
      reinterpret_cast<SKeyframeAlpha *>(key)->alpha = (int)(at.get("Alpha", 1.0).asDouble() * 255.0);
      int flip = at.get("Flip", 0).asInt();
      key->values.scale = Vec2(flip & 1 ? -key->values.scale.x : key->values.scale.x, flip & 2 ? -key->values.scale.y : key->values.scale.y);
      key->values.visible = at.get("Shown", true).asBool();
      key->time = time;
      keys->push_back(key);
    }
    // One keyframe for each time.
    std::sort(keys->begin(), keys->end(), IsKeyframeBefore());
    for (size_t k = 0; keys->size() > k; ++k) {
      size_t next = k + 1;
      float time = (*keys)[k]->time;
      while (next < keys->size() && (*keys)[next]->time == time) {
        delete (*keys)[next];
        keys->erase(keys->begin() + next);
      }
      (*keys)[k]->index = k;
    }
    // What changes in the timeline.
    unsigned char flags = 0;
    for (size_t k = 1; k < keys->size(); ++k) {
      const SKeyframeValues &a = (*keys)[k - 1]->values, &b = (*keys)[k]->values;
      if (a.position != b.position) flags |= 1;
      if (a.scale != b.scale) flags |= 2;
      if (a.angle != b.angle) flags |= 4;
      if (a.anchorX != b.anchorX || a.anchorY != b.anchorY) flags |= CHANGES_ANCHORS;
      if (a.colour.Value() != b.colour.Value()) flags |= CHANGES_COLOUR;
      if (a.visible != b.visible) flags |= CHANGES_ONLY_VISIBLE;
    }
    for (size_t k = 0; k < keys->size(); ++k) (*keys)[k]->values.flags = flags;
    out.timeline->Add(part, keys);
  }

  const Json::Value &events = root["events"];
  count = events.size();
  for (unsigned i = 0; i < count; ++i) {
    const Json::Value &at = events[i];
    STimedEvent *event = new STimedEvent();
    float time = at.get("Time", 0.0).asDouble();
    event->type = at.get("Key", "").asString();
    event->name = at.get("String", "").asString();
    out.timeline->AddEvent(time, event);
  }

  const Json::Value &variables = root["customvariables"];
  count = variables.size();
  for (unsigned i = 0; i < count; ++i) {
    const Json::Value &from = variables[i];
    SCustomVariable *v = new SCustomVariable;
    v->name = from.get("VariableName", "").asString();
    if (v->name.empty()) v->name = from.get("Name", "").asString();
    v->type = from.get("ValueType", 0).asInt();
    if (v->type == 0) v->type = from.get("Type", 0).asInt();
    switch (v->type) {
    case SCustomVariable::FLOAT: v->f = from.get("Value", 0.0).asDouble(); break;
    case SCustomVariable::UNSIGNED: v->u = from.get("Value", 0).asUInt(); break;
    case SCustomVariable::INT: v->i = from.get("Value", 0).asInt(); break;
    case SCustomVariable::POINT: {
      Vec2 *point = new Vec2(0, 0);
      const Json::Value &value = from["Value"];
      point->x = value[0u].asDouble();
      point->y = value[1u].asDouble();
      v->point = point;
      break;
    }
    case SCustomVariable::UNSIGNEDS: {
      std::vector<unsigned> all;
      const Json::Value &value = from["Value"];
      for (unsigned k = 0; k < value.size(); ++k) all.push_back(value[k].asUInt());
      SCustomVariable::SArray<unsigned> *values = new SCustomVariable::SArray<unsigned>(all);
      v->unsigneds = values;
      break;
    }
    case SCustomVariable::FLOATS: {
      std::vector<float> all;
      const Json::Value &value = from["Value"];
      for (unsigned k = 0; k < value.size(); ++k) all.push_back(value[k].asDouble());
      SCustomVariable::SArray<float> *values = new SCustomVariable::SArray<float>(all);
      v->floats = values;
      break;
    }
    }
    out.timeline->AddVariable(v);
  }

  const Json::Value &alignment = root["Alignment"];
  if (!alignment.empty()) {
    out.anchorX = alignment[0u].asInt();
    out.anchorY = alignment[1u].asInt();
    if (out.anchorX == 5 || out.anchorY == 5) {
      const Json::Value point = root.get("Point", "");
      if (point.size() == 2) out.anchorAt = Vec2(point[0u].asDouble(), point[1u].asDouble());
    }
  }
}
