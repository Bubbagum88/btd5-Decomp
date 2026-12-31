// BTD5
// MATCH 0x79c484 _ZNSt6__ndk114__split_bufferIN11CFilePolicy6SPlaceERNS_9allocatorIS2_EEED2Ev
// MATCH 0x79bc54 _ZN11CFilePolicyC2Ev
// MATCH 0x79bc88 _ZN11CFilePolicy9AddFolderE11eFileFolder
// MATCH 0x79bdd4 _ZNSt6__ndk16vectorIN11CFilePolicy6SPlaceENS_9allocatorIS2_EEE6insertENS_11__wrap_iterIPKS2_EEOS2_
// MATCH 0x79c108 _ZN11CFilePolicy8AddPlaceENS_5eTypeERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0x79c298 _ZNK11CFilePolicy9GetPlacesEv
// MATCH 0x79c2a0 _ZN11CFilePolicy7SetNameERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x79c2a4 _ZNSt6__ndk114__split_bufferIN11CFilePolicy6SPlaceERNS_9allocatorIS2_EEE9push_backEOS2_
#include "file_io.h"

CFilePolicy::CFilePolicy() : name("Unnamed"), isWritable(false) {}

void CFilePolicy::AddFolder(eFileFolder folder) {
  places.insert(places.begin(), SPlace(FOLDER, folder, ""));
  UpdateWritable();
}

void CFilePolicy::AddPlace(eType type, const std::string &p) {
  std::string path = p;
  if (type == PATH && path[path.length() - 1] != '/') path += '/';
  places.insert(places.begin(), SPlace(type, -1, path));
  UpdateWritable();
}

const std::vector<CFilePolicy::SPlace> &CFilePolicy::GetPlaces() const { return places; }

void CFilePolicy::SetName(const std::string &n) { name = n; }
