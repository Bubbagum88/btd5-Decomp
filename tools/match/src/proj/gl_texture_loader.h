// Gives pictures to OpenGL. GLTextureLoader, TextureEvent, Load_PNG and Load_PVR are in the binary, the other names are ours.
#pragma once
#include "texture_loader.h"

class GLTextureLoader : public ITextureLoaderListener {
public:
  GLTextureLoader();                                                             // 0x7a4128
  virtual ~GLTextureLoader();                                                    // 0x7a4138
  virtual void TextureEvent(eTextureLoaderEvent event, CTexture *texture);       // 0x7a4140

private:
  void Load_PNG(CTexture *texture);                                              // 0x7a43a8
  void Load_PVR(CTexture *texture);                                              // 0x7a46d0
  void Load_JPG(CTexture *texture);                                              // 0x7a4778
};
