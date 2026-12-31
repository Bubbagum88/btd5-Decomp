// The news in the main menu.
// MATCH 0x3a3cac _ZNK5boost6system12system_error4whatEv
// MATCH 0x3a3dcc _ZN9CNewsFeedC2EP11CBaseFileIOP15CTextureManager
// MATCH 0x3a3ea4 _ZN9CNewsFeedD2Ev
// MATCH 0x3a3f70 _ZNSt6__ndk110__list_impIP9SNewsItemNS_9allocatorIS2_EEED2Ev
// NEAR  0x3a3fcc _ZN9CNewsFeed9LoadLocalEP11CBaseFileIORKi
// NEAR  0x3a42dc _ZN9CNewsFeed17ParseJSONIntoListENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERNS0_4listIP9SNewsItemNS4_IS9_EEEE
// MATCH 0x3a4b10 _ZN5boost11unique_lockINS_5mutexEED2Ev
// MATCH 0x3a4b3c _ZN9CNewsFeed10LoadEventsEv
// MATCH 0x3a5220 _ZN9CNewsFeed20AddEventDataFromJSONENSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEES7_S7_
// MATCH 0x3a5594 _ZN9CNewsFeed8GetImageEP9SNewsItemRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE
// MATCH 0x3a5f24 _ZN9CNewsFeed7AddItemEP9SNewsItemRNSt6__ndk14listIS1_NS2_9allocatorIS1_EEEE
// MATCH 0x3a5fd0 _ZN9CNewsFeed21ImageDownloadCallbackEbRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_PK7NKError
// MATCH 0x3a6718 _ZNK7NKError5IsSetEv
// MATCH 0x3a682c _ZN9CNewsFeed14GetTexturePathENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3a694c _ZN9CNewsFeed9LoadImageEP10SNewsImageNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE
// MATCH 0x3a6a50 _ZN5boost9function4IvbRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_PK7NKErrorED2Ev
// MATCH 0x3a6a90 _ZN7NKErrorD2Ev
// MATCH 0x3a6ae4 _ZN9CNewsFeed12GetNewEventsEv
// MATCH 0x3a6bf8 _ZL7IsNewerP9SNewsItemS0_
// MATCH 0x3a6c40 _ZN9CNewsFeed7GetNewsEv
// MATCH 0x3a7144 _ZN9CNewsFeed12UnloadImagesEv
// MATCH 0x3a7234 _ZN4Json12StyledWriterD2Ev
// MATCH 0x3a7304 _ZN4Json6ReaderD2Ev
// MATCH 0x3a73c0 _ZN5boost6system12system_errorD0Ev
// MATCH 0x3a73fc _ZN5boost15throw_exceptionINS_21thread_resource_errorEEEvRKT_
// MATCH 0x3a7544 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED1Ev
// MATCH 0x3a75a8 _ZN5boost16exception_detail19error_info_injectorINS_21thread_resource_errorEED2Ev
// MATCH 0x3a760c _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEEC1ERKS4_
// MATCH 0x3a7710 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED0Ev
// MATCH 0x3a777c _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEE5cloneEv
// MATCH 0x3a77c8 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEE7rethrowEv
// MATCH 0x3a7814 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED1Ev
// MATCH 0x3a787c _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED0Ev
// MATCH 0x3a78ec _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEE5cloneEv
// MATCH 0x3a7940 _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEE7rethrowEv
// MATCH 0x3a7994 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED1Ev
// MATCH 0x3a7a00 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED0Ev
// MATCH 0x3a7a74 _ZN5boost16exception_detail19error_info_injectorINS_21thread_resource_errorEED0Ev
// MATCH 0x3a7ae0 _ZThn56_N5boost16exception_detail19error_info_injectorINS_21thread_resource_errorEED1Ev
// MATCH 0x3a7b48 _ZThn56_N5boost16exception_detail19error_info_injectorINS_21thread_resource_errorEED0Ev
// MATCH 0x3a7bb8 _ZN5boost21thread_resource_errorD0Ev
// MATCH 0x3a7bf4 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEEC1ERKS5_NS5_9clone_tagE
// MATCH 0x3a7cf8 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEEC1ERKS5_
// MATCH 0x3a7ddc _ZNSt6__ndk112__deque_baseIN4Json6Reader9ErrorInfoENS_9allocatorIS3_EEE5clearEv
// MATCH 0x3a7f28 _ZNSt6__ndk112__deque_baseIPN4Json5ValueENS_9allocatorIS3_EEED2Ev
// MATCH 0x3a7fe4 _ZN5boost11unique_lockINS_5mutexEE4lockEv
// MATCH 0x3a80a0 _ZN5boost15throw_exceptionINS_10lock_errorEEEvRKT_
// MATCH 0x3a81e8 _ZN5boost10lock_errorC2EiPKc
// MATCH 0x3a8244 _ZN5boost6system12system_errorD2Ev
// MATCH 0x3a8278 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a82dc _ZN5boost16exception_detail19error_info_injectorINS_10lock_errorEED2Ev
// MATCH 0x3a8340 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEEC1ERKS4_
// MATCH 0x3a8444 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a84b0 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE5cloneEv
// MATCH 0x3a84fc _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE7rethrowEv
// MATCH 0x3a8548 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a85b0 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a8620 _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE5cloneEv
// MATCH 0x3a8674 _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE7rethrowEv
// MATCH 0x3a86c8 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a8734 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a87a8 _ZN5boost16exception_detail19error_info_injectorINS_10lock_errorEED0Ev
// MATCH 0x3a8814 _ZThn56_N5boost16exception_detail19error_info_injectorINS_10lock_errorEED1Ev
// MATCH 0x3a887c _ZThn56_N5boost16exception_detail19error_info_injectorINS_10lock_errorEED0Ev
// MATCH 0x3a88ec _ZN5boost10lock_errorD0Ev
// MATCH 0x3a8928 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEEC1ERKS5_NS5_9clone_tagE
// MATCH 0x3a8a2c _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEEC1ERKS5_
// NEAR  0x3a8b10 _ZN5boost9algorithm6detail20transform_range_copyINSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_NS1_9to_lowerFIcEEEET_RKT0_T1_
// MATCH 0x3a8bcc _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf4Iv9CNewsFeedbRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEESG_PK7NKErrorEENS3_5list5INS3_5valueIPS7_EENS_3argILi1EEENSP_ILi2EEENSP_ILi3EEENSP_ILi4EEEEEEEE6manageERKNS1_15function_bufferERSX_NS1_30functor_manager_operation_typeE
// MATCH 0x3a8c7c _ZN5boost6detail8function26void_function_obj_invoker4INS_3_bi6bind_tIvNS_4_mfi3mf4Iv9CNewsFeedbRKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEESG_PK7NKErrorEENS3_5list5INS3_5valueIPS7_EENS_3argILi1EEENSP_ILi2EEENSP_ILi3EEENSP_ILi4EEEEEEEvbSG_SG_SJ_E6invokeERNS1_15function_bufferEbSG_SG_SJ_
// MATCH 0x3a8c9c _ZNSt6__ndk14listIP9SNewsItemNS_9allocatorIS2_EEE6__sortIPFbS2_S2_EEENS_15__list_iteratorIS2_PvEESB_SB_mRT_
// MATCH 0x3a8ec0 _ZNSt6__ndk14listIP9SNewsItemNS_9allocatorIS2_EEE6insertINS_21__list_const_iteratorIS2_PvEEEENS_15__list_iteratorIS2_S8_EES9_T_SC_PNS_9enable_ifIXsr25__is_cpp17_input_iteratorISC_EE5valueEvE4typeE
#include "news_feed.h"
#include "../proj/assert_reporter.h"
#include "../proj/renderable.h"
#include <boost/algorithm/string/case_conv.hpp>
#include <boost/bind.hpp>
#include <memory>
#include "nk_file_client.h"
extern const char *const kNewsEvent;  // 0xb00fb8, "btd5_news"
extern const char *const kBossEvent;  // 0xb00fd0, "btd5_boss"
// As in nk_module.h, which cannot be included here.
enum eNKError { kNKError_None, kNKError_Internal };
struct NKError {
  NKError(const eNKError &t, const std::string &m, const std::string &n = "", const std::string &f = "", int c = -1) : type(t), name(n), message(m), fix(f), code(c) {}
  bool IsSet() const { return type != kNKError_None || message != "" || name != "" || fix != ""; }  // 0x3a6718
  eNKError type;
  std::string name, message, fix;
  int code;
};
extern NKFileClient fileClient;  // 0xbf90e0
// As in nk_manager.h, which cannot be included here either.
class NKManager;
// Alignment 1 gives the game's adrp+add before the load; why the game has it is not known.
typedef NKManager *tManagerPtr __attribute__((aligned(1)));
extern __attribute__((visibility("hidden"))) tManagerPtr gManager;  // 0xbf9e20
class NKManager {
public:
  NKManager();  // 0x7f6700
  static NKManager *Get() {
    if (!gManager) gManager = new NKManager;
    return gManager;
  }
  int64_t GetTime();  // 0x7f6cf0

private:
  char data[0x90];
};

// The parts of screen/special_events.h used here, which cannot be included either.
class __attribute__((visibility("hidden"))) CSpecialEvents {
public:
  class SpecialEvent {
  public:
    virtual ~SpecialEvent();
    std::string type, id;               // +0x8
    json_spirit::mObject metadata;      // +0x38
    char unknown50[0xa8];
  };
  static CSpecialEvents *Get();                                                              // 0x833428
  bool IsRunning(const std::string &type, unsigned long time) const;                          // 0x834980
  std::vector<SpecialEvent *> AllRunning(const std::string &type, unsigned long time) const;  // 0x834c84
};
class __attribute__((visibility("hidden"))) CBTD5SpecialEvents : public CSpecialEvents {
public:
  struct BossEvent : SpecialEvent {
    virtual ~BossEvent();
    json_spirit::mObject newsData;      // +0xf8
  };
};

std::string ReplaceAll(const std::string &s, const std::string &from, const std::string &to);  // 0x83c254
void UnloadTexture(const std::string &name);                                                  // 0x8298d4
eTextureType GetFormat(const std::string &name);                                               // 0x846224
std::string GetQualityName(const eTextureSize &quality);                                        // 0x8460b8

#define SOURCE "Game/NewsFeed.cpp"
#define REPORT(line, ...) NKAssertReporter::Instance().Report(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)

static const Vec2 imageSize(164, 52);

CNewsFeed::CNewsFeed(CBaseFileIO *files, CTextureManager *textures)
    : files(files), textures(textures), unknown80(false), downloading(0), lastSeen(0) {}

CNewsFeed::~CNewsFeed() {}

bool CNewsFeed::AddEventDataFromJSON(json_spirit::mObject object, std::string event, std::string type) {
  SNewsItem *item = new SNewsItem;
  try {
    JSON_PropertyReader reader;
    reader.SetObject(object);
    reader.TryRead(item->title, "Title");
    reader.TryRead(item->text, "Text");
    reader.TryRead(item->url, "URL");
    reader.TryRead(item->image, "Image");
    reader.TryRead(item->imageContent, "ImageContent");
    reader.TryRead(item->newsID, "NewsID");
    if (item->image == "") {
      REPORT(0xc3, "No image specified for NewsFeed data");
      return false;
    }
    GetImage(item, item->image);
    AddItem(item, events);
    item->event = event;
    item->type = type;
    return true;
  } catch (const std::exception &) {
  }
  return false;
}

void CNewsFeed::ParseJSONIntoList(std::string text, tNewsItemList &list) {
  try {
    Json::Value root;
    Json::Reader reader;
    Json::StyledWriter writer;
    if (reader.parse(text, root, true) && root.isMember("count") && root.isMember("hash") && root.isMember("items")) {
      Json::Value count = root["count"];
      if (count.asInt() > 0) {
        Json::Value hash = root["hash"];
        Json::Value items = root["items"];
        for (size_t i = 0; i < items.size(); ++i) {
          const Json::Value entry = items[(Json::ArrayIndex)i];
          Json::Value title = entry["title"];
          Json::Value content = entry["content"];
          Json::Value imageContent = entry.get("image-content", Json::Value(""));
          Json::Value appId = entry["app_id"];
          Json::Value link = entry["link"];
          Json::Value picture = entry["image"];
          Json::Value id = entry["id"];
          Json::Value version = entry["version"];
          if (version.asInt() >= minVersion) {
            SNewsItem *item = new SNewsItem;
            item->text = content.asString();
            item->title = title.asString();
            item->imageContent = imageContent.asString();
            item->unknown60 = appId.asInt();
            item->url = link.asString();
            item->image = picture.asString();
            item->newsID = id.asInt();
            item->unknown84 = version.asInt();
            item->event = "";
            item->type = "";
            GetImage(item, item->image);
            AddItem(item, list);
          }
        }
      }
    }
  } catch (...) {
    REPORT(0x272, "Error parsing NewsFeed JSON");
  }
}

void CNewsFeed::LoadEvents() {
  for (tNewsItemList::iterator it = events.begin(); it != events.end();) it = events.erase(it);
  unsigned long time = NKManager::Get()->GetTime();
  if (CSpecialEvents::Get()->IsRunning(kNewsEvent, time)) {
    std::vector<CSpecialEvents::SpecialEvent *> running = CSpecialEvents::Get()->AllRunning(kNewsEvent, time);
    for (size_t i = 0; i < running.size(); ++i)
      AddEventDataFromJSON(running[i]->metadata, running[i]->id, kNewsEvent);
    unknown80 = true;
  }
  if (CSpecialEvents::Get()->IsRunning(kBossEvent, time)) {
    std::vector<CSpecialEvents::SpecialEvent *> running = CSpecialEvents::Get()->AllRunning(kBossEvent, time);
    for (size_t i = 0; i < running.size(); ++i) {
      CBTD5SpecialEvents::BossEvent *boss = dynamic_cast<CBTD5SpecialEvents::BossEvent *>(running[i]);
      if (AddEventDataFromJSON(boss->newsData, boss->id, kBossEvent)) unknown80 = true;
    }
  }
  boost::unique_lock<boost::mutex> lock(mutex);
  if (events.begin() != events.end()) lastSeen = events.front()->newsID;
}

static bool IsNewer(SNewsItem *a, SNewsItem *b) {
  return a->newsID > b->newsID;
}

void CNewsFeed::AddItem(SNewsItem *item, tNewsItemList &list) {
  boost::unique_lock<boost::mutex> lock(mutex);
  list.push_back(item);
  list.sort(IsNewer);
}

tNewsItemList CNewsFeed::GetNews() {
  boost::unique_lock<boost::mutex> lock(mutex);
  tNewsItemList all;
  all = news;
  return all;
}

std::string CNewsFeed::GetTexturePath(std::string path) {
  std::string res = boost::to_lower_copy(GetQualityName(CTextureManager::GetQuality()));
  return ReplaceAll(path, "{{RES}}", res);
}

void CNewsFeed::LoadImage(SNewsImage *image, std::string folder) {
  image->texture = textures->GetTexture(image->name);
  if (!image->texture) {
    if (textures->FindSize(folder, image->name, (eTextureType)0, *(CFilePolicy *)((char *)files + 0x20)))
      image->texture = textures->AddTexture(folder, image->name, (eTextureType)0, false);
  }
  if (image->texture) {
    image->frame = new SSpriteInfo(CreateSpriteInfo(1, 1, imageSize.x - 2, imageSize.y - 2, Vec2(1, 1), Vec2(0, 0), Vec2(0, 0),
                                                    imageSize.x, imageSize.y));
    image->frame->texture = image->texture;
  } else {
    image->frame = NULL;
  }
}

tNewsItemList CNewsFeed::GetNewEvents() {
  boost::unique_lock<boost::mutex> lock(mutex);
  tNewsItemList newer;
  for (tNewsItemList::iterator it = events.begin(); it != events.end(); ++it)
    if ((*it)->newsID > lastSeen) newer.push_back(*it);
  newer.sort(IsNewer);
  return newer;
}

void CNewsFeed::UnloadImages() {
  boost::unique_lock<boost::mutex> lock(mutex);
  for (SNewsItem *item : events)
    for (SNewsImage *image : item->images) UnloadTexture(image->name);
  for (SNewsItem *item : news)
    for (SNewsImage *image : item->images) UnloadTexture(image->name);
}

static C_ZipArchive *FindArchive(CZipManager &zips, std::string name) {
  return zips.FindFile(name);
}

void CNewsFeed::GetImage(SNewsItem *item, const std::string &url) {
  SNewsImage *image = new SNewsImage;
  image->name = url;
  image->unknown18 = 0;
  image->unknown20 = 0;
  image->texture = 0;
  item->images.push_back(image);
  std::string path = GetTexturePath(url);
  size_t slash = path.find_last_of("/");
  std::string name = slash != std::string::npos ? path.substr(slash + 1) : path;
  std::string folder = files->GetFolder(FOLDER_CACHE);
  bool found = files->FileExists(name, *(CFilePolicy *)((char *)files + 0x90));
  if (!found) {
    folder = "Assets/Textures/";
    std::string asset = folder + GetQualityName(CTextureManager::GetQuality()) + "/" + url + ".png";
    C_ZipArchive *archive = FindArchive(CZipManager::Instance(), asset);
    if (archive) {
      std::string problem;
      std::unique_ptr<IFile> file(archive->Open(asset, problem));
      found = file && *(const char **)((char *)file.get() + 8);
    } else {
      found = files->FileExists(asset, *(CFilePolicy *)((char *)files + 0x20));
    }
  }
  if (found) {
    LoadImage(image, folder);
  } else if (url.find("http://") != std::string::npos || url.find("https://") != std::string::npos) {
    ++downloading;
    image->name = url;
    if (!fileClient.IsDownloading(path)) {
      if (!fileClient.Download(path, boost::bind(&CNewsFeed::ImageDownloadCallback, this, _1, _2, _3, _4))) {
        NKError error(kNKError_Internal, "Failed to send http request for news image file");
        std::string none = "";
        ImageDownloadCallback(false, none, "", &error);
      }
    }
  }
}

void CNewsFeed::ImageDownloadCallback(const bool ok, const std::string &folder, const std::string &file, const NKError *error) {
  boost::unique_lock<boost::mutex> lock(mutex);
  --downloading;
  if (!error && ok) {
    std::string path = folder + "/" + file;
    size_t dot = file.rfind(".");
    std::string extension = dot == std::string::npos ? "" : file.substr(dot + 1);
    std::string name = dot == std::string::npos ? file : file.substr(0, dot);
    eTextureSize size = CTextureManager::GetQuality();
    CTexture *texture = textures->CreateTexture(name, path, *(CFilePolicy *)((char *)files + 0x90), GetFormat(extension), size, false);
    bool found = false;
    for (tNewsItemList::iterator it = events.begin(); it != events.end() && !found; ++it) {
      for (size_t i = 0, count = (*it)->images.size(); i < count && !found; ++i) {
        std::string url = (*it)->images[i]->name;
        std::string address = GetTexturePath(url);
        size_t slash = address.find_last_of("/");
        std::string last = slash != std::string::npos ? address.substr(slash + 1) : address;
        if (last == file) {
          (*it)->images[i]->texture = texture;
          SNewsImage *image = (*it)->images[i];
          if (image->texture) {
            if (!image->frame) {
              image->frame = new SSpriteInfo(CreateSpriteInfo(1, 1, imageSize.x - 2, imageSize.y - 2, Vec2(1, 1), Vec2(0, 0),
                                                              Vec2(0, 0), imageSize.x, imageSize.y));
              image->frame->texture = image->texture;
            }
          } else {
            image->frame = NULL;
          }
          found = true;
        }
      }
    }
  } else if (error && error->IsSet()) {
    REPORT(0xe0, "File download failed for %s with error.\nReason: %s\nType: %s\nFix: %s\nError Code: %i", file.c_str(),
           error->message.c_str(), error->name.c_str(), error->fix.c_str(), error->type);
  } else {
    REPORT(0xe4, "File download failed for %s with no or invalid error (possible missing file upload)", file.c_str());
  }
}

void CNewsFeed::LoadLocal(CBaseFileIO *unused, const int &version) {
  minVersion = version;
  lastSeen = 0;
  std::string name = "localfeed_android_google.json";
  std::string path = "Assets/JSON/NewsFeed/" + name;
  C_ZipArchive *archive = FindArchive(CZipManager::Instance(), path);
  if (archive) {
    std::string problem;
    IFile *file = archive->Open(path, problem);
    std::string text = *(const char **)((char *)file + 8);
    delete file;
    ParseJSONIntoList(text, news);
    boost::unique_lock<boost::mutex> lock(mutex);
    if (events.begin() != events.end()) lastSeen = events.front()->newsID;
  }
}
