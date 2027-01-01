// NEAR 0x416b44 _ZN11CTipManager8InstanceEv
// MATCH 0x416ba4 _ZN11CTipManager5SetupEP19CGameSystemPointers
// MATCH 0x417cc4 _ZNK11CTipManager4TextEj
// MATCH 0x417d04 _ZNK11CTipManager5TitleEj
// MATCH 0x417d44 _ZNK11CTipManager5ImageEj
// CTipManager: the tips that the pop-ups show the first time (names of the members are ours).
// The singleton is 0xa0 bytes, built by Instance (not exact yet: static slot and field order).
#include <string>
#include <vector>
#include "../hud/text_object.h"
#include "../hud/systems.h"

class CTipManager {
public:
  static CTipManager *Instance();                  // 0x416b44
  void Setup(CGameSystemPointers *systems);        // 0x416ba4
  std::string Text(unsigned index) const;          // 0x417cc4, key from textKeys, looked up in CLoc
  std::string Title(unsigned index) const;         // 0x417d04, key from titleKeys, looked up in CLoc
  std::string Image(unsigned index) const;         // 0x417d44, plain name from imageNames

  CGameSystemPointers *systems;                    // +0x00
  CLoc *loc;                                       // +0x08
  char pad10[0x28 - 0x10];                         // +0x10 list, +0x20 size: zeroed by Instance
  std::vector<std::string> textKeys;               // +0x28
  std::vector<std::string> titleKeys;              // +0x40
  std::vector<std::string> imageNames;             // +0x58
  char pad70[0xa0 - 0x70];                         // +0x70..0x9f: more containers, not read here
};

CTipManager *CTipManager::Instance() {
  static CTipManager *instance = 0;
  if (instance) return instance;
  instance = new CTipManager();
  return instance;
}

void CTipManager::Setup(CGameSystemPointers *s) {
  systems = s;
  loc = s->loc;
}

std::string CTipManager::Text(unsigned index) const {
  if (index < textKeys.size()) return loc->GetText(textKeys[index], 0);
  return "";
}

std::string CTipManager::Title(unsigned index) const {
  if (index < titleKeys.size()) return loc->GetText(titleKeys[index], 0);
  return "";
}

std::string CTipManager::Image(unsigned index) const {
  if (index < imageNames.size()) return imageNames[index];
  return "";
}
