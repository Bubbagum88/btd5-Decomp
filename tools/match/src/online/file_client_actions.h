// The steps of a download or upload. Class names and m_Callback from the binary.
#pragma once
#include "nk_file_client_impl.h"

class BA_SetAppendFileSavePath : public BehaviourTree::Leaf {
public:
  static BehaviourTree::Action *Create(const std::string &appendix);  // 0x7f49bc
  BA_SetAppendFileSavePath(const std::string &a) : appendix(a) {}
  virtual void Begin(BehaviourTree::IBlackboard *blackboard);
  virtual BehaviourTree::Action *Clone() const;

  std::string appendix;  // +0x10
};

class BA_CheckResolutionMode : public BehaviourTree::Leaf {
public:
  static BehaviourTree::Action *Create(NKConflictResolutionType resolution);  // 0x7f4b70
  BA_CheckResolutionMode(NKConflictResolutionType r) : resolution(r) {}
  virtual void Begin(BehaviourTree::IBlackboard *blackboard);
  virtual BehaviourTree::Action *Clone() const;

  NKConflictResolutionType resolution;  // +0x10
};

class BA_ConflictedFileCallback : public BehaviourTree::Leaf {
public:
  static BehaviourTree::Action *Create(NKFileClientConflictCallback_t callback);  // 0x7f4fcc
  BA_ConflictedFileCallback(NKFileClientConflictCallback_t callback) : blackboard(NULL), m_Callback(callback) {}
  virtual void Begin(BehaviourTree::IBlackboard *blackboard);
  virtual BehaviourTree::Action *Clone() const;
  void OnResolved(NKConflictResolutionType resolution);  // 0x7f56dc

  SNKFileClientBlackboard *blackboard;        // +0x10
  NKFileClientConflictCallback_t m_Callback;  // +0x18
};

class BA_ResolveConflict : public BehaviourTree::Leaf {
public:
  static BehaviourTree::Action *Create(CFileSystem *files);  // 0x7f5844
  BA_ResolveConflict(CFileSystem *f) : blackboard(NULL), files(f) {}
  virtual void Begin(BehaviourTree::IBlackboard *blackboard);
  virtual BehaviourTree::Action *Clone() const;

  SNKFileClientBlackboard *blackboard;  // +0x10
  CFileSystem *files;                   // +0x18
};

// Sends a request for a file and handles the answer.
class BA_FileWebRequest : public BehaviourTree::Leaf, public IHttpCallback {
public:
  BA_FileWebRequest();                                               // 0x7edcec
  virtual void Begin(BehaviourTree::IBlackboard *blackboard);        // 0x7edd04
  virtual void AddHeaders(std::map<std::string, std::string> &headers) = 0;  // +0x38
  virtual void AddData(std::string &data) = 0;                       // +0x40
  virtual std::string GetUserAgent() = 0;                            // +0x48
  virtual const std::string GetUrl() = 0;                                  // +0x50
  virtual void HandleMessage() = 0;                                  // +0x58
  virtual bool IsMessage() = 0;                                      // +0x60, not only the file
  virtual bool IsPacked() = 0;                                       // +0x68, base 64 and compressed
  virtual bool IsSigned() = 0;                                       // +0x70, the request has the player's session
  virtual HTTP_METHOD GetMethod() { return kHttpPost; }              // +0x78
  virtual void OnSuccess(const SHttpRequest &request);               // 0x7ee7d4
  virtual void OnFailure(const SHttpRequest &request);               // 0x7f0c24

  SFileAnswer ReadAnswer(const SHttpRequest &request);               // 0x7ef768
  void Remember(const std::string &path, const SFileAnswer &answer, const std::string &checksum);  // 0x7ee6f8

  SNKFileClientBlackboard *blackboard;  // +0x18
};

// Asks if the file changed.
class BA_DownloadFileHeader : public BA_FileWebRequest {
public:
  static BehaviourTree::Action *Create(CFileSystem *files, bool isPublic);  // 0x7eb210
  BA_DownloadFileHeader(CFileSystem *f, bool p) : files(f), isPublic(p) {}
  virtual BehaviourTree::Action *Clone() const;
  virtual void AddHeaders(std::map<std::string, std::string> &headers);
  virtual void AddData(std::string &data);
  virtual std::string GetUserAgent();
  virtual const std::string GetUrl();
  virtual void HandleMessage();
  virtual bool IsMessage();
  virtual bool IsPacked();
  virtual bool IsSigned();
  virtual HTTP_METHOD GetMethod();

  CFileSystem *files;  // +0x20
  bool isPublic;       // +0x28, public files have an own address
};

class BA_DownloadFile : public BA_FileWebRequest {
public:
  static BehaviourTree::Action *Create(CFileSystem *files, CTextureManager *textures, bool remember, bool isPublic, bool raw, bool packed);  // 0x7ebb48
  BA_DownloadFile(CFileSystem *f, CTextureManager *t, bool r, bool p, bool w, bool k)
      : files(f), textures(t), remember(r), isPublic(p), raw(w), packed(k) {}
  virtual BehaviourTree::Action *Clone() const;
  virtual void AddHeaders(std::map<std::string, std::string> &headers);
  virtual void AddData(std::string &data);
  virtual std::string GetUserAgent();
  virtual const std::string GetUrl();
  virtual void HandleMessage();
  virtual bool IsMessage();
  virtual bool IsPacked();
  virtual bool IsSigned();
  virtual HTTP_METHOD GetMethod();

  CFileSystem *files;         // +0x20
  CTextureManager *textures;  // +0x28
  bool remember;              // +0x30, keep the etag
  bool isPublic, raw, packed;
};

// Sends a file and saves the same data here.
class BA_UploadFile : public BA_FileWebRequest {
public:
  static BehaviourTree::Action *Create(CFileSystem *files, bool buffered, uint64_t maximumBuffer);  // 0x7f311c
  BA_UploadFile(CFileSystem *f, bool b, uint64_t m) : files(f), buffered(b), maximumBuffer(m) {}
  virtual BehaviourTree::Action *Clone() const;
  virtual void AddHeaders(std::map<std::string, std::string> &headers);
  virtual void AddData(std::string &data);
  virtual std::string GetUserAgent();
  virtual const std::string GetUrl();
  virtual void HandleMessage();
  virtual bool IsMessage();
  virtual bool IsPacked();
  virtual bool IsSigned();

  CFileSystem *files;      // +0x20
  bool buffered;           // +0x28, the server collects changes before it writes
  uint64_t maximumBuffer;  // +0x30, longest time
};

// Tells the game that the work is done.
class BA_FileClientCallback : public BehaviourTree::Leaf {
public:
  static BehaviourTree::Action *Create(NKFileClientCallback_t callback);  // 0x7ed184
  BA_FileClientCallback(NKFileClientCallback_t callback) : blackboard(NULL), m_Callback(callback) {}
  virtual void Begin(BehaviourTree::IBlackboard *blackboard);
  virtual BehaviourTree::Action *Clone() const;

  SNKFileClientBlackboard *blackboard;  // +0x10
  NKFileClientCallback_t m_Callback;    // +0x18
};
