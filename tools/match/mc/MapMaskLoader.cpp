// Reads the .mask file of a track.
// MATCH 0x90a3ec _Z11LoadMapMaskRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEER8CMapMaskP11CBaseFileIO
#include "map_mask.h"
#include <string.h>

// Two numbers for the size, then runs: a count and the two points they repeat.
bool LoadMapMask(const std::string &name, CMapMask &mask, CBaseFileIO *files) {
  mask.Clear();
  IFile *file = files->OpenFile(name, files->policy, 1);
  if (!file) return false;
  unsigned width = 0, height = 0;
  file->Read(&width, 4);
  file->Read(&height, 4);
  mask.InitialiseMask(width, height);
  unsigned char *data = new unsigned char[mask.bytes];
  for (unsigned at = 0; at < width * height >> 1;) {
    unsigned short run = 0;
    file->Read(&run, 2);
    int count = run & 0xff;
    unsigned char value = run >> 8;
    for (int i = 0; i < count; ++i) data[at++] = value;
  }
  file->Close(0);
  delete file;
  memcpy(mask.data, data, mask.bytes);
  delete[] data;
  return true;
}
