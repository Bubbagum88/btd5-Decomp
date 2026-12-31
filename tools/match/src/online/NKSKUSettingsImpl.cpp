// Gets the settings of this version of the app from the server: first the list of versions (the build map), then the file it names.
// MATCH 0x80be80 _GLOBAL__sub_I_NKSKUSettingsImpl.cpp
// MATCH 0x80c6c8 _ZN17NKSKUSettingsImplC2Ev
// MATCH 0x80c7fc _ZN17NKSKUSettingsImplD2Ev
// MATCH 0x80c924 _ZNK17NKSKUSettingsImpl8GetValueERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x80c9d4 _ZN17NKSKUSettingsImpl4LoadERK8SSystemsRKiS4_RKNSt6__ndk16vectorINS5_12basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEENSA_ISC_EEEERKSC_N5boost9function1IvPK7NKErrorEE
// MATCH 0x80cb04 _ZN5boost9function1IvPK7NKErrorEaSERKS4_
// MATCH 0x80cbc0 _ZN17NKSKUSettingsImpl11GetFileNameEiiNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x80cdb4 _ZN17NKSKUSettingsImpl12LoadBuildMapEbj
// MATCH 0x80d298 _ZN17NKSKUSettingsImpl5RetryEj
// MATCH 0x80d2b0 _ZN17NKSKUSettingsImpl24BuildMapDownloadCallbackEbRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_PK7NKErrorbj
// MATCH 0x80d718 _ZN17NKSKUSettingsImpl12LoadSettingsEbj
// MATCH 0x80dba8 _ZN17NKSKUSettingsImpl20FileDownloadCallbackEbRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_PK7NKErrorbj
// MATCH 0x80e13c _ZN17NKSKUSettingsImpl17ProcessCachedDataERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x80e4b8 _ZN17NKSKUSettingsImpl19ReadSKUSettingsFileEN5boost10shared_ptrI5IFileEERNSt6__ndk13mapINS4_12basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEN11json_spirit10Value_implINSC_10Config_mapISB_EEEENS4_4lessISB_EENS9_INS4_4pairIKSB_SG_EEEEEESB_
// MATCH 0x80e988 _ZN17NKSKUSettingsImpl21ProcessCachedBuildMapERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_bj
// MATCH 0x80f354 _ZN17NKSKUSettingsImpl9GetBranchENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS7_10Config_mapIS6_EEEE
// MATCH 0x80f62c _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE7get_objEv
// MATCH 0x80f674 _ZN12StringHelper6FormatIJiiPKcEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
// MATCH 0x80f8b4 _ZN32NKSKUSettingsCacheAvailableEventD0Ev
// MATCH 0x80f8b8 _ZN27NKSKUSettingsAvailableEventD0Ev
// MATCH 0x80f8bc _ZN25NKSKUSettingsUpdatedEventD0Ev
// MATCH 0x80f8c0 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf6Iv17NKSKUSettingsImplbRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEESG_PK7NKErrorbjEENS3_5list7INS3_5valueIPS7_EENS_3argILi1EEENSP_ILi2EEENSP_ILi3EEENSP_ILi4EEENSM_IbEENSM_IjEEEEEEE6manageERKNS1_15function_bufferERSZ_NS1_30functor_manager_operation_typeE
// MATCH 0x80f9b4 _ZN5boost6detail8function26void_function_obj_invoker4INS_3_bi6bind_tIvNS_4_mfi3mf6Iv17NKSKUSettingsImplbRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEESG_PK7NKErrorbjEENS3_5list7INS3_5valueIPS7_EENS_3argILi1EEENSP_ILi2EEENSP_ILi3EEENSP_ILi4EEENSM_IbEENSM_IjEEEEEEvbSG_SG_SJ_E6invokeERNS1_15function_bufferEbSG_SG_SJ_
// MATCH 0x80f9e8 _ZN5boost6detail15sp_counted_baseD2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <stdexcept>
#include <boost/bind.hpp>
#include "../ability/string_helper.h"
#include "../bloon/json_reader.h"
#include "../net/assert_reporter.h"
#include "hashlib.h"
#include "nk_endpoints.h"
#include "nk_manager.h"
#include "nk_sku_settings.h"

#define SOURCE "Networking/NKAPI/Impl/NKSKUSettingsImpl.cpp"

// 0x80c6c8
NKSKUSettingsImpl::NKSKUSettingsImpl() : appID(0), skuID(0), folder("."), loaded(false), loading(false), again(false), failed(false), cacheLoaded(false), loads(0) {}

// 0x80c7fc
NKSKUSettingsImpl::~NKSKUSettingsImpl() {}

// 0x80c924
json_spirit::mValue NKSKUSettingsImpl::GetValue(const std::string &name, bool useCache) const {
  json_spirit::mObject::const_iterator found = settings.find(name);
  if (found != settings.end()) return found->second;
  if (useCache) {
    found = cached.find(name);
    if (found != cached.end()) return found->second;
  }
  return json_spirit::mValue();
}

// 0x80c9d4: false if it is loading or has loaded already
bool NKSKUSettingsImpl::Load(const SSystems &systems, const int &app, const int &version, const std::vector<std::string> &names, const std::string &where, LoadCallback done) {
  bool wanted = loads < 1 && !loading;
  if (wanted) {
    files = systems.files;
    events = systems.events;
    appID = app;
    skuID = version;
    skus = names;
    folder = where;
    callback = done;
    file = GetFileName(app, version, "");
    LoadBuildMap(true, 1);
  }
  return wanted;
}

// 0x80cbc0
std::string NKSKUSettingsImpl::GetFileName(int app, int version, std::string name) {
  md5wrapper md5;
  std::string format = "%d_%d%s";
  std::string text = StringHelper::Format(format, app, version, name.c_str());
  return md5.getHashFromString(text);
}

// 0x80cdb4
void NKSKUSettingsImpl::LoadBuildMap(bool first, uint32_t n) {
  if (loading) {
    again = true;
    return;
  }
  loaded = false;
  loading = true;
  again = false;
  failed = false;
  std::string url = NKEndpoints::StaticDocuments(NKManager::Get()->GetSettings()->GetEnvironment()) + "/appdocs/%d/appdocs/skuBranch";
  std::string path = StringHelper::Format(url, appID);
  if (!fileClient.Download(path, boost::bind(&NKSKUSettingsImpl::BuildMapDownloadCallback, this, _1, _2, _3, _4, first, n), SHttpTimeoutOptions(), false, true)) {
    NKError error(kNKError_Internal, "Failed to send http request for SKU map");
    BuildMapDownloadCallback(false, "", "", &error, first, n);
  }
}

// 0x80d298
void NKSKUSettingsImpl::Retry(uint32_t n) {
  attempt = 0;
  LoadBuildMap(loads == 0, n);
}

// 0x80d2b0
void NKSKUSettingsImpl::BuildMapDownloadCallback(const bool success, const std::string &where, const std::string &name, const NKError *error, const bool first,
                                                 const uint32_t n) {
  loading = false;
  if (error) {
    REPORT(260, "Failed to download sku build map file '%s': %s\n%s\n%s", name.c_str(), error->name.c_str(), error->message.c_str(), error->fix.c_str());
    if (n < 3) {
      Fail(n);
    } else {
      ProcessCachedBuildMap(where, name, first, n);
    }
    return;
  }
  boost::shared_ptr<IFile> map;
  if (success) {
    std::string path = where + "/" + name;
    map = boost::shared_ptr<IFile>(files->OpenFile(path, files->policy, 1));
  }
  if (!ReadSKUBuildMapFile(map)) {
    REPORT(292, "Failed to read freshly downloaded SKU build map");
    if (n < 3) {
      Fail(n);
    } else {
      ProcessCachedBuildMap(where, name, first, n);
    }
  } else {
    LoadSettings(first, 1);
  }
}

// 0x80d718
void NKSKUSettingsImpl::LoadSettings(bool first, uint32_t n) {
  if (loading) return;
  loaded = false;
  loading = true;
  if (!fileClient.Download("nkapi", "skusettings", file + ".json", true, false, kPublicFile,
                           boost::bind(&NKSKUSettingsImpl::FileDownloadCallback, this, _1, _2, _3, _4, first, n), true)) {
    NKError error(kNKError_Internal, "Failed to send http request for SKU settings");
    FileDownloadCallback(false, "", "", &error, first, n);
  }
}

// 0x80dba8
void NKSKUSettingsImpl::FileDownloadCallback(const bool success, const std::string &where, const std::string &name, const NKError *error, const bool first,
                                             const uint32_t n) {
  loading = false;
  if (error || !success) {
    if (error) {
      REPORT(325, "Failed to download sku settings file '%s': %s\n%s\n%s", name.c_str(), error->name.c_str(), error->message.c_str(), error->fix.c_str());
    } else {
      REPORT(329, "Failed to download sku settings file '%s': no error but success == false", name.c_str());
    }
    if (n < 3) {
      Fail(n);
    } else {
      ProcessCachedData(where, name);
    }
    return;
  }
  loaded = true;
  ++loads;
  std::string path = where + "/" + name;
  boost::shared_ptr<IFile> data(files->OpenFile(path, files->policy, 1));
  if (data) etag = fileClient.GetEtag(path);
  if (!ReadSKUSettingsFile(data, settings, fileClient.GetChecksum(path))) {
    if (n < 3) {
      Fail(n);
    } else {
      ProcessCachedData(where, name);
    }
    REPORT(390, "Failed to read freshly downloaded SKU settings, all hope is lost?");
  } else if (events) {
    if (first) {
      if (callback) callback(NULL);
      events->Post(new NKSKUSettingsAvailableEvent());
    } else {
      events->Post(new NKSKUSettingsUpdatedEvent());
    }
  }
}

// 0x80e13c
void NKSKUSettingsImpl::ProcessCachedData(const std::string &where, const std::string &name) {
  if (cacheLoaded) return;
  std::string path = where + "/" + name;
  boost::shared_ptr<IFile> data(files->OpenFile(path, files->policy, 1));
  if (data) {
    if (ReadSKUSettingsFile(data, cached, fileClient.GetChecksum(path))) {
      cacheLoaded = true;
      events->Post(new NKSKUSettingsCacheAvailableEvent());
    } else {
      REPORT(203, "Failed to read cached SKU file into cached data?");
    }
  }
}

// 0x80e4b8
bool NKSKUSettingsImpl::ReadSKUSettingsFile(boost::shared_ptr<IFile> data, json_spirit::mObject &result, std::string checksum) {
  if (data) {
    std::string text;
    if (data->ReadString(text)) {
      try {
        CJSONWrapper reader(files);
        reader.unknown8 = true;
        std::string sum = FileChecksum(text);
        if (sum != checksum) throw std::runtime_error("SKU file: JSON Parse Error 0x02");
        json_spirit::mValue value;
        if (reader.ParseUnencryptedJSONData(text.data(), text.size(), value, true) && value.type() == json_spirit::obj_type) {
          json_spirit::mObject::const_iterator found = value.get_obj().find("settings");
          if (found != value.get_obj().end() && found->second.type() == json_spirit::obj_type) {
            result = found->second.get_obj();
            return true;
          } else {
            REPORT(520, "Couldn't find 'settings' object in SKU file");
          }
        } else {
          REPORT(525, "SKU file: JSON Parse Error 0x03");
        }
      } catch (std::runtime_error problem) {
        REPORT(530, "Failed to parse SKU file: %s", problem.what());
      }
    } else {
      REPORT(535, "Failed to read SKU file");
    }
  } else {
    REPORT(540, "Failed to open SKU file");
  }
  return false;
}

// 0x80e988
void NKSKUSettingsImpl::ProcessCachedBuildMap(const std::string &where, const std::string &name, bool first, uint32 n) {
  std::string path = where + "/" + name;
  boost::shared_ptr<IFile> map(files->OpenFile(path, files->policy, 1));
  if (map) {
    if (ReadSKUBuildMapFile(map)) {
      LoadSettings(first, n);
    } else {
      REPORT(235, "Failed to read cached build map?");
    }
  }
}

// 0x80ec98
bool NKSKUSettingsImpl::ReadSKUBuildMapFile(boost::shared_ptr<IFile> data) {
  if (data) {
    std::string text;
    if (data->ReadString(text)) {
      try {
        NKMessageResponse response;
        if (NKJSON::Parse(response, text) && response.error.type == "") {
          NKManager *manager = NKManager::Get();
          if (NKSignature::Verify(manager->GetSettings()->GetSession().token, manager->GetSecret(), response.data, response.sig)) {
            CJSONWrapper reader(files);
            json_spirit::mValue value;
            if (reader.ParseUnencryptedJSONData(response.data.data(), response.data.size(), value, true) && value.type() == json_spirit::obj_type) {
              std::string list = "Choosing SKU from list:";
              for (std::vector<std::string>::iterator it = skus.begin(); it != skus.end(); ++it) list += " " + *it;
              branch = "";
              for (std::vector<std::string>::iterator it = skus.begin(); it != skus.end(); ++it) {
                branch = GetBranch(*it, value);
                if (branch != "") {
                  sku = *it;
                  break;
                }
              }
              file = GetFileName(appID, skuID, branch);
              return true;
            } else {
              REPORT(453, "Failed to parse SKU build map");
            }
          } else {
            REPORT(458, "Failed to verify SKU build map file");
          }
        } else {
          REPORT(463, "Failed to parse SKU build map file");
        }
      } catch (std::runtime_error problem) {
        REPORT(468, "Failed to parse SKU build map");
      }
    } else {
      REPORT(473, "Failed to read string from SKU build map file");
    }
  } else {
    REPORT(478, "Failed to open sku build map file");
  }
  return false;
}

// 0x80f354
std::string NKSKUSettingsImpl::GetBranch(std::string name, json_spirit::mValue map) {
  std::string status, result;
  json_spirit::mObject::const_iterator found = map.get_obj().find(name);
  if (found != map.get_obj().end() && found->second.type() == json_spirit::obj_type) {
    const json_spirit::mObject object = found->second.get_obj();
    JSON_PropertyReader reader;
    reader.SetObject(object);
    reader.TryRead(status, "status");
    if (status != "deprecated") reader.TryRead(result, "branch");
  }
  return result;
}
