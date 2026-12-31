// CTransitionGroup: hands a scale to its children instead of taking it itself.
// MATCH 0x529ae8 _GLOBAL__sub_I_TransitionGroup.cpp
// MATCH 0x52a02c _ZN16CTransitionGroupC2Ev
// MATCH 0x52a04c _ZN16CTransitionGroupD2Ev
// MATCH 0x52a050 _ZN16CTransitionGroupD0Ev
// MATCH 0x52a068 _ZN16CTransitionGroup8SetScaleEfb
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../ability/positionable.h"

class CTransitionGroup : public CBasePositionableObject {
public:
  CTransitionGroup();
  virtual ~CTransitionGroup();
  virtual void SetScale(float s, bool canMirror);
};

CTransitionGroup::CTransitionGroup() {}
CTransitionGroup::~CTransitionGroup() {}
void CTransitionGroup::SetScale(float s, bool canMirror) {
  for (Children::iterator i = children.begin(); i != children.end(); ++i) i->SetScale(s, canMirror);
  CBasePositionableObject::SetScale(1, canMirror);
}
