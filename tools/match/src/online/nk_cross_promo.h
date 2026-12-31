// Advertises the publisher's other games. NKCrossPromo and the methods with a parameter list in the binary have their real names.
#pragma once
#include <string>
#include <vector>
#include "json_wrapper.h"
#include "nk_textures.h"

class NKFileClient;
class NKManager;
struct NKError;

// A picture of a game that is on its way.
struct SPromoDownload {
  int id;
  unsigned app;                   // +0x4
  std::string name;               // +0x8
  std::string url;                // +0x20
  std::string link;               // +0x38, the game in the store
  int size;                       // +0x50, eTextureSize
  std::vector<std::string> tags;  // +0x58
};

struct SPromo {
  unsigned app;
  std::string name;               // +0x8
  std::string texture;            // +0x20
  std::string link;               // +0x38
  std::vector<std::string> tags;  // +0x50
};

class NKCrossPromo {
public:
  NKCrossPromo(NKManager *manager, NKFileClient *client, CFileSystem *files, CTextureManager *textures, const std::string &platform);  // 0x7ddd20
  void Download(const std::string &path);         // 0x7ddd5c
  const SPromo *GetPromo(const std::string &tag) const;  // 0x7de04c

private:
  void OnPromos(bool ok, const std::string &folder, const std::string &file, const NKError *error);                    // 0x7dde38
  void ParsePromoDownload(const json_spirit::mObject &object);                                                         // 0x7dfc20
  void DownloadNextApp();                                                                                              // 0x7def98
  void OnAppPromo(bool ok, const std::string &folder, const std::string &file, const NKError *error, int app);         // 0x7de12c
  uint32_t ParseAppPromoDownload(const json_spirit::mObject &object, const int32_t app);                               // 0x7de398
  void OnPicture(bool ok, const std::string &folder, const std::string &file, const NKError *error, int id);           // 0x7df240
  bool IsBusy() const { return wanted > finished || downloads.size() != 0; }

  bool busy;
  bool done;                              // +0x1
  NKManager *manager;                     // +0x8
  NKFileClient *client;                   // +0x10
  CFileSystem *files;                     // +0x18
  CTextureManager *textures;              // +0x20
  int wanted;                             // +0x28
  int finished;                           // +0x2c
  int nextID;                             // +0x30
  std::string platform;                   // +0x38
  std::vector<int> apps;                  // +0x50
  std::vector<SPromoDownload> downloads;  // +0x68
  std::vector<SPromo> promos;             // +0x80
};
