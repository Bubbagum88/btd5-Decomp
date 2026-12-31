// Makes the start of a battle from the "Setup" part of a game mode's file. The class name is in the binary.
#pragma once
#include "base_factory.h"
#include "game_setup.h"

class CGameSetupFactory : public CBaseFactory<SGameSetup, SGameSetup> {
public:
  CGameSetupFactory();                                                // 0x6d0780
  virtual SGameSetup *Create(const json_spirit::mObject &object);     // 0x6d0894
  virtual SGameSetup *Instantiate(SGameSetup *info);                  // 0x6d2538

  SGameSetup *base;              // +0xa0, what the next file changes, or null
  bool copiesBase;               // +0xa8, false: changes it in place
  bool adjusts;                  // +0xa9, adds the numbers of the file
};
