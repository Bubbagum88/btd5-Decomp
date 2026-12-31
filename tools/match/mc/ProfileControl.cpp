// Saving the profile: a zip file with Profile.data and one file per city, first under another name. The zip has a password;
// it stays out of this source.
// MATCH 0x7f5b30 _ZN15CProfileControl7SaveNowEP11CBaseFileIOP13CEventManager
// MATCH 0x7f89dc _ZN15CProfileControl10SaveThreadEP11CBaseFileIOP13CEventManagerRKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEP14CPlayerProfileRKNS4_6vectorI18CProfile_CityStateNS8_ISG_EEEE
// MATCH 0x7f98f0 _ZN15CProfileControl17GetUploadIntervalEv
// MATCH 0x822184 _Z15ReportSaveErrorPKc
// MATCH 0x6a11f0 _ZN14CPlayerProfileD2Ev
// MATCH 0x6a32c0 _ZN5boost11unique_lockINS_5mutexEE4lockEv
// MATCH 0x6a3560 _ZN5boost5mutex4lockEv
// MATCH 0x6b5bd8 _ZNSt6__ndk16vectorIcNS_9allocatorIcEEE8__appendEm
// MATCH 0x821f44 _ZN18CProfile_CityStateD2Ev
// MATCH 0x822668 _ZNSt6__ndk16vectorI18CProfile_CityStateNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x822918 _ZNSt6__ndk16vectorI18CProfile_CityStateNS_9allocatorIS1_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS1_RS3_EE
// MATCH 0x822b0c _ZNSt6__ndk16vectorINS0_IcNS_9allocatorIcEEEENS1_IS3_EEE21__push_back_slow_pathIS3_EEvOT_
// MATCH 0x7f9814 _Z21serialize_and_encryptI11JSONArchive14CPlayerProfileEbRKT0_P5IFile
// MATCH 0x822180 _ZN12CSaveStartedD0Ev
// MATCH 0x822344 _ZN10CSaveEndedD0Ev
#include <memory>
#include <boost/thread/lock_types.hpp>
#include <boost/thread/mutex.hpp>
#include "json_reader.h"
#include "archive_utilities.h"
#include "city_state_file.h"
#include "logger.h"
#include "profile.h"
#include "profile_control.h"
#include "report.h"

template <> void JSONOutArchive::Save(const CPlayerProfile &v);
template <> void JSONOutArchive::Save(const LocalSettings &v);
double SecondsSinceStart();                 // 0xb880d8, a guess
void ReportSaveError(const char *type);     // 0x822184
extern int analyticsThrottle;               // 0x15b65f8
extern bool savedCacheTestFile;             // 0x15b65fc
extern long lastDlcTime;                    // 0x15b6600
extern __attribute__((visibility("hidden"))) const char kProfilePassword[];
template <class T> std::string Format(const std::string &format, T value);  // 0x697650

// Settings from the server.
class RemoteConfig {
public:
  static RemoteConfig *Get();                       // 0xc398f4
  const json_spirit::mObject &Values() const;       // 0xc39900
  bool IsReady() const;                             // 0xc39914
};

void CProfileControl::SaveNow(CBaseFileIO *files, CEventManager *bus) {
  {
    boost::unique_lock<boost::mutex> lock(mutex);
    if (saving) return;
    saving = true;
  }
  requested = false;
  if (profile->synced) {
    profile->lastSave = g_clock.now;
    CPlayerProfile *copy = new CPlayerProfile(*profile);
    boost::shared_ptr<MonkeyCityWorld> city = copy->systems->cityManager->state.lock();
    std::vector<CProfile_CityState> cities;
    if (city) {
      cities.resize(copy->cities.size());
      for (std::vector<CProfile_CityState>::iterator c = cities.begin(); c != cities.end(); ++c) c->Fill(*city);
    }
    SaveThread(files, bus, profile->FilePath(), copy, cities);
  } else {
    {
      boost::unique_lock<boost::mutex> lock(mutex);
      saving = false;
    }
  }
}

void CProfileControl::SaveThread(CBaseFileIO *files, CEventManager *bus, const std::string &path, CPlayerProfile *copy,
                                 const std::vector<CProfile_CityState> &cities) {
  bus->Post(new CSaveStarted);
  Reporter::Get()->SetFlag("In Save", "YES");
  std::string newPath = path + ".new";
  std::string fullPath = files->FullPath(copy->userKind, path);
  std::string newFullPath = files->FullPath(copy->userKind, newPath);
  std::vector<std::vector<char> > old;
  if (cities.empty()) {
    if (C_ZipArchive *archive = files->OpenArchive(fullPath, 0, 1)) {
      for (int i = 0; i < (int)copy->cities.size(); ++i) {
        std::unique_ptr<IFile> file(archive->OpenFile(Format("City_%d.data", i), 1, kProfilePassword));
        if (file) {
          old.push_back(std::vector<char>());
          old.back().resize(file->Size());
          file->Read(old.back().data(), old.back().size());
        }
      }
      archive->Close();
    }
  }
  if (cities.empty() && old.empty()) {
    Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x10f, "Cannot find city to save");
    ReportSaveError("no_city_data");
    {
      boost::unique_lock<boost::mutex> lock(mutex);
      saving = false;
    }
    return;
  }
  C_ZipArchive *archive = files->OpenArchive(newFullPath, 0, 2);
  if (!archive) {
    Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x11b, "Failed to open save archive");
    {
      boost::unique_lock<boost::mutex> lock(mutex);
      saving = false;
    }
    return;
  }
  IFile *file = archive->OpenFile("Profile.data", 2, kProfilePassword);
  if (!file) {
    Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x125,
                      "Failed to open profile file for saving");
    archive->Close();
    {
      boost::unique_lock<boost::mutex> lock(mutex);
      saving = false;
    }
    return;
  }
  if (!serialize_and_encrypt<JSONArchive>(*copy, file))
    Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x12e, "Failed to serialise profile");
  delete file;
  if (!cities.empty()) {
    std::string name = Format("City_%d.data", copy->currentCity);
    IFile *file = archive->OpenFile(name, 2, kProfilePassword);
    if (!file) {
      Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x13a,
                        "Failed to open city state file for saving (1)");
      ReportSaveError("error_writing_city");
      archive->Close();
      {
        boost::unique_lock<boost::mutex> lock(mutex);
        saving = false;
      }
      return;
    }
    city_state::BinarySerialise(file, cities[copy->currentCity]);
    delete file;
  } else if (!old.empty()) {
    bool written = false;
    // Every city goes under the current one's name.
    for (unsigned i = 0; i < old.size(); ++i) {
      std::string name = Format("City_%d.data", copy->currentCity);
      std::unique_ptr<IFile> file(archive->OpenFile(name, 2, kProfilePassword));
      if (file) {
        file->Write(old[i].data(), old[i].size(), 0);
        written = true;
      }
    }
    if (!written) {
      Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x156,
                        "Failed to open city state file for saving (2)");
      ReportSaveError("error_writing_city");
      archive->Close();
      {
        boost::unique_lock<boost::mutex> lock(mutex);
        saving = false;
      }
      return;
    }
  }
  archive->Close();
  std::string oldPath = path + ".old";
  files->FileDelete(oldPath, files->userPolicy);
  if (!files->FileRename(path, oldPath, files->userPolicy))
    Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x168,
                      "Failed to rename the current save file into the backup!!!");
  files->FileDelete(path, files->userPolicy);
  if (!files->FileRename(newPath, path, files->userPolicy))
    Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x16e,
                      "Failed to rename the new save file into the current!!!");
  {
    boost::unique_lock<boost::mutex> lock(mutex);
    saving = false;
  }
  bus->Post(new CSaveEnded);
  bool due = lastUpload == 0 || SecondsSinceStart() - lastUpload > GetUploadInterval();
  bool sent = false;
  switch (urgency) {
    case 3:
      sent = copy->Upload(false);
      break;
    case 0:
      if (due) sent = copy->Upload(false);
      break;
    case 2:
      sent = copy->Upload(true);
      break;
  }
  if (sent) lastUpload = SecondsSinceStart();
  std::unique_ptr<IFile> settingsFile(files->OpenFile("sound.settings", files->userPolicy, 2));
  if (settingsFile) {
    LocalSettings settings;
    settings.music = copy->music;
    settings.sounds = copy->sounds;
    settings.language = copy->language;
    settings.analyticsThrottle = analyticsThrottle;
    settings.lastDlcTime = lastDlcTime;
    settings.savedCacheTestFile = savedCacheTestFile;
    settings.edgeScroll = copy->flags68[0];
    settings.cameraKeys = copy->flags68[1];
    serialize_and_encrypt<JSONArchive>(settings, settingsFile.get());
    settingsFile.reset();
  }
  delete copy;
  urgency = 0;
  Reporter::Get()->SetFlag("In Save", "NO");
}

double CProfileControl::GetUploadInterval() {
  if (!intervalRead) {
    RemoteConfig *config = RemoteConfig::Get();
    if (config->IsReady()) {
      try {
        JSON_PropertyReader reader;
        reader.SetObject(config->Values());
        json_spirit::mObject values;
        if (reader.TryRead(values, "profile_config")) {
          reader.SetObject(values);
          reader.TryRead(uploadInterval, "upload_interval");
        }
        intervalRead = true;
      } catch (std::exception &e) {
        Logger::Get().Log("Game/Objects/Profile/PlayerProfile.cpp", __PRETTY_FUNCTION__, 0x1be, "Error loading profile config: %s", e.what());
      }
    }
  }
  return uploadInterval;
}

void ReportSaveError(const char *type) {
  Reporter *reporter = Reporter::Get();
  reporter->Send(ReportEvent("saveCityError").With("type", type), 1, 0, 2);
}
