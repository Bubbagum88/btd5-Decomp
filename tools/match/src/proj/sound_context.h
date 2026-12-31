#pragma once
class DroidSoundManager;
class CAudioPlayer;

// What the callback of a player gets. CCallbackContext is in the binary.
struct CCallbackContext {
  CCallbackContext(DroidSoundManager *manager, CAudioPlayer *player) : manager(manager), player(player) {}
  DroidSoundManager *manager;
  CAudioPlayer *player;  // +0x8
};
