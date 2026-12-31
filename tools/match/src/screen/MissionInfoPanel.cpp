// The card of a random or special mission: what it allows, what it pays and how its game starts.
// MATCH 0x4f3a60 _ZN17CMissionInfoPanelC2EP19CGameSystemPointersRKN5boost10shared_ptrI5CFontEES7_S7_
// MATCH 0x4f4120 _ZN17CMissionInfoPanelD2Ev
// MATCH 0x4f43a4 _ZN17CMissionInfoPanelD0Ev
// MATCH 0x4f43bc _ZN17CMissionInfoPanel9SetRandomEi
// MATCH 0x4f44f8 _ZN17CMissionInfoPanel15ReadMissionFileERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4f6abc _ZN17CMissionInfoPanel10SetSpecialERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4f6c08 _ZN17CMissionInfoPanel7TintAllEP23CBasePositionableObjectRK7CColour
// MATCH 0x4f6d00 _ZN17CMissionInfoPanel15BuildGamePacketEv
// MATCH 0x4f754c _ZN17CMissionInfoPanel12CreatePacketEv
// MATCH 0x4f7598 _ZN17CMissionInfoPanel11HideOverlayEv
// MATCH 0x4f75d0 _ZN17CMissionInfoPanel11PlayOverlayEv
// MATCH 0x4f7630 _ZN17CMissionInfoPanel13SetAlphaOfAllEfP23CBasePositionableObject
// MATCH 0x4f7728 _ZN17CMissionInfoPanel6UpdateERKf
// NEAR  0x4f784c _ZN17CMissionInfoPanel4DrawEi
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "mission_info_panel.h"
#include "main_menu.h"
#include "json_wrapper.h"

#define PANEL_FILE "Game/Objects/UI/MissionInfoPanel.cpp"
#define LOG(line, ...) Logger::Get().Log(PANEL_FILE, __PRETTY_FUNCTION__, line, __VA_ARGS__)

CMissionInfoPanel::CMissionInfoPanel(CGameSystemPointers *s, const boost::shared_ptr<CFont> &textFont,
                                     const boost::shared_ptr<CFont> &rewardFont, const boost::shared_ptr<CFont> &smallFont)
    : unavailable(false), systems(s), fonts(s->fonts), textures(s->textures), delegate(0), smallFont(smallFont), thumb(0), type(0),
      quest(0), mode(kMedium), rank(0), inventory(0) {
  packet = new SGameScreenPacket;
  playing = false;
  panel = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "mission_panel_compound.json", true), 0);
  AddChild(panel);
  text = new CTextObject(Vec2(0, 0), textFont, "");
  text->SetAnchor(1, 3);
  text->SetWrap(panel->GetScaledWidth() - 90, true);
  text->SetX(45 - panel->half.x);
  text->SetY(6);
  panel->AddChild(text);
  rewardIcon = new CSprite(Vec2(55, -47), textures->GetSpriteInfoPtr("shared_sheet", "monkey_reward_shared"), false);
  panel->AddChild(rewardIcon);
  rewardText = new CTextObject(Vec2(0, 0), rewardFont, "");
  rewardText->SetPosition(Vec2(55, -47));
  rewardText->SetColour(CColour::kGreen, 0);
  panel->AddChild(rewardText);
  std::string folder = "Assets/JSON/ScreenDefinitions/MapSelectScreen/";
  overlay = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "challenge_completed_special_mission_overlay.json", true), 0);
  overlay->SetVisible(false);
}

CMissionInfoPanel::~CMissionInfoPanel() {
  if (packet) {
    delete packet;
    packet = 0;
  }
  DeleteChildren();
}

void CMissionInfoPanel::SetRandom(int n) {
  quest = n;
  special = "";
  type = kRandom;
  std::string file = StringHelper::Format("Assets/JSON/GameModeDefinitions/missions/%d.txt", (unsigned)n);
  ReadMissionFile(file);
  if (systems->profile->HasQuestSeen(n)) {
    overlay->timeline->SetTime(overlay->timeline->length - 0.0001f, false);
    overlay->SetVisible(true);
  }
}

void CMissionInfoPanel::ReadMissionFile(const std::string &file) {
  towers.clear();
  for (unsigned long i = 2; i < 0x1000000; i <<= 1) towers.push_back(systems->towerFactory->names.Name(0, i));
  try {
    CJSONWrapper files(systems->files);
    json_spirit::mObject json = files.ReadObject(file);
    JSON_PropertyReader reader;
    reader.SetObject(json);
    std::string key;
    reader.TryGet(id, "nk_id");
    reader.TryGet(key, "nk_title");
    titleKey = key;
    title = systems->loc->GetText(key, 0);
    reader.Read(key, "nk_description");
    description = systems->loc->GetText(key, 0);
    reader.TryGet(mode, "nk_mode");
    reader.Read(track, "nk_track");
    int needed = 0;
    reader.TryGet(needed, "nk_rank_required");
    rank = std::max(needed, 0);
    inventory = 0;
    json_spirit::mObject setup;
    if (reader.TryGet(setup, "Setup")) {
      reader.SetObject(setup);
      json_spirit::mArray given;
      if (reader.TryGet(given, "Inventory")) inventory = given.size();
    }
    reader.SetObject(json);
    json_spirit::mObject rules;
    if (reader.TryGet(rules, "Rules")) {
      reader.SetObject(rules);
      json_spirit::mObject pays;
      if (reader.TryGet(pays, "Reward")) {
        reader.SetObject(pays);
        unsigned amount, money;
        if (reader.TryGet(amount, "MonkeyMoney") && amount != 0) {
          money = amount;
          money = (int)(CMultipliers::Get()->Find(101) * money);
          if (!systems->platform->HasShop()) money = money * 2.f;
          rewardKind = 0;
          reward = "$" + FormatNumber(money, systems->loc->GetText(2, 0));
          switch (type) {
          case kSpecial:
            if (systems->profile->HasBadge(special)) {
              unsigned again = money * kRepeatMoney;
              if (special == "moab_madness") again = 5;
              if (special == "fast_upgrades") again = 30;
              reward = "$" + FormatNumber(again, systems->loc->GetText(2, 0));
            }
            break;
          case kRandom:
            if (systems->profile->HasQuestSeen(quest)) {
              reward = "$" + FormatNumber((unsigned)(money * kRepeatMoney), systems->loc->GetText(2, 0));
            }
            break;
          }
        } else if (reader.TryGet(amount, "XP") && amount != 0) {
          money = amount;
          rewardKind = 1;
          reward = StringHelper::Format("%d %s", money, systems->loc->GetText(3160, 0).c_str());
          switch (type) {
          case kSpecial:
            if (systems->profile->HasBadge(special)) {
              reward = StringHelper::Format("%d %s", (unsigned)(money * kRepeatXP), systems->loc->GetText(3160, 0).c_str());
            }
            break;
          case kRandom:
            if (systems->profile->HasQuestSeen(quest)) {
              reward = StringHelper::Format("%d %s", (unsigned)(money * kRepeatXP), systems->loc->GetText(3160, 0).c_str());
            }
            break;
          }
        }
      }
      reader.SetObject(rules);
      json_spirit::mArray locked;
      if (reader.TryGet(locked, "LockedTowers")) {
        reader.SetArray(locked);
        for (unsigned i = 0; i < locked.size();) {
          std::string name;
          reader.ReadElementValue(name, i++);
          unsigned long tower = systems->towerFactory->names.Find(0, name);
          if (tower >= 2 && tower < 0x1000000) {
            lockedTowers.push_back(name);
            Remove(towers, name, true);
          }
        }
      }
      reader.SetObject(json);
    }
  } catch (const std::exception &e) {
    LOG(311, e.what());
  }
  if (thumb) {
    RemoveChild(thumb);
    if (thumb) {
      delete thumb;
      thumb = 0;
    }
  }
  if (type == kSpecial)
    thumb = new CSprite(Vec2(-55, -46), textures->GetSpriteInfoPtr("special_mission_map_thumbs", "special_" + special + "_thumb"), false);
  else
    thumb = new CSprite(Vec2(-55, -46), textures->GetSpriteInfoPtr("random_mission_map_thumbs", "random_" + track + "_thumb"), false);
  panel->AddChild(thumb);
  text->SetText(description);
  text->Layout();
  float scale = Clamp(68 / (text->font->GetLineHeight() * text->CountLines()), 0.0, 1.0);
  text->SetScale(1, scale);
  if (rewardKind)
    rewardIcon->SetSprite(textures->GetSpriteInfoPtr("shared_sheet", "xp_background"), true);
  else
    rewardIcon->SetSprite(textures->GetSpriteInfoPtr("shared_sheet", "monkey_reward_shared"), true);
  rewardText->SetText(StringHelper::Format(systems->loc->GetText(219, 0).c_str(), reward.c_str()));
  rewardText->SetColour(CColour::kGreen, 0);
  if (type == kRandom) {
    bool fewLocked = lockedTowers.size() < towers.size();
    const std::vector<std::string> &shown = fewLocked ? lockedTowers : towers;
    for (unsigned i = 0; i < shown.size(); ++i) {
      CTowerFactory::Info *info = systems->towerFactory->GetInfo(shown[i] + ".tower");
      unsigned long tower = systems->towerFactory->names.Find(0, shown[i]);
      if (!info || !info->hidden || systems->profile->HasSeenTower(tower)) {
        float x = (i % 4) * 25.f;
        float y = (int)i / -4 * 25.f;
        CSprite *back = new CSprite(Vec2(x - 37, y + 24), textures->GetSpriteInfoPtr("mission_select", "missions_icon_back"), false);
        std::string name = StringHelper::Format("daily_quests_%s", ToLower(shown[i]).c_str());
        CSprite *icon = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("quest_icons", name.c_str()), false);
        back->AddChild(icon);
        if (fewLocked) {
          CSprite *cross = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("mission_select", "missions_unavailable"), false);
          back->AddChild(cross);
        }
        thumb->AddChild(back);
      }
    }
    CSprite *icon = 0;
    switch (mode) {
    case kEasy: icon = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("mission_select", "easy_icon"), false); break;
    case kMedium: icon = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("mission_select", "medium_icon"), false); break;
    case kHard: icon = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("mission_select", "hard_icon"), false); break;
    case kDeflation: icon = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("mission_select", "deflation_icon"), false); break;
    case kApopalypse: icon = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("mission_select", "apopalypse_icon"), false); break;
    default: LOG(407, "Unhandled mission mode for icon."); break;
    }
    if (icon) {
      icon->SetPosition(Vec2(-8, -75));
      panel->AddChild(icon);
    }
    int seen = 0;
    for (int i = 0; i < towers.size(); ++i) {
      unsigned long tower = systems->towerFactory->names.Find(0, towers[i]);
      if (systems->profile->HasSeenTower(tower)) ++seen;
    }
    if (seen == 0 && inventory == 0) unavailable = true;
  } else if (type == kSpecial) {
    if (systems->profile->rank < rank) {
      CColour grey(175, 175, 175, 255);
      TintAll(this, grey);
      CColour faded = CColour::kGreen;
      faded.a = 200;
      rewardText->SetColour(faded, 0);
      CSprite *padlock = new CSprite(Vec2(0, -10), textures->GetSpriteInfoPtr("shared_sheet", "padlock_shared"), false);
      padlock->SetParent(thumb);
      thumb->AddChild(padlock);
      std::string needs = StringHelper::Format(systems->loc->GetText(416, 0), rank);
      CTextObject *label = new CTextObject(Vec2(0, 0), smallFont, needs);
      label->SetAnchor(0, 3);
      label->SetY(20);
      padlock->AddChild(label);
    }
  }
  thumb->AddChild(overlay);
  BuildGamePacket();
}

void CMissionInfoPanel::SetSpecial(const std::string &name) {
  quest = 0;
  special = name;
  type = kSpecial;
  std::string file = StringHelper::Format("Assets/JSON/GameModeDefinitions/special_missions/%s.mode", name.c_str());
  ReadMissionFile(file);
  if (systems->profile->HasBadge(special)) {
    overlay->timeline->SetTime(overlay->timeline->length - 0.0001f, false);
    overlay->SetVisible(true);
  }
}

void CMissionInfoPanel::TintAll(CBasePositionableObject *in, const CColour &colour) {
  for (Children::iterator i = in->children.begin(); i != in->children.end(); ++i) {
    CBasePositionableObject *child = &*i;
    if (child->children.size() != 0) TintAll(child, colour);
    if (CSprite *sprite = dynamic_cast<CSprite *>(child))
      sprite->SetAllColours(colour, 4);
    else if (CTextObject *t = dynamic_cast<CTextObject *>(child))
      t->SetColour(colour, 0);
  }
}

void CMissionInfoPanel::BuildGamePacket() {
  std::string difficulty, modeName;
  int level;
  int kind;
  if (mode <= kHard) {
    static const char *const kNames[] = {"Easy", "Medium", "Hard"};
    level = mode;
    difficulty = kNames[level];
    kind = 0;
  } else {
    difficulty = "Medium";
    level = 1;
    switch (mode) {
    case kDeflation:
      modeName = "Deflation";
      kind = 2;
      break;
    case kApopalypse:
      modeName = "Apopolypse";
      kind = 1;
      break;
    }
  }
  if (packet) {
    delete packet;
    packet = 0;
  }
  packet = new SGameScreenPacket;
  packet->modes.push_back("Default/Default.mode");
  packet->modes.push_back("Difficulty/" + difficulty + ".mode");
  if (!modeName.empty()) packet->modes.push_back("Modes/" + modeName + ".mode");
  packet->modes.push_back("Maps/" + track + ".mode");
  if (type == kRandom)
    packet->modes.push_back("missions/" + StringHelper::Format("%d", (unsigned)quest) + ".txt");
  else
    packet->modes.push_back("special_missions/" + special + ".mode");
  packet->unknown40 = "None";
  switch (type) {
  case kRandom:
    packet->mode = 1;
    packet->unknown28 = StringHelper::Format("%d", (unsigned)quest);
    packet->unknown40 = title;
    packet->unknown58 = titleKey;
    break;
  case kSpecial:
    packet->mode = 2;
    packet->unknown28 = special;
    packet->unknown40 = title;
    packet->unknown58 = titleKey;
    break;
  default: LOG(545, "Unhandled mission type"); break;
  }
  packet->unknown8 = level;
  packet->kind = kind;
  packet->track = track;
}

SGameScreenPacket *CMissionInfoPanel::CreatePacket() {
  SGameScreenPacket *copy = new SGameScreenPacket;
  *copy = *packet;
  return copy;
}

void CMissionInfoPanel::HideOverlay() {
  overlay->timeline->SetTime(0, false);
  overlay->SetVisible(false);
}

void CMissionInfoPanel::PlayOverlay() {
  overlay->timeline->SetTime(0, false);
  overlay->timeline->SetStart(overlay->timeline->length - 0.0001f);
  overlay->SetVisible(true);
  playing = true;
}

void CMissionInfoPanel::SetAlphaOfAll(float alpha, CBasePositionableObject *in) {
  for (Children::iterator i = in->children.begin(); i != in->children.end(); ++i) {
    CBasePositionableObject *child = &*i;
    if (child->children.size() != 0) SetAlphaOfAll(alpha, child);
    if (CSprite *sprite = dynamic_cast<CSprite *>(child))
      sprite->SetAlpha(alpha, 4);
    else if (CTextObject *t = dynamic_cast<CTextObject *>(child))
      t->SetAlpha(alpha);
  }
}

void CMissionInfoPanel::Update(const float &dt) {
  overlay->Update(dt);
  if (playing && overlay->timeline->state == 0) {
    playing = false;
    if (delegate) delegate->OnOverlayPlayed(this);
  }
  float by = scroller->GetTotalPosition().x - GetTotalPosition().x;
  float scale = Lerp(1, 0.5f, Abs((double)by) / CScreen::Instance()->GetWidth());
  SetScale(scale, scale);
  if (type == kRandom) {
    float away = fminf(fabsf(offset), 1);
    SetAlphaOfAll(Lerp(1, 0, away), this);
  }
}

void CMissionInfoPanel::Draw(int layer) {
  vf41(0);
  if (isShown && layer & 1) CBasePositionableObject::vf47();
}
