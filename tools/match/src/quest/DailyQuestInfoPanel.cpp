// MATCH 0x4db3c4 _ZN20CDailyQuestInfoPanel13CreateRewardsEv
// MATCH 0x4dc6f8 _ZN20CDailyQuestInfoPanel4FillEv
// MATCH 0x4dcefc _ZN20CDailyQuestInfoPanel6LayoutEv
// MATCH 0x4dd2b4 _ZN20CDailyQuestInfoPanel8ShowTimeEv
// MATCH 0x4dd40c _ZNSt6__ndk16vectorIP23CBasePositionableObjectNS_9allocatorIS2_EEED2Ev
// MATCH 0x4dd424 _ZNSt6__ndk16vectorIP16CParticleEmitterNS_9allocatorIS2_EEED2Ev
// MATCH 0x4dd43c _ZN20CDailyQuestInfoPanel7AnimateEfbf
// MATCH 0x4dd578 _ZN20CDailyQuestInfoPanel8SetScaleEfb
// MATCH 0x4dd5b4 _ZN20CDailyQuestInfoPanel6UpdateERKf
// MATCH 0x4dda98 _ZN20CDailyQuestInfoPanel16CreateRewardIconENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_S6_
// MATCH 0x4de098 _ZN20CDailyQuestInfoPanel10AddSparkleEP23CBasePositionableObject
// MATCH 0x4de32c _ZN20CDailyQuestInfoPanelD2Ev
// MATCH 0x4de4cc _ZN20CDailyQuestInfoPanelD0Ev
// MATCH 0x4de4e4 _ZN20CDailyQuestInfoPanel16OnDeleteChildrenEv
// MATCH 0x4de5fc _ZN20CDailyQuestInfoPanel5ClaimEv
// MATCH 0x4de6a0 _ZNSt6__ndk16vectorIP16CParticleEmitterNS_9allocatorIS2_EEE6insertENS_11__wrap_iterIPKS2_EERS7_
#include "daily_quest_panel.h"

#define REPORT(line, ...) NKAssertReporter::Instance().Report("Game/Objects/UI/DailyQuestInfoPanel.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

void CDailyQuestInfoPanel::SetScale(float s, bool canMirror) {
  CBasePositionableObject::SetScale(s, canMirror);
  Animate(s, canMirror, 0);
}

void CDailyQuestInfoPanel::Fill() {
  heading->SetName(systems->quests->GetQuestDisplayName(quest).c_str());
  heading->SetScale(Vec2(0.8f, 0.8f));
  heading->RefreshVertices();
  if (heading->GetScaledWidth() > 240) {
    CTextObject *text = heading;
    float scale = 240 / text->GetScaledWidth();
    text->SetScale(Vec2(scale, scale));
  }
  heading->HideLetters();
  description->SetName(systems->quests->GetQuestDescription(quest).c_str());
  description->SetWrapWidth(210, true);
  description->SetScale(Vec2(0.9f, 0.9f));
  description->RefreshVertices();
  if ((int)description->GetLineCount() >= 3) {
    description->SetWrapWidth(250, true);
    description->SetScale(Vec2(0.8f, 0.8f));
  }
  description->HideLetters();
  int progressNow = quest->progress;
  int target = quest->target;
  int shown = progressNow > target ? target : progressNow;
  float width = barWidth * ((float)shown / (float)target);
  bar->SetClip(Vec2(width, CScreen::Instance()->height));
  std::string progress = StringHelper::Format("%d / %d", shown, target);
  status->SetName(progress.c_str());
  status->HideLetters();
  bool isLong = quest->isLong;
  std::string file = isLong ? "gold_cup.json" : "silver_cup.json";
  cup->SetSprite(systems->textures->GetCompoundSprite("Assets/JSON/UILayout/Daily Quests/", file.c_str(), true), true, true);
  cup->SetAlpha(quest->IsComplete() ? 1 : 0.5f, ALL_CORNERS);
  cup->SetX(isLong ? -158 : -159);
  cup->SetScale(Vec2(0, 0));
  if (quest->IsComplete()) {
    cup->timeline->Loop(false);
    check->timeline->Loop(false);
    check->visible = true;
    check->SetScale(Vec2(0, 0));
  } else {
    check->timeline->state = 0;
    check->visible = false;
  }
  CDailyQuestInfoPanel::OnDeleteChildren();
  rewardHolder->RemoveChildren();
  CreateRewards();
  ShowTime();
}

static inline std::string InlinedName(const CFlagStringConvertor &names, unsigned category, unsigned long value) {
  const CFlagStringConvertor::tCategory *c = names.GetCategoryPtr(category);
  if (!c) return "";
  int i = -1;
  switch (c->kind) {
  case CFlagStringConvertor::kFlags:
    while (value) {
      ++i;
      value >>= 1;
    }
    break;
  case CFlagStringConvertor::kNumbers: i = value; break;
  }
  if (i < 0 || (size_t)i >= c->names.size()) return "INVALID";
  return c->names[i];
}

void CDailyQuestInfoPanel::CreateRewards() {
  rewards.clear();
  CGameRewardData prize = quest->reward;
  int x = 16;
  if (prize.monkeyMoney) {
    unsigned money = prize.monkeyMoney;
    bool booster = systems->profile->HasUpgrade("btd5monkeymoneybooster_sub");
    bool boosted = systems->profile->HasRewardMultiplier();
    if (booster || boosted) {
      int multiplier = systems->profile->GetRewardMultiplier();
      float scale = booster ? multiplier * 1.5f : multiplier;
      money = scale * money;
    }
    std::string amount = StringHelper::Format("$%d", money);
    CBasePositionableObject *icon = CreateRewardIcon("daily_quests_money", amount.c_str(), "");
    icon->SetParent(rewardHolder);
    icon->MoveTo(16, 0);
    AddSparkle(icon);
    rewards.push_back(icon);
    x = 82;
  }
  if (!prize.agents.empty())
  for (CGameRewardData::Counts::iterator i = prize.agents.begin(); i != prize.agents.end(); ++i) {
    std::string name = InlinedName(systems->towerFactory->names, 0, i->first);
    std::string file = StringHelper::Format("daily_quests_%s", ToLower(name.c_str()).c_str());
    std::string amount = StringHelper::Format("%d", i->second);
    CBasePositionableObject *icon = CreateRewardIcon(file.c_str(), amount.c_str(), "plus_icon");
    icon->SetParent(rewardHolder);
    icon->MoveTo(x, 0);
    AddSparkle(icon);
    rewards.push_back(icon);
    x += 66;
  }
  if (!prize.towers.empty())
  for (CGameRewardData::Counts::iterator i = prize.towers.begin(); i != prize.towers.end(); ++i) {
    std::string name = InlinedName(systems->towerFactory->names, 0, i->first);
    std::string file = StringHelper::Format("daily_quests_%s", ToLower(name.c_str()).c_str());
    std::string amount = StringHelper::Format("%d", i->second);
    CBasePositionableObject *icon = CreateRewardIcon(file.c_str(), amount.c_str(), "plus_icon");
    icon->SetParent(rewardHolder);
    icon->MoveTo(x, 0);
    AddSparkle(icon);
    rewards.push_back(icon);
    x += 66;
  }
}

void CDailyQuestInfoPanel::Layout() {
  claimText->SetScale(Vec2(1, 1));
  float alpha;
  if (quest->IsComplete()) {
    if (quest->claimed) {
      claimButton->SetDisabled(true);
      claimText->SetText(systems->loc->GetText(0xb99, 0));
      stamp->SetSprite(systems->textures->GetSpriteInfoPtr("shared_sheet", "daily_challenge_complete"), true);
      stamp->visible = true;
      alpha = 0.5f;
    } else {
      claimButton->SetDisabled(false);
      claimText->SetText(systems->loc->GetText(0xb98, 0));
      stamp->visible = false;
      alpha = 1;
    }
  } else {
    claimText->SetText(systems->loc->GetText(0xb98, 0));
    claimButton->SetDisabled(true);
    stamp->visible = true;
    stamp->SetScale(Vec2(0.7f, 0.7f));
    stamp->SetSprite(systems->textures->GetSpriteInfoPtr("shared_sheet", "padlock_shared"), true);
    alpha = 0.5f;
  }
  claimText->RefreshVertices();
  float width = claimWidth - 10;
  if (claimText->GetScaledWidth() > width) {
    CTextObject *text = claimText;
    float scale = width / text->GetScaledWidth();
    text->SetScale(Vec2(scale, scale));
  }
  claimButton->SetAlpha(alpha, ALL_CORNERS);
  claimText->SetAlpha(alpha);
}

void CDailyQuestInfoPanel::ShowTime() {
  timeText->SetName(systems->quests->GetTimeText(quest).c_str());
}

void CDailyQuestInfoPanel::Animate(float scale, bool canMirror, float delay) {
  CBuildingName *name = heading;
  if (canMirror) {
    if (!(name->IsHidden() && scale > 0)) return;
    heading->SetDelay(delay + 0.1);
    description->SetDelay(delay + 0.2);
    float later = delay + 0.4;
    timeText->SetDelay(later);
    status->SetDelay(later);
    heading->Show();
    description->Show();
    timeText->Show();
    status->Show();
    transitions->Reset(fade);
    transitions->Resume(fade);
    hiding = false;
  } else {
    if (!(name->IsShown() && scale <= 1)) return;
    heading->SetDelay(0);
    description->SetDelay(0);
    timeText->SetDelay(0);
    heading->Hide();
    description->Hide();
    timeText->Hide();
    status->Hide();
    transitions->Reset(fade);
    transitions->Resume(fade);
    hiding = true;
  }
}

void CDailyQuestInfoPanel::Update(const float &dt) {
  if (claiming) {
    for (size_t i = 0; i < 4; ++i) {
      if (transitions->IsPaused(bounce[i])) continue;
      float value = systems->transitions->GetValue(bounce[i]);
      if (i == rewards.size())
        stamp->SetScale(value, value);
      else
        rewards[i]->SetScale(Vec2(value, value));
      if (transitions->IsOver(bounce[i])) {
        systems->transitions->Reset(bounce[i]);
        systems->transitions->Pause(bounce[i]);
        if (!quest->active && i == rewards.size()) {
          systems->transitions->Reset(pulse);
          transitions->Resume(pulse);
        }
      }
    }
  } else if (transitions->IsPaused(fade)) {
    if (nextQuest) {
      quest = nextQuest;
      nextQuest = 0;
      Fill();
      Layout();
      Animate(1, true, 0.3f);
    } else {
      changing = false;
    }
  } else {
    float value = systems->transitions->GetValue(fade);
    float scale = hiding ? 1 - value : value;
    cup->SetScale(Vec2(scale, scale));
    check->SetScale(Vec2(scale, scale));
    claimButton->SetScale(Vec2(scale, scale));
    reward->SetScale(Vec2(scale, scale));
    for (size_t i = 0; i < rewards.size(); ++i) rewards[i]->SetScale(Vec2(scale, scale));
    if (transitions->IsOver(fade)) {
      systems->transitions->Reset(fade);
      systems->transitions->Pause(fade);
    }
  }
  if (!transitions->IsPaused(pulse)) {
    float value = systems->transitions->GetValue(pulse);
    button->SetScale(Vec2(value, value));
    if (value < 0.8f && claiming) {
      claiming = false;
      Animate(1, false, 1);
    }
    if (transitions->IsOver(pulse)) {
      systems->transitions->Reset(pulse);
      systems->transitions->Pause(pulse);
    }
  }
  for (std::vector<CParticleEmitter *>::iterator it = emitters.begin(); it != emitters.end(); ++it) (*it)->Update(dt);
}

CDailyQuestInfoPanel::~CDailyQuestInfoPanel() {
  if (sparkle) {
    delete sparkle;
    sparkle = 0;
  }
  systems->transitions->DeleteTransition(pulse);
  systems->transitions->DeleteTransition(fade);
  for (int i = 0; i < 4; ++i) systems->transitions->DeleteTransition(bounce[i]);
}

void CDailyQuestInfoPanel::OnDeleteChildren() {
  while (emitters.end() != emitters.begin()) {
    if (emitters.front()) {
      delete emitters.front();
      emitters.front() = 0;
    }
    emitters.erase(emitters.begin());
  }
}

void CDailyQuestInfoPanel::Claim() {
  claimTime = (emitters.size() + 1) * 0.4f + 0.001f;
  systems->quests->GiveReward(quest);
  claiming = true;
  for (size_t i = 0; rewards.size() + 1 > i; ++i) transitions->Resume(bounce[i]);
}

CBasePositionableObject *CDailyQuestInfoPanel::CreateRewardIcon(std::string icon, std::string amount, std::string prefix) {
  CSprite *sprite = new CSprite(0, 0, systems->textures->GetSpriteInfoPtr("daily_quests", "daily_quests_prize"), false);
  SSpriteInfo *info = systems->textures->GetSpriteInfoPtr("quest_icons", icon.c_str());
  if (info) {
    CSprite *picture = new CSprite(0, 0, info, false);
    picture->SetParent(sprite);
  } else {
    REPORT(0x1f2, "Couldnt find the icon for the daily quest reward (%s)!!", icon.c_str());
  }
  if (amount != "") {
    float x = 16;
    if (prefix != "") {
      SSpriteInfo *unit = systems->textures->GetSpriteInfoPtr("quest_icons", prefix.c_str());
      if (unit) {
        CSprite *mark = new CSprite(16, 2, unit, false);
        mark->SetParent(sprite);
        x = 26;
      } else {
        REPORT(0x206, "Couldnt find the icon prefix for the daily quest reward (%s)!!", prefix.c_str());
      }
    }
    CTextObject *text = new CTextObject(Vec2(x, 0), smallFont, amount.c_str());
    text->SetParent(sprite);
    text->SetAnchor(1);
  }
  sprite->SetScale(Vec2(0, 0));
  return sprite;
}

void CDailyQuestInfoPanel::AddSparkle(CBasePositionableObject *on) {
  SSpriteInfo *info = systems->textures->GetSpriteInfoPtr("shared_sheet", "sparkle_shared");
  if (info) {
    if (!sparkle) sparkle = new PARTICLES::CFadeWithGrav;
    CParticleEmitter *emitter = new CParticleEmitter(Vec2(0, 0), info, 0);
    emitter->SetOwner(on);
    emitter->SetCount(18);
    emitter->SetAngle(-90, 360);
    emitter->SetLife(0.4f, 0.005f);
    emitter->SetUnknown78(35, 0);
    emitter->Add(sparkle);
    emitter->SetEnds(false, 0);
    emitters.insert(emitters.begin(), emitter);
  }
}
