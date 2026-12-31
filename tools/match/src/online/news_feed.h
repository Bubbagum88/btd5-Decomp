// The news in the main menu. CNewsFeed is in the binary, member names are ours.
#pragma once
#include <string>
#include <list>
#include <boost/thread/mutex.hpp>
#include "../loaders/json_reader.h"
#include "../proj/texture_manager.h"
#include "../proj/file_io.h"

struct SNewsItem {
  std::string title, text, imageContent, url;      // +0x0
  int unknown60;
  std::string image;                               // +0x68
  int newsID, unknown84;                           // +0x80
  std::string event, type, unknownB8;              // +0x88
};
typedef std::list<SNewsItem *> tNewsItemList;

struct SNewsImage {
  std::string name;                                // +0x0
  char pad18[0x10];
  CTexture *texture;                               // +0x28
  void *unknown30;
  SSpriteInfo *frame;                              // +0x38
};

class CBaseFileIO;
class CNewsFeed {
public:
  tNewsItemList GetNews();                                         // 0x3a6c40, name is a guess
  bool AddEventDataFromJSON(json_spirit::mObject object, std::string event, std::string type);  // 0x3a5220

private:
  static std::string GetTexturePath(const std::string &path);      // 0x3a682c
  void LoadImage(SNewsImage *image, const std::string &folder);    // 0x3a694c
  void GetImage(SNewsItem *item, const std::string &image);        // 0x3a5594
  void AddItem(SNewsItem *item, tNewsItemList &list);              // 0x3a5f24

  boost::mutex mutex;                                              // +0x0
  CBaseFileIO *files;                                             // +0x28
  CTextureManager *textures;                                      // +0x30
  tNewsItemList news;                                              // +0x38
  tNewsItemList events;                                            // +0x50
};
