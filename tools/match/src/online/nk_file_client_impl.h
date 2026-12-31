// The work behind NKFileClient. Class names, SHttpTimeoutOptions and the parameters of Download and Upload are in the binary, the other
// names are ours.
#pragma once
#include <time.h>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <boost/make_shared.hpp>
#include <boost/unordered_map.hpp>
#include <boost/weak_ptr.hpp>
#include "behaviour_tree.h"
#include "json_wrapper.h"
#include "nk_file_client.h"

enum eNKFileClientFilePermissions { kPrivateFile, kPublicFile };
enum NKConflictResolutionType { kNotResolved, kKeepServer, kKeepMine };
typedef boost::function1<void, NKConflictResolutionType> NKConflictResolver_t;
typedef boost::function4<void, const std::string &, const std::string &, const std::string &, NKConflictResolver_t> NKFileClientConflictCallback_t;
enum NKResponseRenderOptions { };

const std::string FileChecksum(const std::string &data);  // 0x81a874, MD5 of the data between two texts, twice

// The answer to a request for a file.
struct SFileAnswer : NKMessageResponseFile {
  SFileAnswer() : unmodified(false) { storage.success = false; }
  bool unmodified;  // +0x78, the file here is the newest
};
enum eFileTask { kFileDownload, kFileUpload, kFileCheck };

class NKFileClientImpl;
struct SNKFileClientBlackboard : SNKErrorBlackboard {
  NKFileClientImpl *client;        // +0x60
  eFileTask kind;                  // +0x68
  std::string path;                // +0x70, of a download by address
  std::string group;               // +0x88
  std::string owner;               // +0xa0
  std::string file;                // +0xb8
  std::string folder;              // +0xd0
  std::string appendix;            // +0xe8, added to the name when saved
  clock_t started;                 // +0x100
  std::vector<char> data;          // +0x108
  SFileAnswer answer;              // +0x120
  NKConflictResolutionType resolution;  // +0x1a0
  eNKFileClientFilePermissions permissions;  // +0x1a4
  SHttpTimeoutOptions timeouts;    // +0x1a8
  bool cached;                     // +0x1c8, the file here is the newest
  bool encrypted;                  // +0x1c9, saved as the game's own files
  SNKSession session;              // +0x1d0
  int appID, skuID;                // +0x1f0
  std::string secret;              // +0x1f8
  int environment;                 // +0x210
  boost::weak_ptr<BehaviourTree::Composite> tree;  // +0x218
  bool again;                      // +0x228, a step ended while the tree was at work
  bool busy;                       // +0x229
};

struct SCachedFile {
  std::string etag;
  std::string checksum;  // +0x18
};

struct SFileTask {
  boost::shared_ptr<BehaviourTree::Composite> tree;
  boost::shared_ptr<SNKFileClientBlackboard> blackboard;
  int unknown20;
};

struct SFileUpload {
  std::string path;
  std::vector<char> data;                    // +0x18
  eNKFileClientFilePermissions permissions;  // +0x30
  NKFileClientCallback_t callback;           // +0x38
  NKFileClientConflictCallback_t conflict;   // +0x58
  unsigned long unknown78;
  bool unknown80, unknown81;
};

class CTextureManager;
class NKFileClientImpl {
public:
  NKFileClientImpl();  // 0x7e2f7c
  std::string GetEtag(const std::string &path);      // 0x7e2ff4
  std::string GetChecksum(const std::string &path);  // 0x7e30bc
  bool Forget(const std::string &path);              // 0x7e3184
  const bool Download(const std::string &, NKFileClientCallback_t, SHttpTimeoutOptions, NKResponseRenderOptions, bool);  // 0x7e33f0
  void Run(boost::shared_ptr<BehaviourTree::Composite> tree, BehaviourTree::IBlackboard *blackboard);  // 0x7e4320
  void LoadMetaData();        // 0x7e5914
  void SaveCachedFileData();  // 0x7e6018

  CFileSystem *files;
  CTextureManager *textures;
  boost::unordered_map<std::string, SCachedFile> cache;  // +0x10
  bool ready;                                            // +0x40
  std::map<std::string, SFileUpload> uploads;            // +0x48, wait for a download of the same file
  std::map<std::string, SFileTask> tasks;                // +0x60
};
