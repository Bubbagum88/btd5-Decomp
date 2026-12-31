// One prize on the odyssey results (COdysseyRewardItem, its name is in the binary; method and member names are ours).
#pragma once
#include "menu.h"
#include "particles.h"

class COdysseyRewardItem : public CBasePositionableObject {
public:
  COdysseyRewardItem(CTransitions *transitions, CSprite *icon, boost::shared_ptr<CFont> font, unsigned amount,
                     const std::string &format, SSpriteInfo *sparkle, SFloatColour colour);  // 0x508c38
  virtual ~COdysseyRewardItem();
  virtual void Draw(int layer);
  virtual void Update(const float &dt);
  virtual void vf46();

  void Appear();                                   // 0x509a50
  void Hide();                                     // 0x509a7c
  void FlyTo(Vec2 to);                             // 0x5092ac
  void UpdateText();                               // 0x509334
  void Fly();                                      // 0x509420
  bool HasCounted();                               // 0x50954c
  bool HasHidden();                                // 0x5095f4

  CTransitions *transitions;                       // +0xc8
  CSprite *icon;                                   // +0xd0
  CTextObject *text;                               // +0xd8
  int popUp, popOut;                               // +0xe0
  bool isShown, isHiding;                        // +0xe8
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
