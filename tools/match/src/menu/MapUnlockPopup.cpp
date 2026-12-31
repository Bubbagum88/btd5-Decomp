// CMapUnlockPopup: shows the maps and missions that were just unlocked, one page for each. CMapUnlockPopup and
// SMapUnlockBundleData are in the binary, the other names are ours.
// MATCH 0x688158 _GLOBAL__sub_I_MapUnlockPopup.cpp
// MATCH 0x6886a4 _ZN15CMapUnlockPopupC2EP19CGameSystemPointers
// MATCH 0x688734 _ZN15CMapUnlockPopupD2Ev
// MATCH 0x688738 _ZThn392_N15CMapUnlockPopupD1Ev
// MATCH 0x688740 _ZN15CMapUnlockPopupD0Ev
// MATCH 0x688758 _ZThn392_N15CMapUnlockPopupD0Ev
// MATCH 0x688774 _ZN15CMapUnlockPopup4DrawEv
// MATCH 0x688778 _ZN15CMapUnlockPopup4InitEP11IScreenData
// MATCH 0x688a34 _ZN15CMapUnlockPopup7AddMapsEP20SMapUnlockBundleData
// MATCH 0x689b30 _ZN15CMapUnlockPopup11UpdateInputERKf
// MATCH 0x689b34 _ZN15CMapUnlockPopup6UpdateERKf
// MATCH 0x689b38 _ZN15CMapUnlockPopup13GetTrackTextsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERS6_S9_R4Vec3Rj
// MATCH 0x68a318 _ZN15CMapUnlockPopup15GetMissionTextsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERS6_S9_
// MATCH 0x68a63c _ZN15CMapUnlockPopup6UninitEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../bloon/json_wrapper.h"
#include "../bloon/string_helper.h"
#include "../hud/animation_system.h"
#include "../hud/colour.h"
#include "../hud/font.h"
#include "../hud/text_object.h"
#include "base_unlock_popup.h"
#include "menu_systems.h"
#include "object_scroller_item.h"

// The same as in src/screen/track_selection.h (its headers can't be mixed with these).
struct SMapUnlock {
  SMapUnlock() { kind = 0; }
  int kind;                                        // 0 = map of the random missions, 1 = special mission, 2 = random mission
  std::string map;                                 // +0x8
};
struct SMapUnlockBundleData : public IScreenData {
  virtual ~SMapUnlockBundleData() {}               // 0x690484
  std::vector<SMapUnlock> maps;
};

extern const CColour kColourCode;                  // 0xb85218
extern const CColour kColourWhite;                 // 0xb85208, name is a guess

class CMapUnlockPopup : public CBaseUnlockPopup {
public:
  CMapUnlockPopup(CGameSystemPointers *systems);   // 0x6886a4
  virtual ~CMapUnlockPopup();                      // 0x688734
  virtual void Init(IScreenData *data);            // 0x688778
  virtual void Uninit();                           // 0x68a63c
  virtual void Update(const float &dt);            // 0x689b34
  virtual void UpdateInput(const float &dt);       // 0x689b30
  virtual void Draw();                             // 0x688774
  void AddMaps(SMapUnlockBundleData *data);        // 0x688a34, name is a guess
  // The name of a track, the name and colour of its pack, and the pack. From tracklist.json.
  void GetTrackTexts(const std::string &track, std::string &name, std::string &difficulty, Vec3 &colour, unsigned &pack);  // 0x689b38
  // Title and description of a special mission, from its .mode file.
  void GetMissionTexts(const std::string &mission, std::string &title, std::string &text);  // 0x68a318
};

CMapUnlockPopup::CMapUnlockPopup(CGameSystemPointers *systems) : CBaseUnlockPopup("MapUnlockPopup", systems) {}

CMapUnlockPopup::~CMapUnlockPopup() {}

void CMapUnlockPopup::Draw() { CBaseUnlockPopup::Draw(); }

void CMapUnlockPopup::Init(IScreenData *data) {
  SMapUnlockBundleData *bundle = static_cast<SMapUnlockBundleData *>(data);
  CBaseUnlockPopup::Init(data);
  StartUsingAsset(CAssetBag::eAssetType(0), "map_select");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_22_black_stroke");
  bool random = false, special = false;
  for (size_t i = 0; i < bundle->maps.size(); i++) {
    if (random && special) break;
    switch (bundle->maps[i].kind) {
      case 0:
        StartUsingAsset(CAssetBag::eAssetType(0), "random_mission_map_thumbs");
        random = true;
        break;
      case 1:
        StartUsingAsset(CAssetBag::eAssetType(0), "special_mission_map_thumbs");
        special = true;
        break;
    }
  }
  if (bundle->maps.size() > 1) AddArrows();
  SetTitle(0x95);
  AddMaps(bundle);
}

static const char *const kPackNames[] = {"Beginner", "Intermediate", "Advanced", "Expert", "Extreme"};

void CMapUnlockPopup::AddMaps(SMapUnlockBundleData *data) {
  boost::shared_ptr<CFont> titleFont = fonts->GetFont("oetztype_24_black_stroke");
  boost::shared_ptr<CFont> textFont = fonts->GetFont("oetztype_22_black_stroke");
  scroller = new CDynamicScroller(this, Vec2(0, 0), Vec2(CScreen::Instance()->width, CScreen::Instance()->height));
  scroller->SetCanScroll(false);
  scroller->doubleTaps = false;
  scroller->SetDirection(Vec2(scroller->GetScaledWidth() + 10, 0));
  scroller->SetLimit(CDynamicScroller::LIMIT_ITEMS, Vec2());
  scroller->wheelPicksItem = true;
  scroller->AddDelegate(this);
  AddOnTop(scroller, 0, true, true);
  std::string folder = "Assets/JSON/UILayout/";
  for (size_t i = 0; i < data->maps.size(); i++) {
    SMapUnlock map = data->maps[i];
    CSprite *thumb = 0;
    CCompoundSprite *scroll = 0;
    if (map.kind == 0) {
      thumb = new CSprite(0, 0, textures->GetSpriteInfoPtr("random_mission_map_thumbs", "random_" + map.map + "_thumb"), false);
      scroll = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "map_unlock_scroll_layout.json", true), 0);
    } else if (map.kind == 1) {
      thumb = new CSprite(0, 0, textures->GetSpriteInfoPtr("special_mission_map_thumbs", "special_" + map.map + "_thumb"), false);
      scroll = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "map_unlock_scroll_layout.json", true), 0);
    } else if (map.kind == 2) {
      thumb = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "random_icon_shared"), false);
    }
    // ASSUMPTION: the original has a local with an empty destructor here (the calls from here on
    // get their own landing pad, with no code of its own). Its type is not known.
    struct SEmptyScope {
      ~SEmptyScope() {}
    } scope;
    CTextObject *titleText, *text;
    switch (map.kind) {
      case 0: {
        std::string name, difficulty;
        unsigned pack;
        Vec3 colour;
        GetTrackTexts(map.map, name, difficulty, colour, pack);
        titleText = new CTextObject(Vec2(0, 0), titleFont, StringHelper::Format(loc->GetText(0xa4, 0), name.c_str()));
        text = new CTextObject(Vec2(0, 0), textFont, difficulty);
        text->SetAnchors(0, 3);
        text->SetWrapWidth(CScreen::Instance()->width * 0.8f, true);
        text->SetColour(kColourWhite, 0);
        titleText->SetColour(kColourWhite, 0);
        std::string packName = loc->GetText(std::string("LOC_PACK_") + kPackNames[pack] + "_CAPS", 0);
        text->SetColourOf(CColour(255, 255, 255, 255), packName);
        break;
      }
      case 1: {
        std::string title, description;
        GetMissionTexts(map.map, title, description);
        titleText = new CTextObject(Vec2(0, 0), titleFont, StringHelper::Format(loc->GetText(0xa4, 0), title.c_str()));
        text = new CTextObject(Vec2(0, 0), textFont, description);
        text->SetAnchors(0, 3);
        text->SetWrapWidth(CScreen::Instance()->width * 0.8f, true);
        titleText->SetColour(kColourCode, 0);
        break;
      }
      default: {
        titleText = new CTextObject(Vec2(0, 0), titleFont, systems->loc->GetText(0x94, 0));
        text = new CTextObject(Vec2(0, 0), textFont, systems->loc->GetText(0x96, 0));
        text->SetAnchors(0, 3);
        text->SetWrapWidth(CScreen::Instance()->width * 0.8f, true);
        titleText->SetColour(kColourRed, 0);
        break;
      }
    }
    text->MoveTo(Vec2(0, 90));
    text->SetParent(thumb);
    titleText->MoveTo(Vec2(0, -80));
    titleText->SetParent(thumb);
    CBasePositionableObject *holder = new CBasePositionableObject;
    std::string layouts = "Assets/JSON/UILayout/";
    CCompoundSprite *flare = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(layouts, "spinning_flare.json", true), 0);
    flare->timeline->Loop(false);
    flare->SetParent(holder);
    thumb->SetParent(holder);
    if (scroll) scroll->SetParent(holder);
    CObjectScrollerItem *item = new CObjectScrollerItem(holder);
    item->clips = true;
    scroller->Add(item);
  }
  scroller->ScrollTo(0);
  float offset = scroller->GetItem(0)->GetOffset();
  scroller->snaps = true;
  scroller->ScrollTo(-offset);
}

void CMapUnlockPopup::UpdateInput(const float &dt) { CBaseUnlockPopup::UpdateInput(dt); }

void CMapUnlockPopup::Update(const float &dt) { CBaseUnlockPopup::Update(dt); }

void CMapUnlockPopup::GetTrackTexts(const std::string &track, std::string &name, std::string &difficulty, Vec3 &colour, unsigned &pack) {
  CJSONWrapper json(files);
  json_spirit::mObject root = json.ReadObject("Assets/JSON/tracklist.json");
  JSON_PropertyReader reader;
  reader.SetObject(root);
  json_spirit::mArray tracks;
  reader.Read(tracks, "Tracks");
  for (unsigned i = 0; i < tracks.size(); i++) {
    reader.SetArray(tracks);
    json_spirit::mArray entry;
    reader.ReadElement(entry, i);
    reader.SetArray(entry);
    std::string id;
    reader.ReadElement(id, 1);
    if (id == track) {
      std::string description, key;
      reader.ReadElement(key, 2);
      name = systems->loc->GetText(key, 0);
      reader.ReadElement(pack, 0);
      json_spirit::mArray descriptions, colours;
      reader.SetObject(root);
      reader.Read(descriptions, "DifficultyDescriptions");
      reader.SetArray(descriptions);
      reader.ReadElement(description, pack);
      difficulty = systems->loc->GetText(description, 0);
      reader.SetObject(root);
      reader.Read(colours, "DifficultyColours");
      reader.SetArray(colours);
      std::vector<double> rgb;
      reader.ReadElement(rgb, pack);
      colour = Vec3(rgb[0], rgb[1], rgb[2]);
      break;
    }
  }
}

void CMapUnlockPopup::GetMissionTexts(const std::string &mission, std::string &title, std::string &text) {
  CJSONWrapper json(files);
  json_spirit::mObject root = json.ReadObject("Assets/JSON/GameModeDefinitions/special_missions/" + mission + ".mode");
  JSON_PropertyReader reader;
  reader.SetObject(root);
  std::string key;
  reader.Read(key, "nk_title");
  title = systems->loc->GetText(key, 0);
  reader.Read(key, "nk_description");
  text = systems->loc->GetText(key, 0);
}

void CMapUnlockPopup::Uninit() { CBaseUnlockPopup::Uninit(); }
