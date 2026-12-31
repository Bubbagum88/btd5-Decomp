// Tables of names for numbers and flags: "Red" is bloon type 1, "Camo" is status 0x400. Class and method names with a comment
// "in the binary" are the original ones.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "string_helper.h"

bool Problem(int level, const char *text, const char *file, const char *function, int line);  // 0x752920
#define FLAG_FILE "$BUILD/FlagStringConvertor.h"  // see BUILD in match.py

class CFlagStringConvertor {
public:
  enum tCategories {};
  enum Kind { kFlags = 0, kNumbers = 1 };           // the first name is 1 << 0, or 0
  struct tCategory {                                // in the binary
    tCategory() : kind(kFlags) {}
    tCategory(const Kind &k, const std::vector<std::string> &n) : kind(k), names(n) {}
    Kind kind;
    std::vector<std::string> names;                 // +0x8
  };
  typedef std::map<unsigned, tCategory> Categories;

  virtual ~CFlagStringConvertor() {}
  virtual bool ValidateState(tCategories) {         // in the binary
    bool good = true;
    for (Categories::iterator i = categories.begin(); i != categories.end(); ++i) {
      std::pair<unsigned, tCategory> c = *i;
      if (c.second.names.empty())
        good = Problem(0, StringHelper::Format<int>("Empty category %u", c.first).c_str(), FLAG_FILE,
                       "virtual bool CFlagStringConvertor::ValidateState(CFlagStringConvertor::tCategories)", 0xd6);
    }
    return good;
  }

  const tCategory *GetCategoryPtr(unsigned category) const;                 // 0x6834f8, in the binary
  std::string Name(unsigned category, unsigned long value) const;           // 0x69d620
  unsigned long Find(unsigned category, const std::string &name) const;     // 0x6831f8, 0 if there is none
  void RegisterCategory(unsigned category, const std::string *names, unsigned count, Kind kind) {  // 0x696140
    std::vector<std::string> all;
    for (unsigned i = 0; i < count; ++i) all.push_back(names[i]);
    categories[category] = tCategory(kind, all);
  }

private:
  Categories categories;                            // +0x8
};

inline const CFlagStringConvertor::tCategory *CFlagStringConvertor::GetCategoryPtr(unsigned category) const {
  Categories::const_iterator i = categories.find(category);
  if (i == categories.end()) {
    Problem(0, StringHelper::Format<unsigned>("CFlagStringConvertor: No category of index %x has been loaded", category).c_str(),
            FLAG_FILE, "const CFlagStringConvertor::tCategory *CFlagStringConvertor::GetCategoryPtr(uint32)", 0xe5);
    return 0;
  }
  return &i->second;
}

// A file that calls it out of line in one place defines FLAG_NAME_DECL_ONLY.
#ifndef FLAG_NAME_DECL_ONLY
inline std::string CFlagStringConvertor::Name(unsigned category, unsigned long value) const {
  const tCategory *c = GetCategoryPtr(category);
  if (!c) return "";
  int i = -1;
  switch (c->kind) {
  case kFlags:
    while (value) {
      ++i;
      value >>= 1;
    }
    break;
  case kNumbers: i = value; break;
  }
  if (i < 0 || (size_t)i >= c->names.size()) return "INVALID";
  return c->names[i];
}
#endif

// Only FlagStringConvertor.cpp sees the body: the readers of the game call Find, they don't have it inlined.
#ifdef FLAG_FIND_BODY
inline unsigned long CFlagStringConvertor::Find(unsigned category, const std::string &name) const {
  const tCategory *c = GetCategoryPtr(category);
  if (!c) return 0;
  for (unsigned i = 0; i < c->names.size(); ++i)
    if (c->names[i] == name) return c->kind == kFlags ? 1ul << i : i;
  return 0;
}
#endif
