// The bar with the special agents and the activated abilities on wide phones, beside the map.
// CAbilitiesSelectionScreen_Phone5 is in the binary, member names are ours.
#pragma once
#include <map>
#include <string>
#include "button.h"
#include "dynamic_scroller.h"
#include "events.h"
#include "game_screen.h"
#include "systems.h"

class CFont;
class CSprite;
class CSpriteButton;
struct SSpriteInfo;

struct SAgentIcon {
  SAgentIcon() : autoPlace(false) {}
  SAgentIcon(bool a, const std::string &i) : autoPlace(a), icon(i) {}
  bool autoPlace;                                  // a tap is enough, it finds its place itself
  std::string icon;
};
struct SAbilitiesSelectionData : public IScreenData {
  CGameScreen *screen;
};
struct SSpecialAgentScreenData : public IScreenData {
  SSpecialAgentScreenData() : unknown8(false) {}
  bool unknown8;
};

class CAbilitiesSelectionScreen_Phone5 : public CBloonsBaseScreen,
                                         public IButtonDelegate,
                                         public CDynamicScrollerDelegate,
                                         public CObserver<CTowerAddedManualWeaponEvent>,
                                         public CObserver<CTowerRemovedEvent>,
                                         public CObserver<CTowerRemovedManualWeaponEvent>,
                                         public CObserver<CTowerSpawnedEvent>,
                                         public CObserver<CTowerPurchaseAgentEvent>,
                                         public CObserver<CTowerLeveledUpEvent> {
public:
  CAbilitiesSelectionScreen_Phone5(CGameSystemPointers *s);  // 0x7134d4
  virtual ~CAbilitiesSelectionScreen_Phone5();     // 0x717650
  virtual void Init(IScreenData *data);            // 0x713644
  virtual void Uninit();                           // 0x71623c
  virtual void Update(const float &dt);            // 0x716a90
  virtual void UpdateInput(const float &dt);       // 0x7169b0
  virtual void Draw();                             // 0x716640
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x7163d8
  virtual void OnTap(CDynamicScroller *list, int item);      // 0x716e04, uses an ability or an agent
  virtual void OnDragOut(CDynamicScroller *list, int item);  // 0x71706c, takes an agent
  virtual void On(CTowerAddedManualWeaponEvent *event, bool *stop);    // 0x7174e8
  virtual void On(CTowerRemovedManualWeaponEvent *event, bool *stop);  // 0x717538
  virtual void On(CTowerRemovedEvent *event, bool *stop);              // 0x717550
  virtual void On(CTowerSpawnedEvent *event, bool *stop);              // 0x717568
  virtual void On(CTowerPurchaseAgentEvent *event, bool *stop);        // 0x717580
  virtual void On(CTowerLeveledUpEvent *event, bool *stop);            // 0x717598

  void LoadAgentIcons(std::map<unsigned long, SAgentIcon> &icons);     // 0x714e50
  void LoadAbilityIcons(std::map<unsigned, std::string> &icons);       // 0x715434
  void UpdateAgents(CDynamicScroller *list);       // 0x715918
  void UpdateAbilities(CDynamicScroller *list);    // 0x715e34
  void ShowInfo();                                 // 0x716554
  void UpdateAgentStates(CDynamicScroller *list);  // 0x716d2c
  bool IsAllowed(const unsigned long &type) const;  // 0x717438

private:
  CGameScreen *game;                               // +0x260
  CBasePositionableObject *panel;                  // +0x268, has no picture of its own
  CSpriteButton *infoButton;                       // +0x270
  CSprite *agentsBox, *abilitiesBox;               // +0x278, over the lists
  CSprite *unknown288, *unknown290;                // never made
  CDynamicScroller *agents, *abilities;            // +0x298
  CSpriteButton *left[2], *right[2];               // +0x2a8, of the agents and the abilities, up and down here
  CSprite *agentsBackground, *abilitiesBackground;  // +0x2c8
  SSpriteInfo *box, *greyBox;                      // +0x2d8, the same picture
  std::map<unsigned long, SAgentIcon> agentIcons;  // +0x2e8, by type of the tower
  std::map<unsigned, std::string> abilityIcons;    // +0x300, by type of the weapon
  boost::shared_ptr<CFont> abilityFont, agentFont;  // +0x318
};
