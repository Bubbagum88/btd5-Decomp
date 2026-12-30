// Bloons by name or type, and what comes out of them.
// MATCH 0x6c1984 _ZN12_GLOBAL__N_117ApplyStatusEffectEjP6CBloon
// MATCH 0x6c28c4 _ZN13CBloonFactory14CreateChildrenEPK6CBloonRNSt6__ndk16vectorIPS0_NS3_9allocatorIS5_EEEE
// MATCH 0x6c2ae0 _ZN13CBloonFactory7GetInfoEj
// MATCH 0x6c2bb0 _ZN13CBloonFactory6CreateENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6c2cdc _ZN13CBloonFactory10GetPictureEj
#include "bloon.h"
#include "status_effect.h"
#include "logger.h"

namespace {
__attribute__((noinline)) void ApplyStatusEffect(const unsigned type, CBloon *const bloon) {
  switch (type) {
  case kCamo:
    bloon->ApplyStatus(new CCamoStatusEffect, false);
    break;
  case kRegen:
    bloon->ApplyStatus(new CRegenStatusEffect, false);
    break;
  default:
    Logger::Get().Log("Game/Factories/BloonFactory.cpp",
                      "void (anonymous namespace)::ApplyStatusEffect(const uint32, CBloon *const)", 0x28,
                      "Unknown status effect type '%#x' to apply to bloon at instantiation", type);
  }
}
}

// In freeplay and contested territory a bloon up to a ceramic gives one child instead of two.
void CBloonFactory::CreateChildren(const CBloon *bloon, std::vector<CBloon *> &out) {
  const SBloonInfo *info = GetInfo(bloon->GetTypeFlag());
  size_t n = info->children.size();
  if (bloon->GetTypeFlag() <= 0x800 && bloon->Has(kFreeplay | kContestedTerritory)) n = std::min<size_t>(n, 1);
  for (unsigned i = 0; i < n; ++i) {
    CBloon *child = Create(info->children[i]);
    if (info->childStatuses)
      for (unsigned bit = 0; bit < 32; ++bit)
        if (info->childStatuses & 1 << bit) ApplyStatusEffect(1 << bit, child);
    out.push_back(child);
  }
}

const SBloonInfo *CBloonFactory::GetInfo(unsigned type) { return Get(names.Name(0, type) + ".bloon"); }

CBloon *CBloonFactory::Create(std::string file) {
  const SBloonInfo *info = Get(file);
  return info ? SpawnCopy(info) : 0;
}

const SBloonInfo *CBloonFactory::GetPicture(unsigned type) { return Get(names.Name(4, type) + ".json"); }
