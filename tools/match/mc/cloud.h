// Saved files at Ninja Kiwi. The class names of events and callbacks and NKError are in the binary, member names are ours.
#pragma once
#include <string>
#include <boost/function.hpp>
#include "file_system.h"
#include "game_event.h"

struct NKError {
  NKError();                                  // 0xbfedd8
  NKError(const NKError &other);              // 0x6b4614
  std::string Description() const;            // 0x721d80, name guessed
  int code;
  std::string domain, message, details;       // +0x8
  int status;                                 // +0x50
};

typedef boost::function<void(int)> ResolveConflict;   // the argument isn't traced
class NKFile;                                 // not traced

class ProfileUploadStarted : public IEvent {
public:
  ProfileUploadStarted(const std::string &i) : id(i) {}
  virtual ~ProfileUploadStarted() {}
  std::string id;
};
class ProfileUploadCompleted : public IEvent {
public:
  ProfileUploadCompleted(const std::string &i, bool o, const NKError *e);   // 0x6b3620
  virtual ~ProfileUploadCompleted() {}
  std::string id;
  bool ok;                                    // +0x20
  NKError error;                              // +0x28
};
class ProfileUploadConflicted : public IEvent {
public:
  ProfileUploadConflicted(const std::string &a, const std::string &b, ResolveConflict r);   // 0x6b389c
  virtual ~ProfileUploadConflicted() {}
  std::string local, remote;                  // +0x8, which is which isn't traced
  ResolveConflict resolve;                    // +0x38
};

struct UploadCallback {
  typedef void result_type;
  UploadCallback(GameSystems *s);             // 0x6b35a4
  void operator()(bool ok, const NKFile &, const std::string &id, const NKError *error);   // 0x6b35ac
  GameSystems *systems;
};
struct UploadConflictCallback {
  typedef void result_type;
  UploadConflictCallback(GameSystems *s);     // 0x6b3748
  void operator()(const std::string &a, const NKFile &, const std::string &b, ResolveConflict resolve);   // 0x6b3750
  GameSystems *systems;
};

class CloudFiles {
public:
  typedef boost::function<void(bool, const NKFile &, const std::string &, const NKError *)> Done;
  typedef boost::function<void(const std::string &, const NKFile &, const std::string &, ResolveConflict)> Conflict;
  bool Upload(const std::string &id, IFile *file, int unknown, Done done, Conflict conflict, void *unknown2, bool quiet);  // 0xbffa54
};
extern CloudFiles g_cloudFiles __attribute__((visibility("default")));   // 0x16b6b90
