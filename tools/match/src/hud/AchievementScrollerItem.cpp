// CAchievementScrollerItem: an achievement in the hall of fame, with a bar for how much of it is done.
// MATCH 0x4c0d1c _GLOBAL__sub_I_AchievementScrollerItem.cpp
// MATCH 0x4c1260 _ZN24CAchievementScrollerItemC2EP7CSprite16SAchievementTextNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEfN5boost10shared_ptrI5CFontEEP15CCompoundSpriteP19CGameSystemPointersP15IButtonDelegateiSD_
// MATCH 0x4c17f8 _ZN16SAchievementTextC2ERKS_
// MATCH 0x4c18c8 _ZN16SAchievementTextD2Ev
// MATCH 0x4c1934 _ZN24CAchievementScrollerItemD2Ev
// MATCH 0x4c19d0 _ZThn296_N24CAchievementScrollerItemD1Ev
// MATCH 0x4c19d8 _ZN24CAchievementScrollerItemD0Ev
// MATCH 0x4c19f0 _ZThn296_N24CAchievementScrollerItemD0Ev
// MATCH 0x4c1a0c _ZN24CAchievementScrollerItem6UpdateERKf
// MATCH 0x4c1a10 _ZN24CAchievementScrollerItem4DrawEb
// MATCH 0x4c1a70 _ZN5CCard4vf49Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../bloon/string_helper.h"
#include "achievement_scroller_item.h"
#include "systems.h"

extern const CColour kColourMoney;                 // 0xb851f0

CAchievementScrollerItem::CAchievementScrollerItem(CSprite *icon_, SAchievementText text_, std::string title_, float percent,
                                                   boost::shared_ptr<CFont> font, CCompoundSprite *background_,
                                                   CGameSystemPointers *systems_, IButtonDelegate *delegate_, int,
                                                   boost::shared_ptr<CFont> percentFont)
    : CCardUpgrades(icon_, font, background_, systems_, delegate_, title_, "", systems_->textures->GetSpriteInfoPtr("shared_sheet", "green_xp_bar"),
                    percentFont, Vec2(0, -40)),
      isUnfinished(false), text(text_) {
  SetButtonText(systems_->loc->GetText(193, 0));
  AddButtonIcon(systems_->textures->GetSpriteInfoPtr("achievements", "share_buttono"), Vec2(-35, -5));
  float width = progress->GetScaledWidth() - 10;
  float part = percent / 100;
  progressIcon->SetScaleX((int)(part * width));
  MoveIcon(Vec2(0, -6));
  if (percent < 100) {
    isUnfinished = true;
    tint = CColour(0, 0, 0, 70);
  }
  progressText->SetText(StringHelper::Format("%d%%", (int)percent));
  progressText->SetColour(kColourMoney, 0);
}

void CAchievementScrollerItem::Update(const float &dt) { CCardUpgrades::Update(dt); }

void CAchievementScrollerItem::Draw(bool withChildren) {
  if (isUnfinished) icon->SetAllTints(tint);
  CCardUpgrades::Draw(true);
}
