// Which of the publisher's other games to advertise, with their pictures. Class name, file name and three method names from the binary.
// MATCH 0x7dd798 _GLOBAL__sub_I_NKCrossPromo.cpp
// MATCH 0x7ddd20 _ZN12NKCrossPromoC2EP9NKManagerP12NKFileClientP11CFileSystemP15CTextureManagerRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEE
// MATCH 0x7ddd5c _ZN12NKCrossPromo8DownloadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7dde38 _ZN12NKCrossPromo8OnPromosEbRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_PK7NKError
// MATCH 0x7de04c _ZNK12NKCrossPromo8GetPromoERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7de12c _ZN12NKCrossPromo10OnAppPromoEbRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_PK7NKErrori
// MATCH 0x7def98 _ZN12NKCrossPromo15DownloadNextAppEv
// MATCH 0x7df240 _ZN12NKCrossPromo9OnPictureEbRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_PK7NKErrori
// MATCH 0x7df974 _ZN6SPromoD2Ev
// MATCH 0x7dfa24 _Z13SetResolutionRNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12eTextureSize
// MATCH 0x7dfc20 _ZN12NKCrossPromo18ParsePromoDownloadERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x7e02c0 _ZN14SPromoDownloadD2Ev
// MATCH 0x7e0370 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf4Iv12NKCrossPromobRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEESG_PK7NKErrorEENS3_5list5INS3_5valueIPS7_EENS_3argILi1EEENSP_ILi2EEENSP_ILi3EEENSP_ILi4EEEEEEEE6manageERKNS1_15function_bufferERSX_NS1_30functor_manager_operation_typeE
// MATCH 0x7e0420 _ZN5boost6detail8function26void_function_obj_invoker4INS_3_bi6bind_tIvNS_4_mfi3mf4Iv12NKCrossPromobRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEESG_PK7NKErrorEENS3_5list5INS3_5valueIPS7_EENS_3argILi1EEENSP_ILi2EEENSP_ILi3EEENSP_ILi4EEEEEEEvbSG_SG_SJ_E6invokeERNS1_15function_bufferEbSG_SG_SJ_
// MATCH 0x7e0440 _ZNSt6__ndk16vectorI6SPromoNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x7e0654 _ZN6SPromoC2ERKS_
// MATCH 0x7e07d4 _ZNSt6__ndk114__split_bufferI6SPromoRNS_9allocatorIS1_EEED2Ev
// MATCH 0x7e0828 _ZNSt6__ndk19allocatorI6SPromoE7destroyEPS1_
// MATCH 0x7e08d8 _ZNSt6__ndk19allocatorI14SPromoDownloadE7destroyEPS1_
// MATCH 0x7e0988 _ZN14SPromoDownloadaSEOS_
// MATCH 0x7e0acc _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf5Iv12NKCrossPromobRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEESG_PK7NKErroriEENS3_5list6INS3_5valueIPS7_EENS_3argILi1EEENSP_ILi2EEENSP_ILi3EEENSP_ILi4EEENSM_IiEEEEEEE6manageERKNS1_15function_bufferERSY_NS1_30functor_manager_operation_typeE
// MATCH 0x7e0bc0 _ZN5boost6detail8function26void_function_obj_invoker4INS_3_bi6bind_tIvNS_4_mfi3mf5Iv12NKCrossPromobRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEESG_PK7NKErroriEENS3_5list6INS3_5valueIPS7_EENS_3argILi1EEENSP_ILi2EEENSP_ILi3EEENSP_ILi4EEENSM_IiEEEEEEvbSG_SG_SJ_E6invokeERNS1_15function_bufferEbSG_SG_SJ_
// MATCH 0x7e0be8 _ZNSt6__ndk16vectorI14SPromoDownloadNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x7e0e04 _ZN14SPromoDownloadC2ERKS_
// MATCH 0x7e0f8c _ZNSt6__ndk114__split_bufferI14SPromoDownloadRNS_9allocatorIS1_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../constants/pixel_formats.h"
#include <algorithm>
#include <boost/bind.hpp>
#include "../ability/string_helper.h"
#include "../bloon/json_reader.h"
#include "../net/assert_reporter.h"
#include "nk_manager.h"

#define SOURCE "Networking/NKAPI/NKCrossPromo.cpp"

std::string ToUpper(const std::string &text);        // 0x83c760

// 0x7ddd20
NKCrossPromo::NKCrossPromo(NKManager *m, NKFileClient *c, CFileSystem *f, CTextureManager *t, const std::string &p)
    : busy(false), done(false), manager(m), client(c), files(f), textures(t), wanted(0), finished(0), platform(p) {}

// 0x7ddd5c
void NKCrossPromo::Download(const std::string &path) {
  busy = client->Download(path, boost::bind(&NKCrossPromo::OnPromos, this, _1, _2, _3, _4));
  if (!busy) REPORT(0x4c, "Failed to start download for cross promotion file");
}

// 0x7dde38
void NKCrossPromo::OnPromos(bool ok, const std::string &folder, const std::string &file, const NKError *error) {
  wanted = 0;
  finished = 0;
  if (!error && ok) {
    CJSONWrapper reader(files);
    json_spirit::mObject object = reader.ReadObject(folder + "/" + file, files->policy);
    ParsePromoDownload(object);
    if (wanted == 0) done = true;
  }
  busy = IsBusy();
}

// 0x7de04c
const SPromo *NKCrossPromo::GetPromo(const std::string &tag) const {
  for (std::vector<SPromo>::const_iterator it = promos.begin(); it != promos.end(); ++it) {
    for (std::vector<std::string>::const_iterator t = it->tags.begin(); t != it->tags.end(); ++t) {
      if (*t == tag) return &*it;
    }
  }
  return NULL;
}

// 0x7de12c
void NKCrossPromo::OnAppPromo(bool ok, const std::string &folder, const std::string &file, const NKError *error, int app) {
  ++finished;
  if (!error && ok) {
    CJSONWrapper reader(files);
    json_spirit::mObject object = reader.ReadObject(folder + "/" + file, files->policy);
    if (ParseAppPromoDownload(object, app) == 0) {
      apps.erase(apps.begin());
      DownloadNextApp();
    }
  } else {
    apps.erase(apps.begin());
    DownloadNextApp();
  }
  busy = IsBusy();
}

// 0x7dfa24: puts the size of the pictures into an address
void SetResolution(std::string &url, eTextureSize size) {
  std::string::size_type at = url.find("{{RES}}");
  while (at != std::string::npos) {
    url.replace(at, 7, ToUpper(GetQualityName(size)));
    at = url.find("{{RES}}", at + 1);
  }
}

// 0x7de398
uint32_t NKCrossPromo::ParseAppPromoDownload(const json_spirit::mObject &object, const int32_t app) {
  uint32_t count = 0;
  try {
    JSON_PropertyReader reader;
    std::string link;
    {
      json_spirit::mObject links;
      reader.SetObject(object);
      reader.Read(links, "links");
      reader.SetObject(links);
      if (!reader.TryRead(link, platform)) reader.TryRead(link, "default");
    }
    if (!link.empty()) {
      json_spirit::mArray assets;
      reader.SetObject(object);
      reader.Read(assets, "assets");
      eTextureSize size = CTextureManager::GetQuality();
      std::string appTag = StringHelper::Format("appid-%d", manager->GetAppID());
      for (unsigned i = 0; i < assets.size(); ++i) {
        json_spirit::mObject asset;
        reader.SetArray(assets);
        reader.ReadElement(asset, i);
        reader.SetObject(asset);
        std::vector<std::string> tags;
        reader.Read(tags, "tags");
        std::string name;
        reader.TryRead(name, "name");
        if (std::find(tags.begin(), tags.end(), platform) != tags.end() && std::find(tags.begin(), tags.end(), appTag) != tags.end()) {
          std::string url;
          reader.Read(url, "url");
          std::string address = url;
          SetResolution(address, size);
          int id = nextID++;
          SPromoDownload download = {id, (unsigned)app, name, url, link, size, tags};
          downloads.push_back(download);
          ++count;
          client->Download(address, boost::bind(&NKCrossPromo::OnPicture, this, _1, _2, _3, _4, id));
        }
      }
    }
  } catch (const std::exception &e) {
    REPORT(0x15b, "%s", e.what());
  }
  return count;
}

// 0x7def98
void NKCrossPromo::DownloadNextApp() {
  if (apps.empty()) {
    if (downloads.size() == 0) done = true;
    return;
  }
  int app = apps.front();
  std::string address = NKEndpoints::StaticDocuments(manager->GetSettings()->GetEnvironment()) + "/appdocs/%d/appdocs/cross_promotion";
  std::string url = StringHelper::Format(address, app);
  ++wanted;
  client->Download(url, boost::bind(&NKCrossPromo::OnAppPromo, this, _1, _2, _3, _4, app));
}

// 0x7df240: tries again with a smaller picture
void NKCrossPromo::OnPicture(bool ok, const std::string &folder, const std::string &file, const NKError *error, int id) {
  for (std::vector<SPromoDownload>::iterator it = downloads.begin(); it != downloads.end(); ++it) {
    if (it->id == id) {
      if (!error && ok) {
        std::string path = folder + "/" + file;
        std::string::size_type dot = file.rfind('.');
        std::string type = dot == std::string::npos ? "" : file.substr(dot + 1);
        std::string name = dot == std::string::npos ? file : file.substr(0, dot);
        eTextureSize size = (eTextureSize)it->size;
        textures->CreateTexture(name, path, files->policy, GetFormat(type), size, false);
        SPromo promo = {it->app, it->name, name, it->link, it->tags};
        promos.push_back(promo);
        apps.clear();
        downloads.erase(it);
      } else {
        if (it->size-- > 1) {
          std::string url = it->url;
          SetResolution(url, (eTextureSize)it->size);
          client->Download(url, boost::bind(&NKCrossPromo::OnPicture, this, _1, _2, _3, _4, id));
        } else {
          downloads.erase(it);
        }
      }
      break;
    }
  }
  if (downloads.size() == 0) done = true;
  busy = wanted > finished || downloads.size() != 0;
  if (!busy && promos.size() == 0) DownloadNextApp();
}

// 0x7dfc20
void NKCrossPromo::ParsePromoDownload(const json_spirit::mObject &object) {
  try {
    JSON_PropertyReader reader;
    reader.SetObject(object);
    json_spirit::mObject promotions;
    reader.Read(promotions, "promotions");
    int app = manager->GetAppID();
    uint64_t now = manager->GetLocalTime();
    json_spirit::mArray list;
    reader.SetObject(promotions);
    reader.Read(list, StringHelper::Format("%d", app));
    for (int i = (int)list.size() - 1; i >= 0 && apps.size() < 3; --i) {
      reader.SetArray(list);
      json_spirit::mObject promotion;
      reader.ReadElement(promotion, i);
      reader.SetObject(promotion);
      uint64_t start = -1;
      reader.Read(start, "startTime");
      if (now >= start) {
        int other = 0;
        reader.Read(other, "appid");
        if (other != app) apps.push_back(other);
      }
    }
  } catch (const std::exception &e) {
    REPORT(0x18e, "%s", e.what());
  }
  DownloadNextApp();
}
