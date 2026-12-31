// The factories: each reads the JSON files of one folder, keeps what it read by file name, and makes objects from it.
// CBaseFactory, SFactoryData, GetInfo, Create and Instantiate are in the binary, the other names are ours.
#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "game_systems.h"
#include "json_wrapper.h"
#include "logger.h"


typedef int int32;  // as the log messages show

// What was read. Factories of one kind can share it.
template <class InfoType> struct SFactoryData {
  typedef std::unordered_map<std::string, InfoType *> Infos;
  SFactoryData() {}
  ~SFactoryData() {
    for (typename Infos::iterator i = infos.begin(); i != infos.end(); ++i)
      if (i->second) {
        delete i->second;
        i->second = 0;
      }
    infos.clear();
  }
  Infos infos;
};

template <class InfoType, class ProductType> class CBaseFactory {
public:
  typedef SFactoryData<InfoType> Data;
  typedef std::shared_ptr<Data> DataPtr;

  // `systems` is set later, by the owner.
  CBaseFactory(const DataPtr &shared) : textures(0), json(0), data(shared) {
    if (!data) data = std::make_shared<Data>();
  }
  virtual ~CBaseFactory() {}
  // Reads an object that is in memory already, unless there is one with that name.
  virtual InfoType *GetInfo(json_spirit::mObject object, std::string name) {
    if (name.empty()) return 0;
    typename Data::Infos::iterator i = data->infos.find(name);
    if (i != data->infos.end()) return i->second;
    InfoType *info = Create(object);
    if (!info) {
      Logger::Get().Log("Game/Factories/BaseFactory.h", __PRETTY_FUNCTION__, 0x46,
                        "CBaseFactory::Create() returned invalid Info pointer (NULL)");
      return 0;
    }
    data->infos[name] = info;
    return info;
  }
  virtual InfoType *GetInfo(std::string file) {
    if (file.empty()) return 0;
    typename Data::Infos::iterator i = data->infos.find(file);
    if (i != data->infos.end()) return i->second;
    InfoType *info = Create(json.ReadObject(folder + file, false));
    if (!info) {
      Logger::Get().Log("Game/Factories/BaseFactory.h", __PRETTY_FUNCTION__, 0x6b,
                        "CBaseFactory::Create() returned invalid Info pointer (NULL)");
      return 0;
    }
    data->infos[file] = info;
    return info;
  }
  // Reads all the files that the folder's list names.
  virtual void ReadAll() {
    data->infos.clear();
    json_spirit::mObject list = json.ReadObject(folder + "CacheList.json", false);
    reader.SetObject(list);
    std::vector<std::string> files;
    reader.Read(files, "Files");
    for (unsigned i = 0; i < files.size(); ++i) GetInfo(files[i]);
  }
  virtual InfoType *Create(const json_spirit::mObject &object) = 0;
  virtual ProductType *Instantiate(InfoType *info, int id) = 0;
  ProductType *Make(std::string file, int id) {
    InfoType *info = GetInfo(file);
    return info ? Instantiate(info, id) : 0;
  }
  // All that was read, with the names.
  void GetInfos(std::vector<std::pair<std::string, InfoType *> > &out) {
    typename Data::Infos::iterator i = data->infos.begin();
    out.clear();
    for (; i != data->infos.end(); ++i) out.push_back(*i);
  }
  void SetSystems(CGameSystemPointers *s) {
    systems = s;
    json.files = s->files;
    textures = s->textures;
  }
  void SetFolder(std::string f) { folder = f; }

  JSON_PropertyReader reader;    // +0x8
  CGameSystemPointers *systems;  // +0x38
  CTextureManager *textures;     // +0x40
  CJSONWrapper json;             // +0x48
  DataPtr data;                  // +0x58
  std::string folder;            // +0x68
};
