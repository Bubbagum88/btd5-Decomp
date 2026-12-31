// The city state's file: a marker, a version, eight lists with their lengths, the attacks as encrypted JSON and
// four times.
// MATCH 0x7eb40c _ZN10city_state17BinaryDeserialiseEP5CFileR18CProfile_CityState
// MATCH 0x7ec0c8 _ZN10city_state15BinarySerialiseEP5CFileRK18CProfile_CityState
// MATCH 0x7ece94 _ZN10city_state11ReportErrorEPKc
// MATCH 0x69d164 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEESK_RKT_
// MATCH 0x7ed054 _ZN11ReportEvent4WithERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x66ff14 _ZN11JSONArchiveD2Ev
// MATCH 0x671ebc _ZNSt6__ndk112__deque_baseINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE5clearEv
// MATCH 0x671fd0 _ZNSt6__ndk112__deque_baseIN5boost7variantINS_6vectorIN11json_spirit9Pair_implINS4_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENSA_ISE_EEEEJNS3_INS4_10Value_implISD_EENSA_ISI_EEEEEEENSA_ISL_EEE5clearEv
// MATCH 0x748cd8 _ZN13JSONInArchive4LoadI11CAttackDataEEvRT_
// MATCH 0x74a91c _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKj11CAttackDataEEEEjS8_NS_4hashIjEENS4_8equal_toIjEEEEEixERS7_
// MATCH 0x74aa90 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKj11CAttackDataEEEEjS8_NS_4hashIjEENS4_8equal_toIjEEEEE18reserve_for_insertEm
// MATCH 0x74ac88 _ZN5boost9unordered6detail8node_tmpINSt6__ndk19allocatorINS1_8ptr_nodeINS3_4pairIKj11CAttackDataEEEEEEED2Ev
// MATCH 0x74acfc _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKj11CAttackDataEEEEjS8_NS_4hashIjEENS4_8equal_toIjEEEEE14create_bucketsEm
// MATCH 0x74c328 _ZN14JSONOutArchive4SaveI11CAttackDataEEvRKT_
// MATCH 0x74cd6c _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKj11CAttackDataEEEEjS8_NS_4hashIjEENS4_8equal_toIjEEEEE11delete_nodeEPNS1_10ptr_bucketE
// MATCH 0x7ebc88 _Z23decrypt_and_deserializeI11JSONArchiveN5boost9unordered13unordered_mapIj11CAttackDataNS1_4hashIjEENSt6__ndk18equal_toIjEENS7_9allocatorINS7_4pairIKjS4_EEEEEEEbRT0_NS7_12basic_stringIcNS7_11char_traitsIcEENSA_IcEEEEb
// MATCH 0x7ec4d8 _Z21serialize_and_encryptI11JSONArchiveN5boost9unordered13unordered_mapIj11CAttackDataNS1_4hashIjEENSt6__ndk18equal_toIjEENS7_9allocatorINS7_4pairIKjS4_EEEEEEEbRKT0_RNS7_12basic_stringIcNS7_11char_traitsIcEENSA_IcEEEE
// MATCH 0x7ed2b8 _ZNSt6__ndk16vectorI9SavedTileNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x7ed448 _ZNSt6__ndk16vectorI13SavedBuildingNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x7ed62c _ZNSt6__ndk16vectorI8SavedJobNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x7ed7bc _ZNSt6__ndk16vectorI10SavedTimerNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x7ed9a0 _ZNSt6__ndk16vectorI18SavedAircraftTimerNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x7edb30 _ZN13JSONInArchive4LoadIj11CAttackDataEERS_RN5boost9unordered13unordered_mapIT_T0_NS3_4hashIS6_EENSt6__ndk18equal_toIS6_EENSA_9allocatorINSA_4pairIKS6_S7_EEEEEE
// MATCH 0x7ede98 _ZN11JSONArchive9SerializeIN5boost9unordered13unordered_mapIj11CAttackDataNS1_4hashIjEENSt6__ndk18equal_toIjEENS7_9allocatorINS7_4pairIKjS4_EEEEEEEEbRKT_RKfRNS7_12basic_stringIcNS7_11char_traitsIcEENSA_IcEEEE
// MATCH 0x7ee010 _ZN14JSONOutArchive4SaveIj11CAttackDataEERS_RKN5boost9unordered13unordered_mapIT_T0_NS3_4hashIS6_EENSt6__ndk18equal_toIS6_EENSA_9allocatorINSA_4pairIKS6_S7_EEEEEE
// MATCH 0x74c5f4 _ZN11CAttackData9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x748e6c _ZN11CAttackData9SerializeI13JSONInArchiveEEvRT_S3_
// MATCH 0x725a7c _ZN14JSONOutArchive4SaveI11MVMOpponentEEvRKT_
// MATCH 0x725d48 _ZN11MVMOpponent9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x749b90 _ZN13JSONInArchive5FieldI11MVMOpponentEERS_RK10NamedValueIT_E
// MATCH 0x74a488 _ZN13JSONInArchive4LoadI11MVMOpponentEEvRT_
// MATCH 0x74a61c _ZN11MVMOpponent9SerializeI13JSONInArchiveEEvRT_S3_
#include "archive_utilities.h"
#include "city_state_file.h"
#include "report.h"

namespace city_state {

struct Header {
  int magic;
  int version;
};
struct Constants { int unknown0, magic; };
extern __attribute__((visibility("hidden"))) const Constants kConstants;   // 0x15b3350

template <class T> static inline void ReadList(CFile *file, std::vector<T> &list) {
  unsigned count = 0;
  file->Read(&count, sizeof count);
  list.resize(count);
  file->Read(list.data(), count * sizeof(T));
}

template <class T> static inline void WriteList(CFile *file, const std::vector<T> &list) {
  unsigned count = list.size();
  file->Write(&count, sizeof count, 0);
  file->Write(list.data(), count * sizeof(T), 0);
}

#define LOG(line, text)                                                                                          \
  Logger::Get().Log("Game/Objects/Profile/CityState.cpp",                                                        \
                    "void city_state::BinaryDeserialise(IFile *const, CProfile_CityState &)", line, text)

void BinaryDeserialise(CFile *file, CProfile_CityState &state) {
  unsigned size;
  Header header = {0, 0};
  file->Read(&header, sizeof header);
  if (header.magic != kConstants.magic) {
    LOG(92, "city state data doesn't have magic header");
    ReportError("bad_magic");
    return;
  }
  if (header.version != 1) {
    LOG(99, "city state profile is wrong version");
    ReportError("bad_version");
    return;
  }
  ReadList(file, state.tiles);
  ReadList(file, state.buildings);
  ReadList(file, state.jobs);
  ReadList(file, state.timers[0]);
  ReadList(file, state.timers[1]);
  ReadList(file, state.timers[2]);
  ReadList(file, state.timers[3]);
  ReadList(file, state.aircraft);
  if (state.tiles.empty()) ReportError("no_tiles");
  if (state.buildings.empty()) ReportError("no_buildings");
  {
    std::string text;
    size = 0;
    file->Read(&size, sizeof size);
    text.resize(size);
    file->Read(&text[0], size);
    if (!decrypt_and_deserialize<JSONArchive>(state.attacks, text, true)) state.attacks.clear();
  }
  file->Read(&state.times[0], 8);
  file->Read(&state.times[2], 8);
}

void BinarySerialise(CFile *file, const CProfile_CityState &state) {
  unsigned size;
  Header header = {kConstants.magic, 1};
  file->Write(&header, sizeof header, 0);
  WriteList(file, state.tiles);
  WriteList(file, state.buildings);
  WriteList(file, state.jobs);
  WriteList(file, state.timers[0]);
  WriteList(file, state.timers[1]);
  WriteList(file, state.timers[2]);
  WriteList(file, state.timers[3]);
  WriteList(file, state.aircraft);
  {
    JSONArchive archive;
    std::string text;
    if (!serialize_and_encrypt<JSONArchive>(state.attacks, text)) text = "";
    size = text.size();
    file->Write(&size, sizeof size, 0);
    file->Write(text.data(), size, 0);
  }
  file->Write(&state.times[0], 8, 0);
  file->Write(&state.times[2], 8, 0);
}

void ReportError(const char *type) {
  Reporter *reporter = Reporter::Get();
  reporter->Send(ReportEvent("loadCityError").With("type", type), 1, 0, 2);
}

}  // namespace city_state

template <class A> void MVMOpponent::Serialize(A &a, A &) {
  a.Field(NamedValue<std::string>("UserID", id));
  a.Field(NamedValue<std::string>("Name", name));
  a.Field(NamedValue<unsigned>("Level", level));
  a.Field(NamedValue<unsigned>("Honour", honor));
  a.Field(NamedValue<unsigned>("Avatar", avatar));
  a.Field(NamedValue<std::string>("Clan", clan));
}

template <class A> void CAttackData::Serialize(A &a, A &) {
  unsigned bloon;
  int level = -1;
  if (A::kReading)
    a.Field(NamedValue<unsigned>("StrongestBloon", bloon));
  else
    a.Field(NamedValue<unsigned>("StrongestBloon", unsigned(strongestBloon)));
  a.Field(NamedValue<unsigned>("Theme", theme));
  if (A::kReading)
    a.Field(NamedValue<int>("ResearchLevel", level));
  else
    a.Field(NamedValue<int>("ResearchLevel", int(researchLevel)));
  a.Field(NamedValue<bool>("ExtraStrong", extraStrong));
  a.Field(NamedValue<bool>("IsRevenge", isRevenge));
  a.Field(NamedValue<long>("Received", received));
  a.Field(NamedValue<std::string>("AttackMessageID", messageId));
  a.Field(NamedValue<MVMOpponent>("Attacker", attacker));
  if (A::kReading) {
    strongestBloon = bloon;
    researchLevel = level;
  }
}
