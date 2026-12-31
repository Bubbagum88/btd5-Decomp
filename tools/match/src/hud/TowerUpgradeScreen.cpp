// The panel of the picked tower: the part that the phone screens share.
// MATCH 0x5f7064 _GLOBAL__sub_I_TowerUpgradeScreen.cpp
// MATCH 0x5f76f0 _ZN19CTowerUpgradeScreenC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEP19CGameSystemPointers
// MATCH 0x5f7738 _ZN19CTowerUpgradeScreenD2Ev
// MATCH 0x5f77c8 _ZN19CTowerUpgradeScreenD0Ev
// MATCH 0x5f7860 _ZN19CTowerUpgradeScreen4InitEP11IScreenData
// MATCH 0x5f79e4 _ZN19CTowerUpgradeScreen6UninitEv
// MATCH 0x5f7a14 _ZN19CTowerUpgradeScreen14UpdateReticuleEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "tower_upgrade_screen.h"
#include "sprite.h"

CTowerUpgradeScreen::CTowerUpgradeScreen(const std::string &name, CGameSystemPointers *s)
    : CBloonsBaseScreen(name, s), tower(0), screen(0), reticule(0) {}

CTowerUpgradeScreen::~CTowerUpgradeScreen() {}

void CTowerUpgradeScreen::Init(IScreenData *data) {
  CBloonsBaseScreen::Init(data);
  reticule = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", "mortar_large_reticule.json", true), 0);
  reticule->visible = false;
}

void CTowerUpgradeScreen::Uninit() {
  CBloonsBaseScreen::Uninit();
  if (reticule) {
    delete reticule;
    reticule = 0;
  }
  tower = 0;
}

void CTowerUpgradeScreen::UpdateReticule() {
  if (!tower || !reticule) return;
  reticule->visible = tower->targetMode == CBaseTower::AIMS_UP;
  reticule->MoveTo(tower->aim);
  std::string file = "mortar_large_reticule.json";
  if (tower->targetMode == CBaseTower::AIMS_UP && tower->upgrades[0] > 0) file = "mortar_small_reticule.json";
  std::string folder = "Assets/JSON/WeaponSprites/";
  if (reticule->def->path != file + folder) {
    reticule->SetSprite(textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", file, true), true, true);
  }
}
