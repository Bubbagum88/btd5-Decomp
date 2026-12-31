// CBaseDataList: the entries of one JSON list, or of a folder of JSON files, by name and in order. The class, GetInfo,
// HasInfo, RebuildCache and BuildFromFolderData are in the binary, the other names are ours.
#pragma once
#include <boost/unordered_map.hpp>
#include <string>
#include <vector>
#include "flag_string_convertor.h"
#include "game_systems.h"
#include "json_read.h"
#include "json_wrapper.h"
#include "md5wrapper.h"
#include "string_helper.h"

#define LIST_FILE "Game/Factories/BaseDataList.h"

typedef int int32;  // as the log messages show
typedef unsigned uint32;

template <class InfoType> class CBaseDataList {
public:
  CBaseDataList() : ready(false), nameKey("name") {}
  virtual ~CBaseDataList() { Clear(); }

  virtual InfoType *GetInfo(std::string name, bool mustExist) {
    if (name.length() == 0) {
      Problem(false, "CBaseDataList::GetInfo() called with empty item name", LIST_FILE, __PRETTY_FUNCTION__, 0x2a);
      return 0;
    }
    typename Infos::iterator i = infos.find(name);
    if (i != infos.end()) return i->second;
    if (mustExist) {
      if (!ready)
        Problem(false, "CBaseDataList::GetInfo() called before RebuildCache()", LIST_FILE, __PRETTY_FUNCTION__, 0x35);
      else
        Problem(false, StringHelper::Format("CBaseDataList::GetInfo() could not find key %s", name.c_str()).c_str(), LIST_FILE,
                __PRETTY_FUNCTION__, 0x37);
    }
    return 0;
  }

  virtual bool HasInfo(std::string name) {
    if (name.length() == 0) {
      Problem(false, "CBaseDataList::HasInfo() called with empty item name", LIST_FILE, __PRETTY_FUNCTION__, 0x44);
      return false;
    }
    if (!ready) {
      Problem(false, "CBaseDataList::HasInfo() called before RebuildCache()", LIST_FILE, __PRETTY_FUNCTION__, 0x4a);
      return false;
    }
    return infos.find(name) != infos.end();
  }

  virtual InfoType *GetInfo(uint32 _uiIndex) {
    if (!ready) {
      Problem(false, "CBaseDataList::GetInfo() - DataList not initialised - RebuildCache() must be called first.", LIST_FILE,
              __PRETTY_FUNCTION__, 0x55);
      return 0;
    }
    if (_uiIndex >= inOrder.size()) {
      Problem(false, StringHelper::Format("CBaseDataList::GetInfo() - _uiIndex (%u) out of bounds", _uiIndex).c_str(), LIST_FILE,
              __PRETTY_FUNCTION__, 0x5b);
      return 0;
    }
    return inOrder[_uiIndex];
  }

  // A list and the files of a folder together.
  virtual bool Rebuild(const json_spirit::mArray &list, std::string folder, CGameSystemPointers *systems, bool force) {
    bool changed = RebuildCache(list, force);
    changed |= BuildFromFolderData(folder, systems);
    return changed;
  }

  // Reads the list again, unless it is the one that was read last. Says whether it did.
  virtual bool RebuildCache(json_spirit::mArray list, bool force) {
    try {
      JSON_PropertyReader reader;
      std::string text = json_spirit::write_string(json_spirit::mValue(list));
      md5wrapper md5;
      std::string sum = md5.getHashFromString(text);
      if (checksum != sum || force) {
        Clear();
        int32 index = 0;
        for (size_t i = 0; i < list.size(); ++i) {
          reader.SetArray(list);
          json_spirit::mObject object;
          reader.ReadElement(object, i);
          std::string name;
          reader.SetObject(object);
          reader.TryRead(name, nameKey);
          InfoType *info = Create(object, index);
          if (info) {
            if (name.length() || name != "") {
              if (infos[name])
                Problem(false, StringHelper::Format("A entry already exists in list (%s) with that name (%s)!", listName.c_str(),
                                                    name.c_str()).c_str(), LIST_FILE, __PRETTY_FUNCTION__, 0x8e);
              infos[name] = info;
            }
            inOrder.push_back(info);
            ++index;
          }
        }
        checksum = sum;
        ready = true;
        return true;
      }
    } catch (std::exception &e) {
      Logger::Get().Log(LIST_FILE, __PRETTY_FUNCTION__, 0xa2, e.what());
    }
    return false;
  }

  virtual void Clear() {
    for (size_t i = 0; i < inOrder.size(); ++i)
      if (inOrder[i]) {
        delete inOrder[i];
        inOrder[i] = 0;
      }
    infos.clear();
    ready = false;
    inOrder.clear();
  }

  virtual InfoType *Create(const json_spirit::mObject &object, int32 index) = 0;

  // Adds the files that the folder's CacheList.json names, except those whose name is in the list already.
  bool BuildFromFolderData(std::string folder, CGameSystemPointers *systems) {
    bool added = false;
    try {
      CJSONWrapper json(systems->files);
      JSON_PropertyReader reader;
      int32 index = infos.size();
      json_spirit::mObject cache = json.ReadObject(folder + "CacheList.json");
      reader.SetObject(cache);
      std::vector<std::string> files;
      reader.Read(files, "Files");
      for (unsigned i = 0; i < files.size(); ++i) {
        std::string file = files[i];
        std::vector<std::string> parts;
        std::string label;
        StringHelper::Split(files[i], ".", parts);
        label = parts[0];
        if (infos.find(label) != infos.end()) continue;
        json_spirit::mObject object = json.ReadObject(folder + file);
        InfoType *info = Create(object, index);
        if (info) {
          std::string name;
          reader.SetObject(object);
          reader.TryRead(name, nameKey);
          reader.SetObject(cache);
          if (name.length())
            infos[name] = info;
          else if (label.length())
            infos[label] = info;
          else
            Problem(false, "Both key label and file name are empty!", LIST_FILE, __PRETTY_FUNCTION__, 0xf0);
          inOrder.push_back(info);
          added = true;
        }
        ++index;
      }
    } catch (std::exception &e) {
      Logger::Get().Log(LIST_FILE, __PRETTY_FUNCTION__, 0x101, e.what());
    }
    ready = true;
    return added;
  }

  std::string listName;                // +0x8, for messages
  bool ready;                          // +0x20
  typedef boost::unordered_map<std::string, InfoType *> Infos;
  Infos infos;                         // +0x28
  std::vector<InfoType *> inOrder;     // +0x58
  std::string nameKey;                 // +0x70, the JSON key that holds the name
  std::string checksum;                // +0x88, of the list that was read last
};
