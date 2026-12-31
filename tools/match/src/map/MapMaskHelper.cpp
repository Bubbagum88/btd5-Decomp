// Reads the .mask file of a track.
// MATCH 0x5562b8 _GLOBAL__sub_I_MapMaskHelper.cpp
// MATCH 0x556418 _ZN14CMapMaskHelper4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEER8CMapMaskP11CBaseFileIO
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include <string.h>
#include "../loaders/logger.h"
#include "file_io.h"
#include "map_mask.h"

class CBaseFileIO;
class CMapMaskHelper {
public:
  static const bool Load(const std::string &name, CMapMask &mask, CBaseFileIO *files);
};

// Two numbers for the size, then runs: a count and the two points they repeat.
const bool CMapMaskHelper::Load(const std::string &name, CMapMask &mask, CBaseFileIO *) {
  mask.Clear();
  try {
    CArchive *const archive = CArchives::Get().Find(name);
    if (archive == NULL) {
      Logger::Get().Log("Game/Objects/Maps/Masks/MapMaskHelper.cpp", __PRETTY_FUNCTION__, 0x25,
                        "Failed to get file path for %s", name.c_str());
    } else {
      std::string password;
      CFile *file = archive->Open(name, password);
      unsigned width = 0, height = 0;
      file->Read(&width, 4);
      file->Read(&height, 4);
      mask.InitialiseMask(width, height);
      unsigned char *data = new unsigned char[mask.bytes];
      for (unsigned at = 0; at < width * height >> 1;) {
        unsigned short run = 0;
        file->Read(&run, 2);
        unsigned char count = run & 0xff;
        unsigned char value = run >> 8;
        for (unsigned i = 0; i < count; ++i, ++at) data[at] = value;
      }
      delete file;
      memcpy(mask.data, data, mask.bytes);
      delete[] data;
    }
    return archive != 0;
  } catch (std::exception &) {
    Logger::Get().Log("Game/Objects/Maps/Masks/MapMaskHelper.cpp", __PRETTY_FUNCTION__, 0x51,
                      "Failed to load map mask from file %s", name.c_str());
    return false;
  }
}
