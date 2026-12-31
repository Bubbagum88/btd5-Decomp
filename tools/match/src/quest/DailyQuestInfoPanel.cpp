// MATCH 0x4dd2b4 _ZN20CDailyQuestInfoPanel8ShowTimeEv
// MATCH 0x4dd40c _ZNSt6__ndk16vectorIP23CBasePositionableObjectNS_9allocatorIS2_EEED2Ev
// MATCH 0x4dd424 _ZNSt6__ndk16vectorIP16CParticleEmitterNS_9allocatorIS2_EEED2Ev
// MATCH 0x4dd43c _ZN20CDailyQuestInfoPanel7AnimateEfbf
// MATCH 0x4dd578 _ZN20CDailyQuestInfoPanel8SetScaleEfb
// MATCH 0x4dd5b4 _ZN20CDailyQuestInfoPanel6UpdateERKf
// MATCH 0x4de32c _ZN20CDailyQuestInfoPanelD2Ev
// MATCH 0x4de4cc _ZN20CDailyQuestInfoPanelD0Ev
// MATCH 0x4de4e4 _ZN20CDailyQuestInfoPanel16OnDeleteChildrenEv
// MATCH 0x4de5fc _ZN20CDailyQuestInfoPanel5ClaimEv
#include "daily_quest_panel.h"

void CDailyQuestInfoPanel::SetScale(float s, bool canMirror) {
  CBasePositionableObject::SetScale(s, canMirror);
  Animate(s, canMirror, 0);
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
  if (claimed) {
    for (size_t i = 0; i < 4; ++i) {
      if (transitions->IsPaused(bounce[i])) continue;
      float value = systems->transitions->GetValue(bounce[i]);
      if (i == rewards.size())
        title->SetScale(value, value);
      else
        rewards[i]->SetScale(Vec2(value, value));
      if (transitions->IsOver(bounce[i])) {
        systems->transitions->Reset(bounce[i]);
        systems->transitions->Pause(bounce[i]);
        if (!quest->unknownA4 && i == rewards.size()) {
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
    frame->SetScale(Vec2(scale, scale));
    icon->SetScale(Vec2(scale, scale));
    static_cast<CBasePositionableObject &>(*label).SetScale(Vec2(scale, scale));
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
    if (value < 0.8f && claimed) {
      claimed = false;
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
  if (owned) {
    delete owned;
    owned = 0;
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
  claimed = true;
  for (size_t i = 0; rewards.size() + 1 > i; ++i) transitions->Resume(bounce[i]);
}
