// The factories: each reads the JSON files of one folder, keeps what it read by file name, and makes objects from it.
// CBaseFactory, GetInfo, Create and Instantiate are in the binary, the other names are ours.
#pragma once
#include <string>
#include <vector>
#include <boost/unordered_map.hpp>
#include "json_wrapper.h"
#include "logger.h"

struct BattleSystems;
class CTextureManager;

class CSystemsUser {
public:
  CSystemsUser();                                                               // 0x6bf650
  void SetSystems(BattleSystems *s, CTextureManager *&textures, void *&files);  // 0x6bf658
  BattleSystems *systems;
};

template <class InfoType, class ProductType> class CBaseFactory : public CSystemsUser {
public:
  typedef boost::unordered_map<std::string, InfoType *> Infos;

  CBaseFactory() : textures(0), json(0) {}
  virtual ~CBaseFactory() {
    for (typename Infos::iterator i = infos.begin(); i != infos.end(); ++i) {
      if (i->second) {
        delete i->second;
        i->second = 0;
      }
    }
    infos.clear();
  }
  // Reads an object that is in memory already, unless there is one with that name.
  virtual InfoType *GetInfo(json_spirit::mObject object, std::string name) {
    if (name.empty()) return 0;
    if (infos.find(name) == infos.end()) {
      InfoType *info = Create(object);
      if (info) {
        infos[name] = info;
        return info;
      }
      Logger::Get().Log("Game/Factories/BaseFactory.h", __PRETTY_FUNCTION__, 0x48,
                        "CBaseFactory::Create() returned invalid Info pointer (NULL)");
    }
    return 0;
  }
  virtual InfoType *GetInfo(std::string file) {
    if (file.empty()) return 0;
    typename Infos::iterator i = infos.find(file);
    if (i != infos.end()) return i->second;
    InfoType *info = Create(json.ReadObject(folder + file, false));
    if (!info) {
      Logger::Get().Log("Game/Factories/BaseFactory.h", __PRETTY_FUNCTION__, 0x6d,
                        "CBaseFactory::Create() returned invalid Info pointer (NULL)");
      return 0;
    }
    infos[file] = info;
    return info;
  }
  // Reads all the files that the folder's list names.
  virtual void ReadAll() {
    infos.clear();
    json_spirit::mObject list = json.ReadObject(folder + "CacheList.json", false);
    reader.SetObject(list);
    std::vector<std::string> files;
    reader.Read(files, "Files");
    for (unsigned i = 0; i < files.size(); ++i) GetInfo(files[i]);
  }
  ProductType *Make(std::string file) {
    InfoType *info = GetInfo(file);
    return info ? Instantiate(info) : 0;
  }
  ProductType *Make(json_spirit::mObject object, std::string name) {
    InfoType *info = GetInfo(object, name);
    return info ? Instantiate(info) : 0;
  }
  void SetFolder(const std::string &f) { folder = f; }
  virtual InfoType *Create(const json_spirit::mObject &object) = 0;
  virtual ProductType *Instantiate(InfoType *info) = 0;

  JSON_PropertyReader reader;  // +0x10
  CTextureManager *textures;   // +0x40
  CJSONWrapper json;           // +0x48
  Infos infos;                 // +0x58
  std::string folder;          // +0x88
};
