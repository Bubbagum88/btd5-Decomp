// The list of seasonal events from the server: which ones there are and which one is on now (LiNKHelpers/SpecialEvents.cpp).
// MATCH 0x8331e8 _GLOBAL__sub_I_SpecialEvents.cpp
// MATCH 0x833348 _ZN14CSpecialEventsC2Ev
// MATCH 0x833380 _ZN14CSpecialEventsD2Ev
// MATCH 0x8333d4 _ZN14CSpecialEventsD0Ev
// MATCH 0x833428 _ZN14CSpecialEvents3GetEv
// MATCH 0x833434 _Z12StartsBeforePN14CSpecialEvents12SpecialEventES1_
// MATCH 0x833448 _ZN14CSpecialEvents20LoadSpecialEventListERKN11json_spirit10Value_implINS0_10Config_mapINSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEEEEE
// MATCH 0x833fc4 _ZN14CSpecialEvents12SpecialEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x8346c4 _ZNK14CSpecialEvents7IsSavedEP11CFileSystem
// MATCH 0x834744 _ZN14CSpecialEvents9LoadSavedEP11CFileSystem
// MATCH 0x834858 _ZN14CSpecialEvents4SaveEP11CFileSystemRKN11json_spirit10Value_implINS2_10Config_mapINSt6__ndk112basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEEEEEE
// MATCH 0x834980 _ZNK14CSpecialEvents9IsRunningERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// MATCH 0x834ab0 _ZNK14CSpecialEvents11FindRunningERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// MATCH 0x834bbc _ZNK14CSpecialEvents8FindByIdERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x834c84 _ZNK14CSpecialEvents10AllRunningERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// MATCH 0x834eb0 _ZNK14CSpecialEvents9AllOfTypeERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x8350a4 _ZNK14CSpecialEvents9RunningIdERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// MATCH 0x8351e8 _ZN14CSpecialEvents6CreateERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIS6_N11json_spirit10Value_implINSA_10Config_mapIS6_EEEENS0_4lessIS6_EENS4_INS0_4pairIS7_SE_EEEEEE
// MATCH 0x83522c _ZNSt6__ndk16__sortIRPFbPN14CSpecialEvents12SpecialEventES3_EPS3_EEvT0_S8_T_
// MATCH 0x8358ec _ZNSt6__ndk17__sort4IRPFbPN14CSpecialEvents12SpecialEventES3_EPS3_EEjT0_S8_S8_S8_T_
// MATCH 0x835af4 _ZNSt6__ndk118__insertion_sort_3IRPFbPN14CSpecialEvents12SpecialEventES3_EPS3_EEvT0_S8_T_
// MATCH 0x835c34 _ZNSt6__ndk127__insertion_sort_incompleteIRPFbPN14CSpecialEvents12SpecialEventES3_EPS3_EEbT0_S8_T_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include <algorithm>
#define SOURCE "LiNKHelpers/SpecialEvents.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "special_events.h"
#include "json_wrapper.h"

struct CFilePolicy {};
class CFileSystem {
public:
  virtual ~CFileSystem();
  bool Exists(const std::string &name, const CFilePolicy &policy);  // 0x7598e8
  char pad8[0x50];
  CFilePolicy saved;                               // +0x58
};

// hashlib2plus, as far as it is used here.
class hashwrapper {
protected:
  virtual std::string hashIt() = 0;
  virtual std::string convToString(unsigned char *data) = 0;
  virtual void updateContext(unsigned char *data, unsigned int len) = 0;
  virtual void resetContext() = 0;
  virtual std::string getTestHash() = 0;
  std::string teststring;

public:
  hashwrapper();
  virtual ~hashwrapper();
  virtual std::string getHashFromString(std::string text) {
    resetContext();
    updateContext((unsigned char *)text.c_str(), text.length());
    return hashIt();
  }
};
class md5wrapper : public hashwrapper {
public:
  md5wrapper();                                    // 0x8887b8
  virtual ~md5wrapper();                           // 0x888848

protected:
  virtual std::string hashIt();
  virtual std::string convToString(unsigned char *data);
  virtual void updateContext(unsigned char *data, unsigned int len);
  virtual void resetContext();
  virtual std::string getTestHash();
  void *md5;
  char context[0x70];
};

static CSpecialEvents *gSpecialEvents;             // 0xc01ae0

CSpecialEvents::CSpecialEvents() { gSpecialEvents = this; }
CSpecialEvents::~CSpecialEvents() { gSpecialEvents = 0; }
CSpecialEvents *CSpecialEvents::Get() { return gSpecialEvents; }

bool StartsBefore(CSpecialEvents::SpecialEvent *a, CSpecialEvents::SpecialEvent *b) { return a->start < b->start; }

std::set<std::string> CSpecialEvents::LoadSpecialEventList(const json_spirit::mValue &list) {
  std::set<std::string> changed;
  std::string text = json_spirit::write_string(list);
  md5wrapper hasher;
  std::string hash = hasher.getHashFromString(text);
  if (listHash != "") {
    if (hash == listHash) return changed;
    for (std::vector<SpecialEvent *>::iterator i = events.begin(); i != events.end(); ++i)
      if (*i) {
        delete *i;
        *i = 0;
      }
    events.clear();
  }
  if (list.type() == json_spirit::array_type) {
    std::map<std::string, std::string> found;
    JSON_PropertyReader reader;
    const json_spirit::mArray &all = list.get_array();
    for (unsigned i = 0; i < all.size(); i++) {
      reader.SetArray(all);
      try {
        json_spirit::mObject json;
        reader.ReadElement(json, i);
        reader.SetObject(json);
        std::string type;
        reader.Read(type, "type");
        found[type] = found[type] + hasher.getHashFromString(json_spirit::write_string(json));
        SpecialEvent *event = Create(type, json);
        if (event) events.push_back(event);
      } catch (const std::exception &e) {
        Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, 110, e.what());
      }
    }
    std::sort(events.begin(), events.end(), StartsBefore);
    listHash = hash;
    for (std::map<std::string, std::string>::iterator i = found.begin(); i != found.end(); ++i)
      if (hashes[i->first] != i->second) changed.insert(i->first);
    for (std::map<std::string, std::string>::iterator i = hashes.begin(); i != hashes.end(); ++i)
      if (found[i->first] != i->second) changed.insert(i->first);
    hashes = found;
  }
  return changed;
}

CSpecialEvents::SpecialEvent::SpecialEvent(const json_spirit::mObject &json) {
  JSON_PropertyReader reader;
  reader.SetObject(json);
  start = 0;
  end = 0;
  id = "";
  priority = 0;
  reader.Read(type, "type");
  reader.Read(start, "start");
  reader.Read(end, "end");
  reader.Read(id, "id");
  reader.Read(rewards, "rewards");
  reader.Read(metadata, "metadata");
  reader.TryRead(frequency, "frequency");
  reader.TryRead(rewardType, "rewardType");
  reader.TryRead(description, "description");
  reader.TryRead(icon, "icon");
  reader.TryRead(priority, "priority");
  reader.SetObject(metadata);
  reader.TryRead(targetUrl, "targeturl");
}

bool CSpecialEvents::IsSaved(CFileSystem *files) const { return files->Exists("events.data", files->saved); }

void CSpecialEvents::LoadSaved(CFileSystem *files) {
  CJSONWrapper file(files);
  json_spirit::mValue list = file.ReadValue("events.data", files->saved);
  LoadSpecialEventList(list);
}

void CSpecialEvents::Save(CFileSystem *files, const json_spirit::mValue &list) {
  CJSONWrapper file(files);
  file.Write(list, "events.data", (eEncryptionType)1, 0);
}

bool CSpecialEvents::IsRunning(const std::string &type, unsigned long time) const { return FindRunning(type, time) != 0; }

CSpecialEvents::SpecialEvent *CSpecialEvents::FindRunning(const std::string &type, unsigned long time) const {
  for (std::vector<SpecialEvent *>::const_iterator i = events.begin(); i != events.end(); ++i)
    if ((*i)->type == type && (*i)->start <= time && time <= (*i)->end) return *i;
  return 0;
}

CSpecialEvents::SpecialEvent *CSpecialEvents::FindById(const std::string &id) const {
  for (std::vector<SpecialEvent *>::const_iterator i = events.begin(); i != events.end(); ++i)
    if ((*i)->id == id) return *i;
  return 0;
}

std::vector<CSpecialEvents::SpecialEvent *> CSpecialEvents::AllRunning(const std::string &type, unsigned long time) const {
  std::vector<SpecialEvent *>::const_iterator i = events.begin();
  std::vector<SpecialEvent *> out;
  for (; i != events.end(); ++i)
    if ((*i)->type == type && (*i)->start <= time && time <= (*i)->end) out.push_back(*i);
  return out;
}

std::vector<CSpecialEvents::SpecialEvent *> CSpecialEvents::AllOfType(const std::string &type) const {
  std::vector<SpecialEvent *>::const_iterator i = events.begin();
  std::vector<SpecialEvent *> out;
  for (; i != events.end(); ++i)
    if ((*i)->type == type) out.push_back(*i);
  return out;
}

std::string CSpecialEvents::RunningId(const std::string &type, unsigned long time) const {
  SpecialEvent *event = FindRunning(type, time);
  return event ? event->id : "";
}

CSpecialEvents::SpecialEvent *CSpecialEvents::Create(const std::string &type, const json_spirit::mObject &json) {
  return new SpecialEvent(json);
}
