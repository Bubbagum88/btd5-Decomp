// The card of a random or special mission in the lists of the two mission screens. CMissionInfoPanel is in the binary, member names are ours.
#pragma once
#include "track_selection.h"

class CMissionInfoPanel;
class IMissionInfoPanelListener {                  // the name is in the binary's type names
public:
  virtual void OnOverlayPlayed(CMissionInfoPanel *panel) = 0;
};
class CMissionInfoPanel : public CBaseScrollerItem {
public:
  enum eType { kRandom = 1, kSpecial = 2 };
  enum eMode { kEasy, kMedium, kHard, kDeflation = 4, kApopalypse = 5 };
  CMissionInfoPanel(CGameSystemPointers *systems, boost::shared_ptr<CFont> textFont, boost::shared_ptr<CFont> rewardFont,
                    boost::shared_ptr<CFont> smallFont);  // 0x4f3a60
  virtual ~CMissionInfoPanel();                    // 0x4f4120
  virtual void Draw(int layer);                    // 0x4f784c
  virtual void Update(const float &dt);            // 0x4f7728

  void SetRandom(int quest);                       // 0x4f43bc, the names of these are guesses
  void SetSpecial(const std::string &name);        // 0x4f6abc
  void ReadMissionFile(const std::string &file);   // 0x4f44f8, this and the next are in the binary
  void BuildGamePacket();                          // 0x4f6d00
  void TintAll(CBasePositionableObject *in, const CColour &colour);  // 0x4f6c08
  void SetAlphaOfAll(float alpha, CBasePositionableObject *in);      // 0x4f7630
  SGameScreenPacket *CreatePacket();               // 0x4f754c
  void HideOverlay();                              // 0x4f7598, "completed"
  void PlayOverlay();                              // 0x4f75d0

  bool unavailable;                                // +0xe8, none of its towers has been seen
  CGameSystemPointers *systems;                    // +0xf0
  CFontManager *fonts;
  CTextureManager *textures;
  IMissionInfoPanelListener *delegate;             // +0x108
  boost::shared_ptr<CFont> smallFont;              // +0x110
  CTextObject *text, *rewardText;                  // +0x120
  CCompoundSprite *panel;                          // +0x130
  CSprite *thumb, *rewardIcon;                     // +0x138
  CCompoundSprite *overlay;                        // +0x148
  int type;                                        // +0x150
  int quest;
  std::string special;                             // +0x158
  std::string id, description;                     // +0x170
  unsigned mode;                                   // +0x1a0
  std::string track;                               // +0x1a8
  unsigned rank;                                   // +0x1c0
  std::vector<std::string> lockedTowers, towers;   // +0x1c8, forbidden and allowed
  std::string titleKey, title;                     // +0x1f8
  std::string reward;                              // +0x228
  int rewardKind;                                  // +0x240, 0 = Monkey Money, 1 = XP
  int inventory;                                   // +0x244, how many towers the mission gives
  SGameScreenPacket *packet;                       // +0x248
  bool playing;                                    // +0x250
};

// What the game hands back to the random missions menu: the mission that was played and whether it was won.
struct CMissionSelectData : public IScreenData {
  CMissionSelectData() : quest(-1), won(false) {}
  int quest;                                       // +0x8
  bool won;                                        // +0xc
};

// What the game hands back to the special missions menu: the mission that was played and whether it was won.
struct CSpecialMissionSelectData : public IScreenData {
  CSpecialMissionSelectData() : won(false) {}
  std::string name;                                // +0x8
  bool won;                                        // +0x20
};
