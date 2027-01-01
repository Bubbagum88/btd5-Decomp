// What the menus of src/menu use of the sounds and of the menu below them. All names are ours.
#pragma once
#include "../hud/base_screen.h"
#include "../hud/colour.h"

extern const CColour kColourPlayer;                 // 0xb851f4, these three names are guesses
extern const CColour kColourOff;                   // 0xb85204
extern const CColour kColourButton;                // 0xb8521c

class CGameSystemPointers;
class C_GameMusicManager {
public:
  static C_GameMusicManager *Instance();            // 0x415970
  void Setup(CGameSystemPointers *systems);        // 0x415aa4
  void SetOn(bool on);                             // 0x415b5c, also in the profile
  void Play(std::string file);                     // 0x415f10
  void Push();                                     // 0x41603c, name is a guess
  void Pop();                                      // 0x416048
  bool IsOn() const { return isOn; }
  char pad0[0x10];
  bool isOn;                                       // +0x10
};
class C_GameSFXManager {
public:
  static C_GameSFXManager *Instance();            // 0x433664
  void Setup(CGameSystemPointers *systems);        // 0x4336a0
  void SetOn(bool on);                             // 0x4336c4, also in the profile
  void Play(int sound);                            // 0x4337fc
  static void PlayKnown(int id);                   // 0x433794, by place in its list of loaded sounds
  void SetGroup(int group, bool unknown);          // 0x4339fc
  int Find(std::string name);                      // 0x4342a4
  bool IsOn() const { return isOn; }
  bool isOn;
};
// The main menu, that moves away while a pop-up is open.
// Name is a guess.
class CTipManager {
public:
  static CTipManager *Instance();                  // 0x416b44
  void Setup(CGameSystemPointers *systems);        // 0x416ba4
  void Load();                                     // 0x416bb4
};
class CMenuUnderPopup : public CBaseScreen {
public:
  virtual void menu25();
  virtual void OnPopupOpened();                    // slot 26
  virtual void OnPopupClosed();                    // slot 27
};
// The whole class is in src/menu/CloudSaveSystem.cpp.
class CCloudSaveSystem {
public:
  virtual ~CCloudSaveSystem();
  bool IsUsable() const { return isSignedIn && isReady; }
  bool isSignedIn, isReady;                        // +0x8, names are guesses
};
