// One prize on the odyssey results: its picture pops up, a number counts up to the amount and both fly to where the
// screen collects them (COdysseyRewardItem, its name is in the binary; method and member names are ours).
// MATCH 0x508c38 _ZN18COdysseyRewardItemC2EP12CTransitionsP7CSpriteRKN5boost10shared_ptrI5CFontEEjRKNSt6__ndk112basic_stringIcNSA_11char_traitsIcEENSA_9allocatorIcEEEEP11SSpriteInfo12SFloatColour
// MATCH 0x509194 _ZN18COdysseyRewardItemD2Ev
// MATCH 0x509288 _ZN18COdysseyRewardItemD0Ev
// MATCH 0x5092a0 _ZN18COdysseyRewardItem4vf46Ev
// MATCH 0x5092ac _ZN18COdysseyRewardItem5FlyToE4Vec2
// MATCH 0x509334 _ZN18COdysseyRewardItem10UpdateTextEv
// MATCH 0x509420 _ZN18COdysseyRewardItem3FlyEv
// MATCH 0x50954c _ZN18COdysseyRewardItem10HasCountedEv
// MATCH 0x5095f4 _ZN18COdysseyRewardItem9HasHiddenEv
// MATCH 0x509680 _ZN18COdysseyRewardItem4DrawEi
// MATCH 0x5096e4 _ZN18COdysseyRewardItem6UpdateERKf
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "menu.h"
#include "particles.h"

static inline Vec2 Flat(const Vec3 &v) { return Vec2(v.x, v.y); }

class COdysseyRewardItem : public CBasePositionableObject {
public:
  COdysseyRewardItem(CTransitions *transitions, CSprite *icon, const boost::shared_ptr<CFont> &font, unsigned amount,
                     const std::string &format, SSpriteInfo *sparkle, SFloatColour colour);  // 0x508c38
  virtual ~COdysseyRewardItem();
  virtual void Draw(int layer);
  virtual void Update(const float &dt);
  virtual void vf46();

  void FlyTo(Vec2 to);                             // 0x5092ac
  void UpdateText();                               // 0x509334
  void Fly();                                      // 0x509420
  bool HasCounted();                               // 0x50954c
  bool HasHidden();                                // 0x5095f4

  CTransitions *transitions;                       // +0xc8
  CSprite *icon;                                   // +0xd0
  CTextObject *text;                               // +0xd8
  int popUp, popOut;                               // +0xe0
  bool unknowne8, isHiding;                        // +0xe8
  int flight, pulse, bounce;                       // +0xec
  float scale, pulseScale;                         // +0xf8
  CParticleEmitter *emitter;                       // +0x100
  PARTICLES::CParticleModifier *fade;              // +0x108
  int shown;                                       // +0x110
  int amount;                                      // +0x114
  std::string format;                              // +0x118
  Vec2 destination, current;                       // +0x130
  Vec2 from, out, in, to;                          // +0x140, the flight's Bezier curve
};

COdysseyRewardItem::COdysseyRewardItem(CTransitions *sequences, CSprite *icon, const boost::shared_ptr<CFont> &font,
                                       unsigned amount, const std::string &format, SSpriteInfo *sparkle,
                                       SFloatColour colour)
    : transitions(sequences), icon(icon), text(NULL), popUp(-1), popOut(-1), unknowne8(false), isHiding(false),
      scale(1.35f), pulseScale(1.45f), emitter(NULL), fade(NULL), shown(0), amount(amount), format(format),
      destination(0, 0), current(0, 0), from(0, 0), out(0, 0), in(0, 0), to(0, 0) {
  icon->SetParent(this);
  icon->ScaleTo(0);
  popUp = transitions->Create(0, true);
  transitions->AddStep(popUp, 0, 1.5f, 1, 0.4f, 6);
  transitions->Pause(popUp);
  popOut = transitions->Create(0, true);
  transitions->AddStep(popOut, scale, 0, 1, 0.15f, 0);
  transitions->Pause(popOut);
  flight = transitions->Create(0, 1, 0.5f, 3, 0, true);
  transitions->Pause(flight);
  text = new CTextObject(Vec2(0, 0), font, StringHelper::Format(this->format, shown));
  text->SetParent(this);
  text->SetPosition(Vec2(0, 40));
  text->SetColour(CColour(colour), 0);
  text->ScaleTo(0);
  pulse = transitions->Create(scale, pulseScale, 0.6f, 17, 0, true);
  transitions->Pause(pulse);
  transitions->SetRepeat(pulse, true);
  bounce = transitions->Create(0, true);
  transitions->AddStep(bounce, 1.5f, 2.3f, 1, 0.1f, 0);
  transitions->AddStep(bounce, 2.3f, 1.5f, 1, 0.1f, 0);
  transitions->Pause(bounce);
  if (sparkle) {
    fade = new PARTICLES::CFadeWithGrav();
    emitter = new CParticleEmitter(Flat(GetTotalPosition()), sparkle, NULL);
    emitter->SetCount(40);
    emitter->SetAngle(-90, 360);
    emitter->SetLife(1, 0.2f);
    emitter->SetUnknown78(100, 50);
    emitter->Add(fade);
    emitter->SetEnds(false, 0);
  }
}

COdysseyRewardItem::~COdysseyRewardItem() {
  transitions->DeleteTransition(pulse);
  if (icon) {
    delete icon;
    icon = NULL;
  }
  if (text) {
    delete text;
    text = NULL;
  }
  if (emitter) {
    delete emitter;
    emitter = NULL;
  }
  if (fade) {
    delete fade;
    fade = NULL;
  }
  transitions->DeleteTransition(popUp);
  transitions->DeleteTransition(popOut);
  transitions->DeleteTransition(flight);
  transitions->DeleteTransition(bounce);
}

void COdysseyRewardItem::vf46() {
  icon = NULL;
  text = NULL;
  emitter = NULL;
  fade = NULL;
}

void COdysseyRewardItem::FlyTo(Vec2 at) {
  destination = at;
  from = GetPosition();
  to = at;
  float nudge = 10;
  if (!(at.x < 0)) {
    nudge = 0;
    if (at.x > 0) nudge = -10;
  }
  out = Vec2(nudge, from.y - 60);
  in = Vec2(at.x, at.y - 30);
}

void COdysseyRewardItem::UpdateText() {
  if (shown != 0)
    text->SetText(StringHelper::Format(format, shown));
  else
    text->SetText("");
}

void COdysseyRewardItem::Fly() {
  if (!transitions->IsOver(flight)) {
    float t = transitions->Value(flight);
    Vec2 ab = Lerp(from, out, t);
    Vec2 bc = Lerp(out, in, t);
    Vec2 cd = Lerp(in, to, t);
    Vec2 abc = Lerp(ab, bc, t);
    Vec2 bcd = Lerp(bc, cd, t);
    Vec2 at = Lerp(abc, bcd, t);
    SetPosition(at);
    current = at;
  }
}

bool COdysseyRewardItem::HasCounted() {
  if (flight < 0) return true;
  if (transitions->IsOver(flight)) return amount == shown;
  return false;
}

bool COdysseyRewardItem::HasHidden() {
  if (popOut < 0) return true;
  return transitions->IsOver(popOut);
}

void COdysseyRewardItem::Draw(int layer) {
  vf41(0);
  icon->Draw(layer);
  if (emitter && !isHiding) emitter->Draw();
  text->Draw(layer & 1);
}

void COdysseyRewardItem::Update(const float &dt) {
  if (isHiding) {
    icon->ScaleTo(transitions->Value(popOut));
    text->ScaleTo(transitions->Value(popOut));
    return;
  }
  icon->ScaleTo(transitions->Value(popUp));
  if (transitions->IsMoving(bounce))
    text->ScaleTo(transitions->Value(bounce));
  else
    text->ScaleTo(transitions->Value(popUp));
  if (shown != amount) {
    if (transitions->IsOver(flight)) {
      int left = amount - shown;
      int step;
      if (left < 20)
        step = 1;
      else if (left < 100u)
        step = 5;
      else
        step = left < 500u ? 10 : 100;
      int next = shown + step;
      shown = next > amount ? amount : next;
      if (amount <= next) transitions->Resume(bounce);
    }
    UpdateText();
  }
  if (current.x != destination.x || current.y != destination.y) Fly();
  if (emitter) emitter->Update(dt);
  if (transitions->IsDone(popUp)) {
    if (emitter) {
      emitter->SetEnds(true, 0);
      emitter->SetPosition(Flat(GetTotalPosition()));
      emitter->Update(0.4f);
      emitter->SetEnds(false, 0);
      CSound::Play(13);
    }
    transitions->Resume(pulse);
  }
  if (transitions->IsOver(popUp)) icon->ScaleTo(transitions->Value(pulse));
}
