// BTD5
// MATCH 0x78d8a4 _ZN13CSoundManager12ForgetPlayedEv
// MATCH 0x832eb8 _GLOBAL__sub_I_SoundManager.cpp
// MATCH 0x832ff4 _ZN13CSoundManagerC2EP11CBaseFileIO
// MATCH 0x833028 _ZN13CSoundManagerD2Ev
// MATCH 0x8330bc _ZN13CSoundManagerD0Ev
// MATCH 0x8330c0 _ZN13CSoundManager6UpdateEv
//
// What the sound players of all platforms share. See sound.h for the names.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "sound.h"

CSoundManager::CSoundManager(CBaseFileIO *files) : files(files) {}

CSoundManager::~CSoundManager() {}

void CSoundManager::Update() {}
