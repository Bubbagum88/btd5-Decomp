// CBossHealthBar: slides in when a boss comes.
// MATCH 0x4cac58 _GLOBAL__sub_I_BossHealthBar.cpp
// MATCH 0x4cb19c _ZN14CBossHealthBarC2EP19CGameSystemPointers4Vec2S2_RKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEj
// MATCH 0x4cbd80 _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEED2Ev
// MATCH 0x4cbd98 _ZN14CBossHealthBarD2Ev
// MATCH 0x4cbe50 _ZThn200_N14CBossHealthBarD1Ev
// MATCH 0x4cbe58 _ZN14CBossHealthBarD0Ev
// MATCH 0x4cbe70 _ZThn200_N14CBossHealthBarD0Ev
// MATCH 0x4cbe8c _ZN14CBossHealthBar4DrawEb
// MATCH 0x4cbe90 _ZN14CBossHealthBar6UpdateERKf
// MATCH 0x4cc094 _ZN14CBossHealthBar4ShowEbb
// MATCH 0x4cc280 _ZN14CBossHealthBar9SetHealthEf
// MATCH 0x4cc3a0 _ZN14CBossHealthBar2OnEP17CBloonPoppedEventPb
// MATCH 0x4cc3bc _ZThn200_N14CBossHealthBar2OnEP17CBloonPoppedEventPb
// MATCH 0x4cc3dc _ZNK10ObfuscatedIfE3GetEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/pixel_formats.h"
#include "boss_display.h"

CBossHealthBar::CBossHealthBar(CGameSystemPointers *s, Vec2 shownAt, Vec2 hiddenAt, const std::string &text, unsigned type)
    : systems(s), bar(0), left(0), right(0), clip(0), shownAt(shownAt), hiddenAt(hiddenAt), shown(false), unknown138(0) {
  Observe(s->events);
  MoveTo(hiddenAt);
  bar = new CBasePositionableObject;
  left = new CColouredQuad(Vec2(0, 2), Vec2(140, 20));
  left->SetAnchors(1, 3);
  left->UseMatrixOf(bar);
  left->SetColour(CColour(255, 0, 0, 255), 0);
  left->SetColour(CColour(255, 0, 0, 255), 3);
  left->SetColour(CColour(248, 252, 0, 255), 1);
  left->SetColour(CColour(248, 252, 0, 255), 2);
  right = new CColouredQuad(Vec2(140, 0), Vec2(140, 20));
  right->SetAnchors(1, 3);
  right->UseMatrixOf(left);
  right->SetColour(CColour(248, 252, 0, 255), 0);
  right->SetColour(CColour(248, 252, 0, 255), 3);
  right->SetColour(CColour(92, 212, 3, 255), 1);
  right->SetColour(CColour(92, 212, 3, 255), 2);
  clip = new BTD5::CScissorObject;
  clip->SetSize(Vec2(559, 26));
  clip->MoveTo(-0.5f, -7);
  bar->UseMatrixOf(clip);
  CSprite *sprite = new CSprite(0, -3, s->textures->GetSpriteInfoPtr("boss_defeat", "bar_highlight"), false);
  sprite->SetAnchors(1, 3);
  sprite->UseMatrixOf(left);
  sprite->SetScaleX(150);
  frame = new CCompoundSprite(Vec2(0, 0), s->textures->GetCompoundSprite("Assets/JSON/Bosses/", "boss_health_bar.json", true), 0);
  frame->UseMatrixOf(this);
  sprite = frame->GetPart(11);
  if (sprite) {
    std::string name = ToLower(systems->bloonTypes->Name(0, type));
    sprite->SetSprite(s->textures->GetSpriteInfoPtr("boss_defeat", name + "_icon"), true);
    sprite->UseSpriteSize();
  }
  clip->UseMatrixOf(frame);
  frame->GoTo(0);
  armour = new CCompoundSprite(
      Vec2(0, 0), s->textures->GetCompoundSprite("Assets/JSON/Bosses/", "dreadbloon_armoured_health.json", true), 0);
  armour->visible = false;
  armour->SetX(-40);
  armour->UseMatrixOf(frame);
  boost::shared_ptr<CFont> font = systems->fonts->Get("oetztype_24_black_stroke");
  level = new CTextObject(Vec2(0, 0), font, text);
  level->UseMatrixOf(frame);
  level->MoveTo(-146, -5);
  level->text63();
  if (level->GetWidth() > 60) {
    float k = 60 / level->GetWidth();
    level->SetScale(k, k);
  }
  CSprite *inside = frame->GetPart(5);
  clip->UseMatrixOf(inside);
  moveX = systems->transitions->Create(0, true);
  moveY = systems->transitions->Create(0, true);
}
CBossHealthBar::~CBossHealthBar() {
  DeleteChildren();
  systems->transitions->DeleteTransition(moveX);
  systems->transitions->DeleteTransition(moveY);
}
void CBossHealthBar::Draw(bool pass) { CBasePositionableObject::Draw(pass); }
void CBossHealthBar::Update(const float &dt) {
  frame->Update(dt);
  if (systems->transitions->IsRunning(moveX)) {
    visible = true;
    float x = systems->transitions->GetValue(moveX);
    SetX(x);
  }
  if (systems->transitions->IsRunning(moveY)) {
    visible = true;
    float y = systems->transitions->GetValue(moveY);
    SetY(y);
  }
  if (!systems->transitions->IsRunning(moveX) && !systems->transitions->IsRunning(moveY) && !shown) visible = false;
}
void CBossHealthBar::Show(bool show, bool force) {
  if (shown == show) return;
  if ((systems->transitions->IsRunning(moveX) || systems->transitions->IsRunning(moveY)) && !force) return;
  if (show) {
    systems->transitions->Set(moveX, GetX(), shownAt.x, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
    systems->transitions->Set(moveY, GetY(), shownAt.y, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
  } else {
    systems->transitions->Set(moveX, GetX(), hiddenAt.x, 0.3f, TRANSITION_ELASTIC_IN, 0, true);
    systems->transitions->Set(moveY, GetY(), hiddenAt.y, 0.3f, TRANSITION_ELASTIC_IN, 0, true);
  }
  shown = show;
}
void CBossHealthBar::SetHealth(float part) {
  clip->SetWidth(part * 559);
  frame->timeline->SetTime((1 - part) * 4, false);
  std::vector<BloonAbility *> shields = systems->bossAbilities->Get(8);
  if (shields.size() > 0) {
    BloonAbility *shield = shields[0];
    if (shield) {
      float left = shield->ShieldLeft();
      if (left == 0) {
        armour->visible = false;
      } else {
        armour->visible = true;
        armour->timeline->SetTime(left * armour->timeline->length, false);
      }
    }
  }
}
void CBossHealthBar::On(CBloonPoppedEvent *event, bool *) {
  if (event->bloon && event->bloon->boss) SetHealth(0);
}
