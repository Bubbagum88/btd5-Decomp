// Loads pictures on a thread of its own. CTextureLoader, Process and LoadTexture are in the binary, the other names are ours.
#pragma once
#include "file_io.h"
#include "texture.h"

class CTextureLoader {
public:
  virtual ~CTextureLoader();                                 // 0x8469e4
  virtual CTexture *Add(CTexture *texture);                  // 0x846d34
  virtual CTexture *AddAndStart(CTexture *texture);          // 0x846b34, starts the thread
  virtual void Upload(CTexture *texture);                    // 0x8478a4
  virtual void Delete(CTexture *texture);                    // 0x8478b0
  virtual void OnThreadStart();                              // 0x847cd0
  virtual void OnThreadEnd();                                // 0x847cd4
  void Process();                                            // 0x846ddc
  void Tell(int event, CTexture *texture);                   // 0x847074
  void Load(CTexture *texture);                              // 0x847120
  bool LoadTexture(CTexture *texture, CFilePolicy &policy);  // 0x84712c
  void LoadEmpty(CTexture *texture);                         // 0x847568
  bool Unload(CTexture *texture);                            // 0x8476e4
  bool HasWork();                                            // 0x8478b4
};
