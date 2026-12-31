// The small files next to the profile: sound.settings, cmp.settings and ContestedTerritoryData.json, all encrypted like the profile.
// MATCH 0x69e9f4 _ZN13LocalSettings9SerializeI13JSONInArchiveEEvRT_S3_
// MATCH 0x738f5c _ZN14JSONOutArchive4SaveI28CContestedTerritoriesManagerEEvRKT_
// MATCH 0x7398cc _ZN13JSONInArchive4LoadI28CContestedTerritoriesManagerEEvRT_
// MATCH 0x69e2b8 _Z23decrypt_and_deserializeI11JSONArchive13LocalSettingsEbRT0_P5IFileb
// MATCH 0x7f9dc4 _Z21serialize_and_encryptI11JSONArchive13LocalSettingsEbRKT0_P5IFile
// MATCH 0x7a79ec _Z21serialize_and_encryptI11JSONArchive11CMPSettingsEbRKT0_P5IFile
// MATCH 0x734dd0 _ZN28CContestedTerritoriesManager4LoadEv
// MATCH 0x7350b4 _ZN28CContestedTerritoriesManager4SaveEv
// MATCH 0x69e420 _Z23decrypt_and_deserializeI11JSONArchive13LocalSettingsEbRT0_NSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEb
// MATCH 0x69e860 _ZN13JSONInArchive4LoadI13LocalSettingsEEvRT_
// MATCH 0x738abc _Z21serialize_and_encryptI11JSONArchive28CContestedTerritoriesManagerEbRKT0_P5IFile
// MATCH 0x738b98 _Z21serialize_and_encryptI11JSONArchive28CContestedTerritoriesManagerEbRKT0_RNSt6__ndk112basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEE
// MATCH 0x738de4 _ZN11JSONArchive9SerializeI28CContestedTerritoriesManagerEEbRKT_RKfRNSt6__ndk112basic_stringIcNS7_11char_traitsIcEENS7_9allocatorIcEEEE
// MATCH 0x739324 _Z23decrypt_and_deserializeI11JSONArchive28CContestedTerritoriesManagerEbRT0_P5IFileb
// MATCH 0x73948c _Z23decrypt_and_deserializeI11JSONArchive28CContestedTerritoriesManagerEbRT0_NSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEb
// MATCH 0x7a7ac8 _Z21serialize_and_encryptI11JSONArchive11CMPSettingsEbRKT0_RNSt6__ndk112basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEE
// MATCH 0x7a7d14 _ZN11JSONArchive9SerializeI11CMPSettingsEEbRKT_RKfRNSt6__ndk112basic_stringIcNS7_11char_traitsIcEENS7_9allocatorIcEEEE
// MATCH 0x7a7e8c _ZN14JSONOutArchive4SaveI11CMPSettingsEEvRKT_
// MATCH 0x8233a8 _Z21serialize_and_encryptI11JSONArchive13LocalSettingsEbRKT0_RNSt6__ndk112basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEE
// MATCH 0x8235f4 _ZN11JSONArchive9SerializeI13LocalSettingsEEbRKT_RKfRNSt6__ndk112basic_stringIcNS7_11char_traitsIcEENS7_9allocatorIcEEEE
// MATCH 0x82376c _ZN14JSONOutArchive4SaveI13LocalSettingsEEvRKT_
// MATCH 0x823a38 _ZN13LocalSettings9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x739a60 _ZN28CContestedTerritoriesManager9SerializeI13JSONInArchiveEEvRT_S3_
#include <boost/thread/lock_types.hpp>
#include <boost/thread/mutex.hpp>
#include "json_reader.h"
#include "account.h"
#include "archive_utilities.h"
#include "battle_setup.h"
#include "profile_control.h"
#include "special_events.h"

template <class A> void LocalSettings::Serialize(A &a, A &) {
  if (A::kReading) music = sounds = true;
  a.Field(NamedValue<bool>("Music", music));
  a.Field(NamedValue<bool>("SFX", sounds));
  a.Field(NamedValue<std::string>("Language", language));
  a.Field(NamedValue<int>("AnalyticsThrottle", analyticsThrottle));
  a.Field(NamedValue<long>("LastDLCTime", lastDlcTime));
  a.Field(NamedValue<bool>("SavedCacheTestFile", savedCacheTestFile));
  a.Field(NamedValue<bool>("EdgeScrollEnabled", edgeScroll));
  a.Field(NamedValue<bool>("CameraKeyboardControlEnabled", cameraKeys));
}

// cmp.settings: whether the question for consent has been shown. The name is ours.
struct CMPSettings {
  template <class A> void Serialize(A &a, A &) { a.Field(NamedValue<bool>("SeenCMP", seen)); }
  bool seen;
};

template <> inline void CContestedTerritoriesManager::Serialize(JSONInArchive &a, JSONInArchive &) {
  std::string text;
  a.Load(text);
  json_spirit::mValue value;
  json_spirit::read_string(text, value);
  rounds = value.get_obj();
}
template <> inline void CContestedTerritoriesManager::Serialize(JSONOutArchive &a, JSONOutArchive &) {
  a.Save(json_spirit::write_string(json_spirit::mValue(rounds)));
}

template bool decrypt_and_deserialize<JSONArchive>(LocalSettings &, IFile *, bool);
template bool serialize_and_encrypt<JSONArchive>(const LocalSettings &, IFile *);
template bool serialize_and_encrypt<JSONArchive>(const CMPSettings &, IFile *);

bool CContestedTerritoriesManager::Load() {
  std::string id = ServerClock::Get()->GetAccount().User().id;
  std::string name = "ContestedTerritoryData.json";
  std::string path = id + "/" + name;
  if (systems->files->Exists(path, systems->files->userPolicy)) {
    decrypt_and_deserialize<JSONArchive>(*this, systems->files, path, systems->files->userPolicy, true);
    return true;
  }
  return false;
}

void CContestedTerritoriesManager::Save() {
  std::string id = ServerClock::Get()->GetAccount().User().id;
  std::string name = "ContestedTerritoryData.json";
  std::string path = id + "/" + name;
  if (systems->files->Exists(path, systems->files->userPolicy)) systems->files->FileDelete(path, systems->files->userPolicy);
  serialize_and_encrypt<JSONArchive>(*this, systems->files, path, systems->files->userPolicy);
}
