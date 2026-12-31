// The news in the main menu. CNewsFeed is in the binary, member names are ours.
#pragma once
#include <string>
#include <list>
#include <vector>
#include <boost/thread/mutex.hpp>
#include "../loaders/json_reader.h"
#include <json/json.h>
#include "../proj/texture_manager.h"
#include "../proj/file_io.h"
#include "../proj/zip_archive.h"

struct SNewsImage;
struct SNewsItem {
  std::string title, text, imageContent, url;      // +0x0
  int unknown60;
  std::string image;                               // +0x68
  int newsID, unknown84;                           // +0x80
  std::string event, type;                         // +0x88
  std::vector<SNewsImage *> images;                // +0xb8
};
typedef std::list<SNewsItem *> tNewsItemList;

struct SNewsImage {
  SNewsImage() : unknown18(0), texture(0), unknown30(0), frame(0) {}
  std::string name;                                // +0x0
  void *unknown18, *unknown20;
  CTexture *texture;                               // +0x28
  void *unknown30;
  SSpriteInfo *frame;                              // +0x38
};

struct NKError;
class CNewsFeed {
public:
  CNewsFeed(CBaseFileIO *files, CTextureManager *textures);      // 0x3a3dcc
  ~CNewsFeed();                                                  // 0x3a3ea4
  void LoadLocal(CBaseFileIO *unused, const int &version);        // 0x3a3fcc, name is a guess
  void LoadEvents();                                              // 0x3a4b3c, name is a guess
  void ParseJSONIntoList(std::string text, tNewsItemList &list);   // 0x3a42dc
  void UnloadImages();                                             // 0x3a7144, name is a guess
  tNewsItemList GetNewEvents();                                    // 0x3a6ae4, name is a guess
  tNewsItemList GetNews();                                         // 0x3a6c40, name is a guess
  bool AddEventDataFromJSON(json_spirit::mObject object, std::string event, std::string type);  // 0x3a5220

private:
  std::string GetTexturePath(std::string path);                   // 0x3a682c
  void LoadImage(SNewsImage *image, std::string folder);           // 0x3a694c
  void ImageDownloadCallback(const bool ok, const std::string &folder, const std::string &file, const NKError *error);  // 0x3a5fd0
  void GetImage(SNewsItem *item, const std::string &image);        // 0x3a5594
  void AddItem(SNewsItem *item, tNewsItemList &list);              // 0x3a5f24

  boost::mutex mutex;                                              // +0x0
  CBaseFileIO *files;                                             // +0x28
  CTextureManager *textures;                                      // +0x30
  tNewsItemList news;                                              // +0x38
  tNewsItemList events;                                            // +0x50
  std::vector<void *> unknown68;                                   // +0x68
  bool unknown80;
  int downloading;                                                 // +0x84
  int minVersion;                                                  // +0x88
  int lastSeen;                                                    // +0x8c
};
