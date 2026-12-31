// CTowerSelectionScreen_Base: what the tower shops of a phone and a tablet share.
// NEAR 0x5f1974 _ZN26CTowerSelectionScreen_Base14LoadTowerOrderEP11CGameScreenP16CDynamicScrollerRKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEE
// MATCH 0x5f134c _GLOBAL__sub_I_TowerSelectionScreen_Base.cpp
// MATCH 0x5f1898 _ZN26CTowerSelectionScreen_BaseC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEP19CGameSystemPointers
// MATCH 0x5f18e0 _ZN26CTowerSelectionScreen_BaseD2Ev
// MATCH 0x5f1970 _ZN26CTowerSelectionScreen_BaseD0Ev
// NEAR  0x5f1974 _ZN26CTowerSelectionScreen_Base14LoadTowerOrderEP11CGameScreenP16CDynamicScrollerRKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEE
// MATCH 0x5f2434 _ZN20SPreferredMonkeyInfoC2ERKS_
// MATCH 0x5f25a0 _ZN26CTowerSelectionScreen_Base15UpdatePreferredEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../bloon/json_wrapper.h"
#include "tower_selection_screen.h"
#include "dynamic_scroller.h"
#include "game_screen.h"
#include "logger.h"
#include "sprite.h"
#include "tower_selection_buttons.h"
#include "text_object.h"

CTowerSelectionScreen_Base::CTowerSelectionScreen_Base(const std::string &name, CGameSystemPointers *s)
    : CBloonsBaseScreen(name, s), game(0), lists(), unknown1a0(0), unknown1a8(0) {}

CTowerSelectionScreen_Base::~CTowerSelectionScreen_Base() {}

void CTowerSelectionScreen_Base::LoadTowerOrder(CGameScreen *screen, CDynamicScroller *const list, const std::string &file) {
  try {
    CJSONWrapper json(files);
    JSON_PropertyReader reader;
    json_spirit::mObject all = json.ReadObject(file);
    reader.SetObject(all);
    json_spirit::mArray items;
    reader.ReadValue(items, "Items");
    SPreferredMonkeyInfo preferred = *screen->data->GetPreferredMonkey();
    bool noPreferred = game->data->noPreferred;
    for (size_t i = 0; i < items.size(); i++) {
      reader.SetArray(items);
      json_spirit::mObject item;
      reader.ReadElement(item, i);
      reader.SetObject(item);
      std::string icon, name;
      std::string shortcut = "";
      bool broken = !reader.TryRead(icon, "Icon") || !reader.TryRead(name, "FactoryName");
      if (!broken) {
        unsigned long type = systems->towerFactory->Find(0, name);
        std::string towerFile = systems->towerFactory->GetFile(type);
        reader.TryRead(shortcut, "KeyboardShortcut");
        STowerInfo *info = systems->towerFactory->GetInfoByType(type);
        if (info->needsUnlock && !systems->profile->IsTowerUnlocked(type)) continue;
        CSprite *mark = 0;
        if (info->isNew && systems->profile->GetTowerXP(type) < 20) {
          SSpriteInfo *markInfo = textures->GetSpriteInfoPtr("in_game_hud", "new_tower_icon");
          mark = new CSprite(markInfo->width * -0.5f, markInfo->height * -0.5f, markInfo, false);
        }
        CTowerSelectionButtons *button = new CTowerSelectionButtons(
            type, textures->GetSpriteInfoPtr("in_game_hud", icon), textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box"), towerFile,
            icon, fonts->GetFont("oetztype_22_black_stroke"), mark, systems);
        button->Setup(shortcut.c_str()[0], systems);
        if (preferred.IsActive()) {
          std::map<std::string, unsigned>::iterator found = preferred.towers.find(name);
          if (found != preferred.towers.end()) {
            if (!noPreferred && game->systems->towers->Count(type) < found->second) button->ShowPreferred();
          }
        }
        list->Add(button);
      }
    }
  } catch (std::exception &e) {
    Logger::Get().Log("Game/Screens/Generic/Game/TowerSelectionScreen_Base.cpp", __PRETTY_FUNCTION__, 129, e.what());
  }
}

void CTowerSelectionScreen_Base::UpdatePreferred() {
  for (int l = 0; l < 2; l++) {
    CDynamicScroller *list = lists[l];
    if (!list) return;
    bool noPreferred = game->data->noPreferred;
    SPreferredMonkeyInfo preferred = *game->data->GetPreferredMonkey();
    if (preferred.IsActive()) {
      std::map<std::string, unsigned> towers = preferred.towers;
      int count = list->GetItems().size();
      for (int i = 0; i < count; i++) {
        CTowerSelectionButtons *button = (CTowerSelectionButtons *)list->GetItem(i);
        if (!button) continue;
        unsigned long type = button->GetType();
        std::string name = game->systems->towerFactory->Name(0, type);
        std::map<std::string, unsigned>::iterator found = towers.find(name);
        if (found == towers.end()) continue;
        if (!noPreferred && game->systems->towers->Count(type) < found->second) {
          if (!button->IsPreferred()) button->StartPreferred();
        } else {
          if (button->IsPreferred()) button->EndPreferred();
      }
    }
    }
  }
}
