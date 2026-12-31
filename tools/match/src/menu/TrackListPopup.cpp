// CTrackListPopup: the co-op maps with the medals the player has on each. CTrackListPopup and CTrackCard are in the
// binary, the other names are ours.
// MATCH 0x6d8018 _GLOBAL__sub_I_TrackListPopup.cpp
// MATCH 0x6d86a4 _Z16GetCoopTrackNameRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x6d8778 _Z19GetMasteryTrackNameRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x6d884c _ZN15CTrackListPopupC2EP19CGameSystemPointers
// MATCH 0x6d8908 _ZN15CTrackListPopup4InitEP11IScreenData
// MATCH 0x6d914c _ZN15CTrackListPopup10LoadTracksERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERNS0_6vectorI4Vec3NS4_ISA_EEEE
// MATCH 0x6da2b8 _ZN15CTrackListPopup7AddDeckEv
// MATCH 0x6da4d0 _ZN15CTrackListPopup11UpdateInputERKf
// MATCH 0x6da4d4 _ZN15CTrackListPopup6UpdateERKf
// MATCH 0x6da5ac _ZN10CTrackCard5SwingEf
// MATCH 0x6da780 _ZN15CTrackListPopup6UninitEv
// MATCH 0x6da784 _ZN15CTrackListPopup6OnBackEv
// MATCH 0x6da7c8 _ZN15CTrackListPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6da818 _ZThn392_N15CTrackListPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6da86c _ZN10STrackInfoC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_S8_S8_RK4Vec3iiii
// NEAR  0x6da9cc _ZN15CTrackListPopup10IsUnlockedEijiRNSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE
// MATCH 0x6dab1c _ZN10CTrackCardC2EP19CGameSystemPointersP11SSpriteInfo10STrackInfo
// MATCH 0x6dbf58 _ZN15CTrackListPopup8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6dbf60 _ZThn1024_N15CTrackListPopup8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6dbf68 _ZN15CTrackListPopup9OnRefreshEv
// MATCH 0x6dbf84 _ZN15CTrackListPopupD2Ev
// MATCH 0x6dc014 _ZN15CTrackListPopupD0Ev
// MATCH 0x6dc02c _ZThn392_N15CTrackListPopupD1Ev
// MATCH 0x6dc034 _ZThn392_N15CTrackListPopupD0Ev
// MATCH 0x6dc050 _ZN10CTrackCardD2Ev
// MATCH 0x6dc090 _ZN10CTrackCardD0Ev
// MATCH 0x6dc0d8 _ZN10CTrackCard6UpdateERKf
// MATCH 0x6dc18c _ZThn296_N10CTrackCardD1Ev
// MATCH 0x6dc1cc _ZThn296_N10CTrackCardD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../bloon/json_wrapper.h"
#include "../coop/popup.h"
#include "../hud/card.h"
#include "../hud/font.h"
#include "menu_systems.h"
#include "track_info.h"

const std::string GetCoopTrackName(const std::string &track) { return track + "_coop"; }
const std::string GetMasteryTrackName(const std::string &track) { return track + "_mastery"; }

extern const int kPackNames[5];                    // 0x24c5bc, texts 1123 to 1127; not known which file defines it

class CTrackCard : public CCardUpgrades {
public:
  CTrackCard(CGameSystemPointers *systems, SSpriteInfo *thumb, STrackInfo track);  // 0x6dab1c
  virtual void Update(const float &dt);            // 0x6dc0d8
  void Swing(float by);                            // 0x6da5ac

  enum { REVERSE, BRONZE, SILVER, GOLD, IMPOPPABLE, CLASSIC };
  static const int MEDALS = 6;
  STrackInfo info;                                 // +0x250
  std::string unknown328;
  CBasePositionableObject *pins[MEDALS];           // +0x340, the medals hang on them
  CSprite *shadows[MEDALS];                        // +0x370
  CSprite *medals[MEDALS];                         // +0x3a0
};

class CTrackListPopup : public CPopupScreenBase, public CDynamicScrollerDelegate {
public:
  CTrackListPopup(CGameSystemPointers *systems);   // 0x6d884c
  virtual void Init(IScreenData *data);            // 0x6d8908
  virtual void Uninit();                           // 0x6da780
  virtual void OnBack();                           // 0x6da784
  virtual void OnRefresh();                        // 0x6dbf68
  virtual void Update(const float &dt);            // 0x6da4d4
  virtual void UpdateInput(const float &dt);       // 0x6da4d0
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6da7c8
  virtual void OnMiddle(CDynamicScroller *scroller, int item);            // 0x6dbf58

private:
  enum { PACKS = 5 };
  void LoadTracks(const std::string &file, std::vector<Vec3> &colours);  // 0x6d914c
  void AddDeck();                                  // 0x6da2b8
  bool IsUnlocked(int pack, unsigned index, int requirement, std::vector<std::string> &towers);  // 0x6da9cc

  CDeck *deck;                                     // +0x408
  std::vector<CTrackCard *> cards;                 // +0x410
  CTextObject *unknown428, *unknown430;            // two hidden texts
  float time;                                      // +0x438, since another card came to the middle
  float pixels;                                    // +0x43c, where the deck was the frame before
  int tracks;                                      // +0x440
  int inPack[PACKS];                               // +0x444
  int withMedal[PACKS];                            // +0x458, tracks of the pack with any of the three medals
  int withGold[PACKS], withSilver[PACKS], withBronze[PACKS];  // +0x46c
  std::vector<int> ranks[PACKS];                   // +0x4a8, that each track of the pack needs
};

CTrackListPopup::CTrackListPopup(CGameSystemPointers *systems) : CPopupScreenBase("TrackListPopup", systems), time(0) {}

void CTrackListPopup::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  StartUsingAsset(CAssetBag::TEXTURE, "random_mission_map_thumbs");
  StartUsingAsset(CAssetBag::TEXTURE, "medal_icons");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_36");
  layout.columns = 4;
  layout.cell = Vec2(130, 105);
  layout.at = Vec2(0, 0);
  style.sheet = "newshared";
  style.unknown60 = 3;
  style.unknown14 = Vec2(0, 0);
  style.textAt = Vec2(0, 35);
  unknown1fc = true;
  unknown1fd = true;
  SetTitle(systems->loc->GetText(471, 0));
  AddCornerBehind("newshared", "newshared_vines", 0, 1, 1, 0);
  AddCornerBehind("newshared", "newshared_vines", 1, 1, 1, 1);
  AddCornerBehind("map_select", "coop_corner_decoration", 2, 1, 1, 0);
  AddCornerBehind("map_select", "coop_corner_decoration", 3, 1, 1, 1);
  AddCloseButton(1, "");
  std::vector<Vec3> colours;
  LoadTracks("coop_tracklist.json", colours);
  unknown428 = new CTextObject(Vec2(0, 0), font, "");
  unknown428->MoveTo(Vec2(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2 + 140.0f) - content->GetPosition());
  unknown428->SetColour(kColourPlayer, 0);
  unknown428->SetParent(content);
  unknown430 = new CTextObject(Vec2(0, 0), font, "");
  unknown430->MoveTo(Vec2(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2 + 160.0f) - content->GetPosition());
  unknown430->SetColour(kColourPlayer, 0);
  unknown430->SetParent(content);
  unknown430->visible = false;
  unknown428->visible = false;
  AddDeck();
  float bottom = deck->GetTotalPosition().y + deck->halfSize.y;
  Lerp(bottom, CScreen::Instance()->height, 0.5f);
  Layout();
}

void CTrackListPopup::LoadTracks(const std::string &file, std::vector<Vec3> &colours) {
  CJSONWrapper json(files);
  json_spirit::mObject root = json.ReadObject("Assets/JSON/" + file);
  JSON_PropertyReader reader;
  reader.SetObject(root);
  json_spirit::mArray list;
  reader.Read(list, "Size");
  int width, height;
  reader.SetArray(list);
  reader.ReadElement(width, 0);
  reader.ReadElement(height, 1);
  reader.SetObject(root);
  reader.Read(list, "DifficultyColours");
  reader.SetArray(list);
  for (size_t i = 0; i < list.size(); ++i) {
    reader.SetArray(list);
    json_spirit::mArray rgb;
    reader.ReadElement(rgb, i);
    reader.SetArray(rgb);
    Vec3 colour;
    reader.ReadElement(colour.x, 0);
    reader.ReadElement(colour.y, 1);
    reader.ReadElement(colour.z, 2);
    colours.push_back(colour);
  }
  reader.SetObject(root);
  json_spirit::mArray all;
  reader.Read(all, "Tracks");
  tracks = 0;
  for (int i = 0; i < PACKS; ++i) inPack[i] = withMedal[i] = withGold[i] = withSilver[i] = withBronze[i] = 0;
  CPlayerProfile *profile = systems->profile;
  for (size_t i = 0; i < all.size(); ++i) {
    reader.SetArray(all);
    json_spirit::mArray entry;
    reader.ReadElement(entry, i);
    reader.SetArray(entry);
    int pack;
    std::string track, nameKey, name;
    int requirement = 0, rank = 0;
    bool unknown6 = false, isLocked = false;
    std::vector<std::string> towers;
    reader.ReadElement(pack, 0);
    int index = inPack[pack];
    reader.ReadElement(track, 1);
    reader.ReadElement(nameKey, 2);
    name = systems->loc->GetText(nameKey, 0);
    reader.ReadElement(requirement, 3);
    reader.ReadElement(rank, 4);
    reader.ReadElement(unknown6, 6);
    reader.TryReadElement(isLocked, 7);
    reader.TryReadElement(towers, 8);
    std::string thumb = "track_thumbs/" + track + "_thumb";
    std::string icon = "random_" + track + "_thumb";
    SSpriteInfo *sprite = textures->GetSpriteInfoPtr("random_mission_map_thumbs", icon);
    STrackInfo info(track + "_thumb", track + "_thumb", track, "", name, colours[pack], pack, index, requirement, -1);
    info.isLocked = isLocked;
    info.towers = towers;
    if (!isLocked || IsUnlocked(pack, index, requirement, towers)) {
      CTrackCard *card = new CTrackCard(systems, sprite, info);
      cards.push_back(card);
      bool gold = false, silver = false, bronze = false, reverse = false, impoppable = false, classic = false;
      STrackProgress *progress = profile->GetTrack(GetCoopTrackName(track));
      if (progress) {
        gold = progress->wonHard;
        silver = progress->wonMedium;
        bronze = progress->wonEasy;
        reverse = progress->wonReverse;
        impoppable = progress->wonImpoppable;
        classic = progress->wonClassic;
      }
      ++tracks;
      ++inPack[pack];
      withMedal[pack] += gold | silver | bronze;
      withGold[pack] += gold;
      withSilver[pack] += silver;
      withBronze[pack] += bronze;
      ranks[pack].push_back(rank);
      if (impoppable) card->medals[CTrackCard::IMPOPPABLE]->visible = true;
      if (gold) card->medals[CTrackCard::GOLD]->visible = true;
      if (silver) card->medals[CTrackCard::SILVER]->visible = true;
      if (bronze) card->medals[CTrackCard::BRONZE]->visible = true;
      if (reverse) card->medals[CTrackCard::REVERSE]->visible = true;
      if (classic) card->medals[CTrackCard::CLASSIC]->visible = true;
    }
  }
}

void CTrackListPopup::AddDeck() {
  float height = CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_med_parch.json", true), 0)
                     .GetScaledHeight();
  deck = new CDeck(this, Vec2(0, 10), Vec2(CScreen::Instance()->unknown44[0], (int)height));
  deck->AddDelegate(this);
  AddOnTop(deck, 0, true, true);
  deck->AddArrows(this);
  for (unsigned i = 0, n = cards.size(); i < n; ++i) deck->Add(cards[i]);
  deck->ScrollTo(0);
  pixels = deck->pixels;
}

void CTrackListPopup::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CTrackListPopup::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (deck) {
    float moved = deck->pixels - pixels;
    float seconds = dt;
    pixels = deck->pixels;
    float swing = seconds * (moved * 0.25f) * 100.0f;
    for (unsigned i = 0; i < cards.size(); ++i) dynamic_cast<CTrackCard *>(deck->GetItem(i))->Swing(swing);
  }
  time += dt;
}

void CTrackCard::Swing(float by) {
  for (int i = 0; i < MEDALS; ++i)
    if (medals[i]->visible) {
      float angle = pins[i]->angle + by;
      float v = -45.0f;
      if (!(angle < -45.0f)) {
        v = 45.0f;
        if (!(angle > 45.0f)) v = angle;
      }
      pins[i]->SetAngle(v);
    }
}

void CTrackListPopup::Uninit() { CPopupScreenBase::Uninit(); }

void CTrackListPopup::OnBack() {
  if (popupState == 2) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CTrackListPopup::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (deck) deck->OnArrow(button, event);
  if (closeButton != button) return;
  input->Reset();
  ClosePopup();
}

STrackInfo::STrackInfo(const std::string &thumb_, const std::string &preview_, const std::string &track_, const std::string &button_,
                       const std::string &name_, const Vec3 &colour_, int pack_, int index_, int requirement_, int rank_)
    : thumb(thumb_), preview(preview_), track(track_), button(button_), name(name_), icon(0), colour(colour_), pack(pack_), index(index_),
      requirement(requirement_), isLocked(false), rank(rank_) {}

bool CTrackListPopup::IsUnlocked(int pack, unsigned index, int requirement, std::vector<std::string> &towers) {
  for (unsigned i = 0; i < towers.size(); ++i) {
    unsigned long type = systems->towerFactory->Find(0, towers[i]);
    if (!systems->profile->IsTowerUnlocked(type)) return false;
  }
  switch (pack) {
  case 0: return true;
  case 1:
    if (withMedal[0] >= requirement) return true;
    break;
  case 2:
    if (withMedal[1] >= requirement) return true;
    break;
  case 3:
    if (ranks[3][index] <= (int)systems->profile->level) return true;
    break;
  case 4:
    if (ranks[4][index] <= (int)systems->profile->level) return true;
    break;
  }
  return false;
}

CTrackCard::CTrackCard(CGameSystemPointers *systems, SSpriteInfo *thumb, STrackInfo track)
    : CCardUpgrades(new CSprite(Vec2(0, 0), thumb, false), systems->fonts->GetFont("oetztype_24"),
                    new CCompoundSprite(Vec2(0, 0),
                                        systems->textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_large_parch.json", true), 0),
                    systems, 0, track.name, "", 0, boost::shared_ptr<CFont>(), Vec2(0, -50)),
      info(track) {
  DisableButtons(true);
  button->visible = false;
  CSprite *parchment = static_cast<CCompoundSprite *>(background)->Find(5);
  float width = parchment->GetScaledWidth() - 10.0f;
  icon->SetScale(Vec2(1, 1) * (width / icon->GetScaledWidth()));
  title->SetParent(0);
  title->SetParent(front);
  title->MoveTo(Vec2(0, 10));
  title->SetWrapWidth(0, false);
  title->FitWidth(width, 0);
  CSprite *plate = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), false);
  plate->MoveTo(RoundToInteger(Vec2(0, parchment->GetY() - parchment->halfSize.y + plate->halfSize.y * 0.5f - 4.0f)));
  front->AddChild(plate);
  std::string pack = this->systems->loc->GetText(kPackNames[track.pack], 0);
  boost::shared_ptr<CFont> font = systems->fonts->GetFont("oetztype_24");
  CTextObject *text = new CTextObject(Vec2(0, 0), font, pack);
  plate->AddChild(text);
  text->SetColour(CColour((int)track.colour.x, (int)track.colour.y, (int)track.colour.z, 255), 0);
  for (int i = 0; i < MEDALS; ++i) {
    pins[i] = new CBasePositionableObject;
    pins[i]->MoveTo(Vec2(-70 + i * 28, 40));
    front->AddChild(pins[i]);
  }
  Vec2 shadowAt(0, 18);
  for (int i = 0; i < MEDALS; ++i) {
    shadows[i] = new CSprite(shadowAt, systems->textures->GetSpriteInfoPtr("medal_icons", "medal_shadow"), false);
    shadows[i]->SetParent(pins[i]);
  }
  medals[REVERSE] = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("medal_icons", "reverse_coop_medal"), false);
  medals[BRONZE] = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("medal_icons", "bronze_coop_medal"), false);
  medals[SILVER] = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("medal_icons", "silver_coop_medal"), false);
  medals[GOLD] = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("medal_icons", "gold_coop_medal"), false);
  medals[IMPOPPABLE] = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("medal_icons", "impoppable_coop_medal"), false);
  medals[CLASSIC] = new CSprite(Vec2(0, 0), systems->textures->GetSpriteInfoPtr("medal_icons", "classic_coop_medal"), false);
  for (int i = 0; i < MEDALS; ++i) {
    medals[i]->SetParent(shadows[i]);
    medals[i]->visible = false;
  }
  SSpriteInfo *pinInfo = systems->textures->GetSpriteInfoPtr("map_select", "map_select_badge_pin");
  for (int i = 0; i < MEDALS; ++i) {
    CSprite *pin = new CSprite(Vec2(0, 0), pinInfo, false);
    pin->MoveTo(pins[i]->GetPosition());
    front->AddChild(pin);
  }
}

void CTrackListPopup::OnMiddle(CDynamicScroller *scroller, int item) { time = 0; }

void CTrackListPopup::OnRefresh() {
  deck->Refresh();
  CPopupScreenBase::OnRefresh();
}

void CTrackCard::Update(const float &dt) {
  CCardUpgrades::Update(dt);
  for (int i = 0; i < MEDALS; ++i) pins[i]->SetAngle(pins[i]->angle * 0.65f);
}
