// The card of an achievement in the hall of fame. The class name is in the binary, member names are ours.
#pragma once
#include "card.h"

// The texts of an achievement, as HallOfFame.json has them.
struct SAchievementText {
  SAchievementText(std::string id_, std::string title_, std::string before_, std::string after_, bool replayable_) {
    id = id_;
    title = title_;
    textBefore = before_;
    textAfter = after_;
    replayable = replayable_;
  }
  std::string id;
  std::string title;                               // +0x18
  std::string textBefore;                          // +0x30, BackupDescriptionUnAchieved
  std::string textAfter;                           // +0x48, BackupDescriptionAchieved
  bool replayable;                                 // +0x60, always false
};

class CAchievementScrollerItem : public CCardUpgrades {
public:
  CAchievementScrollerItem(CSprite *icon, SAchievementText text, std::string title, float percent,
                           boost::shared_ptr<CFont> font, CCompoundSprite *background, CGameSystemPointers *systems,
                           IButtonDelegate *delegate, int index, boost::shared_ptr<CFont> percentFont);  // 0x4c1260
  virtual ~CAchievementScrollerItem() {}           // 0x4c1934
  virtual void Draw(bool withChildren);            // 0x4c1a10
  virtual void Update(const float &dt);            // 0x4c1a0c

  bool isUnfinished;                               // +0x24c, its icon is dark
  CColour tint;                                    // +0x250
  SAchievementText text;                           // +0x258
  int unknown2c0;                                  // never set
};
