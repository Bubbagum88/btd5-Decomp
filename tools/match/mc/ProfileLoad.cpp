// Opening the profile's zip file. The zip has a password; it stays out of this source.
// MATCH 0x7fd9e4 _ZN14CPlayerProfile4LoadEP18CProfile_CityStateb
// MATCH 0x7fe3fc _Z23decrypt_and_deserializeI11JSONArchive14CPlayerProfileEbRT0_P5IFileb
// MATCH 0x824630 _Z23decrypt_and_deserializeI11JSONArchive12CCityProfileEbRT0_P5IFileb
// MATCH 0x824798 _Z23decrypt_and_deserializeI11JSONArchive12CCityProfileEbRT0_NSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEb
#include <memory>
#include <boost/thread/lock_types.hpp>
#include <boost/thread/mutex.hpp>
#include "json_reader.h"
#include "archive_utilities.h"
#include "account.h"
#include "city_state_file.h"
#include "logger.h"
#include "profile.h"
#include "profile_control.h"
#include "special_events.h"

template <> void JSONInArchive::Load(CPlayerProfile &v);
template <> void JSONInArchive::Load(CCityProfile &v);
extern __attribute__((visibility("hidden"))) const char kProfilePassword[];
template <class T> std::string Format(const std::string &format, T value);  // 0x697650

void CPlayerProfile::Load(CProfile_CityState *const city, bool checkAccount) {
  synced = true;
  int oldCity = currentCity;
  unsigned oldLevel = cities.size() == 0 ? 0 : cities[oldCity].level.Get();
  Reset();
  CBaseFileIO *files = systems->files;
  std::string path = FilePath();
  const char *endings[3];
  endings[0] = "";
  endings[1] = ".new";
  endings[2] = ".old";
  unsigned long i = 0;
  C_ZipArchive *archive = 0;
  for (; i < 3; ++i) {
    std::string name = FilePath() + endings[i];
    unsigned long size;
    {
      std::unique_ptr<IFile> file(
          files->OpenFile(name, userKind == 1 ? systems->files->otherUserPolicy : systems->files->userPolicy, 1));
      if (!file) continue;
      size = file->Size();
    }
    if (!size) continue;
    std::string fullPath = files->FullPath(userKind, name);
    archive = files->OpenArchive(fullPath, 0, 1);
    if (!archive) {
      city_state::ReportError("bad_archive");
      continue;
    }
    break;
  }
  if (archive) {
    std::string error;  // stays empty
    std::unique_ptr<IFile> file(archive->OpenFile("Profile.data", 1, kProfilePassword));
    if (file) {
      if (!decrypt_and_deserialize<JSONArchive>(*this, file.get(), true)) {
        Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x24b, "Failed to read profile");
        city_state::ReportError("bad_profile");
      }
    } else {
      Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x251,
                        "Failed to open profile save: %s", error.c_str());
      city_state::ReportError("no_profile_file");
    }
  } else if (oldLevel >= 2 && oldCity == currentCity) {
    city_state::ReportError("no_archive");
  } else if (ServerClock::Get()->GetAccount().State() == 1) {
    city_state::ReportError("no_archive_maybe");
  }
  const AccountUser &user = Account::Get().User();
  if (checkAccount && hasAccountId && !(user.flags & 0x20) && accountId != user.id) {
    // Somebody else's file.
    if (archive) archive->Close();
    files->FileDelete(FilePath(), userKind == 1 ? systems->files->otherUserPolicy : systems->files->userPolicy);
    Reset();
    if (!systems->online130->GetFlags().offline && !systems->online130->GetFlags().d) control->Request(0);  // Save(0)
    city_state::ReportError("cs");
    archive = 0;
  }
  if (cities.empty()) {
    CCityProfile first;
    if (decrypt_and_deserialize<JSONArchive>(first, systems->files, "Assets/JSON/City/Default_City.save", systems->files->policy,
                                             true)) {
      first.terrainVersion = 1;
      cities.push_back(first);
    } else {
      cities.push_back(CCityProfile());
      Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x293, "Error loading default city");
    }
  }
  if (archive) {
    if (city) {
      std::string error;
      IFile *file = archive->OpenFile(Format("City_%d.data", currentCity), 1, kProfilePassword);
      if (file) {
        city_state::BinaryDeserialise(file, *city);
        delete file;
      } else {
        Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x2a4,
                          "Failed to open city state save: %s", error.c_str());
        city_state::ReportError("no_city_file");
      }
    }
    archive->Close();
  }
  if (cities.empty()) AddCity();
  for (std::vector<CCityProfile>::iterator c = cities.begin(); c != cities.end(); ++c) {
    c->systems = systems;
    c->SetProfile(systems->files, this);
  }
}
