// The "new" sash on a button. CNewSashNotification is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include "../hud/positionable.h"

class CFont;
class CTextureManager;
class CNewSashNotification : public CBasePositionableObject {
public:
  CNewSashNotification(CTextureManager *textures, boost::shared_ptr<CFont> font, const int &count);  // 0x4fa314
  void ShowAfter(const float &seconds);            // 0x4fa824, name is a guess
  char padc8[0x20];
};
static_assert(sizeof(CNewSashNotification) == 0xe8, "layout");
