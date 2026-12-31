// Loads pictures on a thread of its own. CTextureLoader, Process and LoadTexture are in the binary, the other names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>
#include <list>
#include "file_io.h"
#include "texture.h"

enum eTextureLoaderEvent {
  TEXTURE_READY = 0,
  TEXTURE_FAILED = 1,
  TEXTURE_UNLOADED = 2,
  TEXTURES_DONE = 3,  // nothing is left to load
  TEXTURE_WAS_LOADED = 4,
  TEXTURE_EVENT_5 = 5
};

class ITextureLoaderListener {
public:
  virtual ~ITextureLoaderListener() {}
  virtual void TextureEvent(eTextureLoaderEvent event, CTexture *texture) = 0;
};

class CTextureLoader {
public:
  explicit CTextureLoader(CBaseFileIO *files);               // 0x846884
  virtual ~CTextureLoader();                                 // 0x8469e4
  virtual CTexture *Add(CTexture *texture);                  // 0x846d34
  virtual CTexture *AddAndStart(CTexture *texture);          // 0x846b34, starts the thread
  virtual void Upload(CTexture *texture);                    // 0x8478a4
  virtual void Delete(CTexture *texture);                    // 0x8478b0
  virtual void OnThreadStart();                              // 0x847cd0
  virtual void OnThreadEnd();                                // 0x847cd4
  void Process();                                            // 0x846ddc
  void Tell(eTextureLoaderEvent event, CTexture *texture);         // 0x847074
  void Load(CTexture *texture);                              // 0x847120
  bool LoadTexture(CTexture *texture, CFilePolicy &policy);  // 0x84712c
  void LoadEmpty(CTexture *texture);                         // 0x847568
  void TellEvent5(CTexture *texture);                        // 0x84762c
  bool Unload(CTexture *texture);                            // 0x8476e4
  bool HasWork();                                            // 0x8478b4
  void AddListener(ITextureLoaderListener *listener);              // 0x847d38
  void RemoveListener(ITextureLoaderListener *listener);           // 0x847dd0

protected:
  void StartThread();                                        // 0x846bec
  void Run();                                                // 0x847914

  boost::shared_ptr<boost::thread> thread;  // +0x8
  boost::mutex mutex;                       // +0x18, for the queue and what is in the textures
  boost::mutex listenerMutex;               // +0x40
  void *unknown68;
  std::list<CTexture *> queue;              // +0x70
  std::list<ITextureLoaderListener *> listeners;  // +0x88
  int unknowna0;
  CBaseFileIO *files;                       // +0xa8
};
