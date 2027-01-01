// CAgentItem: the card of one special agent in the agents' hut. The class name is in the binary, member names are ours.
// The ctor (0x4c248c) and Update (0x4c3a18) aren't written.
// MATCH 0x4c30bc _ZN10CAgentItemD2Ev
// MATCH 0x4c3194 _ZThn296_N10CAgentItemD1Ev
// MATCH 0x4c319c _ZN10CAgentItemD0Ev
// MATCH 0x4c31b4 _ZThn296_N10CAgentItemD0Ev
// MATCH 0x4c31d0 _ZN10CAgentItem7SetMarkEP23CBasePositionableObject
// MATCH 0x4c3238 _ZN10CAgentItem8SetCountEib
// MATCH 0x4c3c50 _ZN10CAgentItem4DrawEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../bloon/string_helper.h"
#include "../hud/card.h"
#include "../hud/particles.h"
#include "../hud/text_object.h"
#include "../transition/transitions.h"

class CAgentItem : public CCardUpgrades {
public:
  virtual ~CAgentItem();                           // 0x4c30bc
  virtual void Draw(bool withChildren);            // 0x4c3c50

  void SetMark(CBasePositionableObject *o);        // 0x4c31d0, name is a guess
  void SetCount(int count, bool shown);            // 0x4c3238

  CTransitions *transitions;                       // +0x250
  unsigned long agent;                             // +0x258
  unsigned price;                                  // +0x260
  std::string unknown268, unknown280;
  int unknown298;
  int shownCount;                                  // +0x29c
  int newCount;                                    // +0x2a0, what the label shows after its pulse
  bool isNew;                                      // +0x2a4
  TRANS_ID pulse;                                  // +0x2a8
  CTextObject *countText;                          // +0x2b0
  void *unknown2b8, *unknown2c0;
  CBasePositionableObject *unknown2c8;             // +0x2c8
  CBasePositionableObject *mark;                   // +0x2d0
  CParticleEmitter *emitter;                       // +0x2d8
  CBasePositionableObject *unknown2e0;             // +0x2e0
};

CAgentItem::~CAgentItem() {
  unknown2c8 = 0;
  emitter->Clear();
  transitions->DeleteTransition(pulse);
  if (emitter) {
    delete emitter;
    emitter = 0;
  }
  if (unknown2e0) {
    delete unknown2e0;
    unknown2e0 = 0;
  }
}

void CAgentItem::SetMark(CBasePositionableObject *o) {
  mark = o;
  if (o) {
    o->MoveTo(icon->GetPosition());
    mark->visible = true;
    mark->SetParent(frontTop);
  }
}

void CAgentItem::SetCount(int count, bool shown) {
  if (shown) {
    shownCount = count;
    countText->SetText(StringHelper::Format<unsigned>("x%d", count));
  } else {
    newCount = count;
    transitions->Set(pulse, 1.0f, 0.8f, 0.2f, TRANSITION_TYPE(1), 0, true);
    transitions->AddStep(pulse, 1.0f, 1.8f, 0.2f, TRANSITION_TYPE(3));
  }
}

void CAgentItem::Draw(bool withChildren) {
  CCardUpgrades::Draw(true);
  emitter->Draw();
}
