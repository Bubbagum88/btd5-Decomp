// The panel with the special agents and the activated abilities on phones, it slides in from below.
// CAbilitiesSelectionScreen_Phone is in the binary, member names are ours.
#pragma once
#include "../hud/abilities_selection_screen_phone5.h"
#include "../transition/transitions.h"

class CTextObject;

class CAbilitiesSelectionScreen_Phone : public CBloonsBaseScreen,
                                        public IButtonDelegate,
                                        public CDynamicScrollerDelegate,
                                        public CObserver<CRoundEndedEvent>,
                                        public CObserver<CLostGameEvent>,
                                        public CObserver<CTowerPurchaseAgentEvent> {
public:
  CAbilitiesSelectionScreen_Phone(CGameSystemPointers *s);  // 0x70de94
  virtual ~CAbilitiesSelectionScreen_Phone();      // 0x7125fc
  virtual void Init(IScreenData *data);            // 0x70dfcc
  virtual void Uninit();                           // 0x710008
  virtual void Show();                             // 0x7118a0
  virtual void OnPause();                          // 0x7118bc
  virtual void OnBack();                           // 0x7125c4
  virtual void Update(const float &dt);            // 0x710b7c
  virtual void UpdateInput(const float &dt);       // 0x710778
  virtual void Draw();                             // 0x710434
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x7101a4
  virtual void OnTap(CDynamicScroller *list, int item);      // 0x711238, uses an ability or an agent
  virtual void OnDragOut(CDynamicScroller *list, int item);  // 0x7114d8, takes an agent
  virtual void On(CRoundEndedEvent *event, bool *stop);      // 0x7123a0
  virtual void On(CLostGameEvent *event, bool *stop);        // 0x7123a8
  virtual void On(CTowerPurchaseAgentEvent *event, bool *stop);  // 0x71245c

  void UpdateAgents(CDynamicScroller *list);       // 0x70f598
  void UpdateAbilities(CDynamicScroller *list);    // 0x70fb10
  void SlideOut();                                 // 0x7102f4
  void ShowInfo();                                 // 0x710348
  void UpdateAgentStates(CDynamicScroller *list);  // 0x711160
  void LoadAbilityIcons(std::map<unsigned, std::string> &icons);       // 0x7118d8
  void LoadAgentIcons(std::map<unsigned long, SAgentIcon> &icons);     // 0x711dbc
  bool IsAllowed(const unsigned long &type) const;  // 0x712514

private:
  CGameScreen *game;                               // +0x230
  CSprite *panel;                                  // +0x238
  CSpriteButton *closeButton, *infoButton;         // +0x240
  CSprite *nameBox;                                // +0x250
  CTextObject *agentsTitle, *abilitiesTitle;       // +0x258
  CDynamicScroller *agents, *abilities;            // +0x268
  CSpriteButton *left[2], *right[2];               // +0x278, of the agents and the abilities
  CSprite *agentsBackground, *abilitiesBackground;  // +0x298
  SSpriteInfo *box, *greyBox;                      // +0x2a8, the same picture
  TRANS_ID slide;                                  // +0x2b8, 0 = below the screen, 1 = open
};
