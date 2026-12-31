// What the menus of src/menu use of the sounds and of the menu below them. All names are ours.
#pragma once
#include "../hud/base_screen.h"
#include "../hud/colour.h"

extern const CColour kColourPlayer;                 // 0xb851f4, these three names are guesses
extern const CColour kColourOff;                   // 0xb85204
extern const CColour kColourButton;                // 0xb8521c

class CGameMusicManager {
public:
  static CGameMusicManager *Instance();            // 0x415970
  void SetOn(bool on);                             // 0x415b5c, also in the profile
  bool IsOn() const { return isOn; }
  char pad0[0x10];
  bool isOn;                                       // +0x10
};
class CGameSoundManager {
public:
  static CGameSoundManager *Instance();            // 0x433664
  void SetOn(bool on);                             // 0x4336c4, also in the profile
  bool IsOn() const { return isOn; }
  bool isOn;
};
// The main menu, that moves away while a pop-up is open.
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
