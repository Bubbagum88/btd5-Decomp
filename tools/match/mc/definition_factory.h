// Things that a file defines, by a number for each. The class name is in the binary.
#pragma once
#include <boost/unordered_map.hpp>
#include <string>

struct BattleSystems;

template <class Type, class Info> class CDefinitionFactory {
public:
  CDefinitionFactory(BattleSystems *s = 0) : systems(s) {}
  virtual ~CDefinitionFactory() {}
  virtual void Load(const std::string &file) = 0;
  const Info *Find(const Type &type) const {
    typename boost::unordered_map<Type, Info>::const_iterator it = infos.find(type);
    return it == infos.end() ? 0 : &it->second;
  }

  BattleSystems *systems;
  boost::unordered_map<Type, Info> infos;  // +0x10
};
