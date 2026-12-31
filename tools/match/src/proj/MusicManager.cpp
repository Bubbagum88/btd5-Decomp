// BTD5
// MATCH 0x7db418 __cxx_global_array_dtor
// MATCH 0x7dd494 _ZN13CMusicManagerC2EP11CBaseFileIO
// MATCH 0x7dd4b4 _ZN13CMusicManagerD2Ev
//
// What the music players of all platforms share.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "sound.h"

CMusicManager::CMusicManager(CBaseFileIO *files) : files(files), playing(false) {}

CMusicManager::~CMusicManager() {}
