// The card of a tower in the almanac. The class name is in the binary.
#pragma once
#include "../hud/card.h"

struct STowerInfo;
class CParticleEmitter;
namespace PARTICLES { class CParticleModifier; }

class CTowerInfoItem : public CCard, public IButtonDelegate {
public:
  CTowerInfoItem(CSprite *avatar, CBasePositionableObject *glow, unsigned long type, STowerInfo *info, void *unknown1c8,
                 boost::shared_ptr<CFont> font, CBasePositionableObject *background, CGameSystemPointers *systems,
                 IButtonDelegate *delegate, CTransitions *transitions);  // 0x51f44c
  virtual ~CTowerInfoItem();                       // 0x521000
  virtual void OnDeleteChildren();                 // 0x521128
  virtual void vf49();                             // 0x521180, shows what the player has
  virtual void DisableButtons(bool on);            // 0x521534
  virtual void Draw(bool withChildren);            // 0x521558
  virtual void Update(const float &dt);            // 0x5217c8
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x522998, slot 54
  void Unlock();                                   // 0x521164, the names from here on are ours
  void PlayNew();                                  // 0x521d78, what the player got since the last time

  IButtonDelegate *delegate;                       // +0x198
  unsigned long type;                              // +0x1a0
  CSprite *avatar;                                 // +0x1a8
  CSprite *skinIcon;                               // +0x1b0
  STowerInfo *info;                                // +0x1b8
  CBasePositionableObject *glow;                   // +0x1c0, of a new tower
  struct SUnusedTexture {
    char pad0[0x18];
    std::string name;
  };
  SUnusedTexture *unknown1c8;                      // always 0
  CTextObject *name;                               // +0x1d0
  CCompoundSprite *bars[2];                        // +0x1d8, of the two paths
  CSprite *leftPips[4], *rightPips[4];             // +0x1e8, an upgrade that the player has
  CSpriteButton *infoButton;                       // +0x228
  CSprite *padlock;                                // +0x230
  CCompoundSprite *unlocking, *flare;              // +0x238
  CSpriteButton *unlockButton;                     // +0x248, for real money
  char pad250[0x20];
  CTextObject *complete;                           // +0x270, instead of the button
  bool isUnlocking;                                // +0x278
  bool hasNew;                                     // +0x279, upgrades
  bool isPlaying;                                  // +0x27a
  CParticleEmitter *sparkles, *pipSparkles;        // +0x280
  PARTICLES::CParticleModifier *gravity;           // +0x290
  std::vector<TRANS_ID> widths;                    // +0x298, of the new pips
  std::vector<CBasePositionableObject *> newPips;                  // +0x2b0
  CTransitions *transitions;                       // +0x2c8
  TRANS_ID wobble;                                 // +0x2d0, a new tower gets bigger for a moment
};
