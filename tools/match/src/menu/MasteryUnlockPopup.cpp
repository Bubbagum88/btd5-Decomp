// CMasteryUnlockPopup: shows the mastery levels that were just reached, one page for each. CMasteryUnlockPopup and
// SMasteryUnlockData are in the binary, the other names are ours.
// MATCH 0x68ab14 _GLOBAL__sub_I_MasteryUnlockPopup.cpp
// MATCH 0x68b060 _ZN19CMasteryUnlockPopupC2EP19CGameSystemPointers
// MATCH 0x68b110 _ZN19CMasteryUnlockPopupD2Ev
// MATCH 0x68b114 _ZThn392_N19CMasteryUnlockPopupD1Ev
// MATCH 0x68b11c _ZN19CMasteryUnlockPopupD0Ev
// MATCH 0x68b134 _ZThn392_N19CMasteryUnlockPopupD0Ev
// MATCH 0x68b150 _ZN19CMasteryUnlockPopup4DrawEv
// MATCH 0x68b154 _ZN19CMasteryUnlockPopup4InitEP11IScreenData
// MATCH 0x68b2d4 _ZN19CMasteryUnlockPopup9AddLevelsEii
// MATCH 0x68bd3c _ZN19CMasteryUnlockPopup11UpdateInputERKf
// MATCH 0x68bd40 _ZN19CMasteryUnlockPopup6UpdateERKf
// MATCH 0x68bd44 _ZN19CMasteryUnlockPopup6UninitEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../bloon/string_helper.h"
#include "../hud/animation_system.h"
#include "../hud/colour.h"
#include "../hud/font.h"
#include "../hud/text_object.h"
#include "base_unlock_popup.h"
#include "menu_systems.h"
#include "object_scroller_item.h"

// The same as in the map selection, which opens this.
struct SMasteryUnlockData : public IScreenData {
  SMasteryUnlockData(int level, int before) : level(level), before(before) {}
  int level, before;                               // +0x8, the level now and the one before
};

class CMasteryUnlockPopup : public CBaseUnlockPopup {
public:
  CMasteryUnlockPopup(CGameSystemPointers *systems);  // 0x68b060
  virtual ~CMasteryUnlockPopup();                  // 0x68b110
  virtual void Init(IScreenData *data);            // 0x68b154
  virtual void Uninit();                           // 0x68bd44
  virtual void Update(const float &dt);            // 0x68bd40
  virtual void UpdateInput(const float &dt);       // 0x68bd3c
  virtual void Draw();                             // 0x68b150
  void AddLevels(int first, int last);             // 0x68b2d4, name is a guess
};

CMasteryUnlockPopup::CMasteryUnlockPopup(CGameSystemPointers *systems) : CBaseUnlockPopup("MasteryUnlockPopupScreen", systems) {}

CMasteryUnlockPopup::~CMasteryUnlockPopup() {}

void CMasteryUnlockPopup::Draw() { CBaseUnlockPopup::Draw(); }

void CMasteryUnlockPopup::Init(IScreenData *data) {
  SMasteryUnlockData *levels = static_cast<SMasteryUnlockData *>(data);
  CBaseUnlockPopup::Init(data);
  if (levels->level - levels->before > 1) AddArrows();
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_22_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(0), "shared_sheet");
  SetTitle(0xb2e);
  AddLevels(levels->before + 1, levels->level);
}

void CMasteryUnlockPopup::AddLevels(int first, int last) {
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
  for (int i = first; i <= last; i++) {
    std::string folder = "Assets/JSON/UILayout/";
    CCompoundSprite *panel = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "mastery_unlock.json", true), 0);
    panel->timeline->PlayToEnd(false);
    std::string level = systems->loc->GetText(StringHelper::Format("LOC_MASTERY_LEVEL_%d", i), 0);
    std::string title = StringHelper::Format(systems->loc->GetText(0xb2f, 0), level.c_str());
    std::string unlocked = systems->loc->GetText(StringHelper::Format("LOC_MASTERY_LEVEL_%d_UNLOCKED", i), 0);
    CTextObject *titleText, *text;
    titleText = new CTextObject(Vec2(0, 0), titleFont, title.c_str());
    text = new CTextObject(Vec2(0, 0), textFont, unlocked.c_str());
    text->SetAnchors(0, 3);
    text->SetWrapWidth(CScreen::Instance()->width * 0.8f, true);
    titleText->SetColour(kColourRed, 0);
    text->MoveTo(Vec2(0, 75));
    text->SetParent(panel);
    titleText->MoveTo(Vec2(0, -80));
    titleText->SetParent(panel);
    CBasePositionableObject *holder = new CBasePositionableObject;
    CCompoundSprite *flare = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, "spinning_flare.json", true), 0);
    flare->timeline->Loop(false);
    flare->SetParent(holder);
    panel->SetParent(holder);
    CObjectScrollerItem *item = new CObjectScrollerItem(holder);
    item->clips = true;
    scroller->Add(item);
  }
  scroller->ScrollTo(0);
  float offset = scroller->GetItem(0)->GetOffset();
  scroller->snaps = true;
  scroller->ScrollTo(-offset);
}

void CMasteryUnlockPopup::UpdateInput(const float &dt) { CBaseUnlockPopup::UpdateInput(dt); }

void CMasteryUnlockPopup::Update(const float &dt) { CBaseUnlockPopup::Update(dt); }

void CMasteryUnlockPopup::Uninit() { CBaseUnlockPopup::Uninit(); }
