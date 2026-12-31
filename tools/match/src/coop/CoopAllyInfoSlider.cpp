// The panel of the other player in a co-op game: asking for and sending cash. CCoopAllyInfoSlider and the events are in the
// binary, the other names are ours. The constructor, the destructor and the observers' thunks are not written.
// MATCH 0x4d7cf4 _ZN19CCoopAllyInfoSlider8SlideOutEv
// MATCH 0x4d855c _ZN19CCoopAllyInfoSlider7SlideInEv
// MATCH 0x4d7dac _ZN19CCoopAllyInfoSlider6UpdateERKf
// MATCH 0x4d8608 _ZN19CCoopAllyInfoSlider16OnDeleteChildrenEv
// MATCH 0x4d8620 _ZN19CCoopAllyInfoSlider8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x4d882c _ZN19CCoopAllyInfoSlider13OnMoneyUpdateEP10SAllyEvent
// MATCH 0x4d8928 _ZN19CCoopAllyInfoSlider13OnCashRequestEP10SAllyEvent
// MATCH 0x4d8a78 _ZN19CCoopAllyInfoSlider11OnGaveMoneyEP10SAllyEvent
// MATCH 0x4d8c24 _ZN19CCoopAllyInfoSlider16OnDisconnectGameEv
#include <algorithm>
#include <string>
#include <vector>
#include "../bloon/string_helper.h"
#include "../hud/button.h"
#include "../hud/positionable.h"
#include "../hud/sprite.h"
#include "../hud/sprite_button.h"
#include "../hud/systems.h"
#include "../hud/text_object.h"
#include "network_events.h"

struct SStep {                                     // of a transition
  char pad0[0x1c];
  int state;
};
struct STransition {
  char pad0[0x28];
  std::vector<SStep *> steps;                      // +0x28
  int current;                                     // +0x40
};
class CTransitions {
public:
  bool Exists(int &id, bool unknown);             // 0x862238
  float GetValue(int id);                          // 0x8622d8
  void Pause(int id);                              // 0x862300
  void Resume(int id);                             // 0x862348
  void Restart(int id);                            // 0x86239c
  void Set(int id, float from, float to, float seconds, int a, int b, int c, int d);  // 0x862a00, not traced

  bool IsRunning(int id) {
    if (!Exists(id, false)) return false;
    STransition *t = all[id];
    if (t->current < 0 || t->current >= (int)t->steps.size()) return false;
    return t->steps[t->current]->state == 1;
  }
  bool IsDone(int id) {
    if (!Exists(id, false)) return false;
    STransition *t = all[id];
    if (t->current < 0 || t->current >= (int)t->steps.size()) return true;
    return (t->steps[t->current]->state & ~1) == 2;
  }

  char pad0[0x10];
  std::vector<STransition *> all;                  // +0x10
};

struct SAllyGaveMoney : SNetworkEventData {
  SAllyGaveMoney() : SNetworkEventData(38) {}
  virtual void Read(std::istream &in);
  virtual void Write(std::ostream &out) const;
  double amount;                                   // +0x10
};
struct SAllySentMoneyUpdate : SNetworkEventData {
  SAllySentMoneyUpdate() : SNetworkEventData(39) {}
  virtual void Read(std::istream &in);
  virtual void Write(std::ostream &out) const;
  double money;
};
struct SAllyEvent {                                // CGameNetworkEvent
  char pad0[0x10];
  SNetworkEventData *data;                         // +0x10
};

class CCoopAllyInfoSlider : public CBasePositionableObject, public IButtonDelegate {
public:
  enum EState { HIDDEN, COMING, SHOWN, GOING };

  void SlideOut();                                 // 0x4d7cf4, name is a guess
  void SlideIn();                                  // 0x4d855c, name is a guess
  virtual void Update(const float &dt);            // 0x4d7dac
  virtual void OnDeleteChildren();                 // 0x4d8608
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x4d8620
  void OnMoneyUpdate(SAllyEvent *event);           // 0x4d882c
  void OnCashRequest(SAllyEvent *event);           // 0x4d8928
  void OnGaveMoney(SAllyEvent *event);             // 0x4d8a78
  void OnDisconnectGame();                         // 0x4d8c24

  double CashToSend() const {
    long cash = (float)systems->mode->cash;
    return cash > 4999 ? 5000.0f : (float)std::min(cash, 500L);
  }

  char pad[0x178 - sizeof(CBasePositionableObject) - sizeof(IButtonDelegate)];  // observers of network events
  int state;                                       // +0x178
  CGameSystemPointers *systems;                    // +0x180
  CBasePositionableObject *panel;                  // +0x188
  float home;                                      // +0x190
  int slide;                                       // +0x194
  CSpriteButton *toggle, *send, *request;          // +0x198
  CSprite *asked;                                  // +0x1b0
  int askedFade, givenSlide, givenFade;            // +0x1b8
  CTextObject *allyCash, *sendText, *given;        // +0x1c8
  bool disconnected;                               // +0x1e0
};

void CCoopAllyInfoSlider::SlideOut() {
  if (state == HIDDEN || state == COMING || state == GOING) return;
  toggle->SetDisabled(true);
  send->SetDisabled(true);
  systems->transitions->Set(slide, home, 0, 0.3f, 1, 3, 0, 1);
  systems->transitions->Restart(slide);
  systems->transitions->Resume(slide);
  state = GOING;
}

void CCoopAllyInfoSlider::SlideIn() {
  if (state == COMING || state == SHOWN || state == GOING) return;
  toggle->SetDisabled(true);
  send->SetDisabled(true);
  systems->transitions->Set(slide, 0, home, 0.3f, 1, 3, 0, 1);
  systems->transitions->Restart(slide);
  systems->transitions->Resume(slide);
  state = COMING;
}

void CCoopAllyInfoSlider::Update(const float &dt) {
  if (sendText) sendText->SetText(StringHelper::Format(systems->loc->GetText(473, 0), (float)CashToSend()));
  if (toggle) toggle->UpdateMatrix(false);
  CTransitions *transitions = systems->transitions;
  if (!transitions->IsRunning(askedFade)) {
    asked->SetAlpha(systems->transitions->GetValue(askedFade), 4);
    if (systems->transitions->IsDone(askedFade)) {
      systems->transitions->Restart(askedFade);
      systems->transitions->Pause(askedFade);
      asked->SetAlpha(0.0f, 4);
      asked->visible = false;
    }
  }
  if (!systems->transitions->IsRunning(givenFade)) {
    given->SetAlpha(systems->transitions->GetValue(givenFade));
    given->SetX(toggle->GetX() + systems->transitions->GetValue(givenSlide));
    if (systems->transitions->IsDone(givenFade)) {
      systems->transitions->Restart(givenFade);
      systems->transitions->Pause(givenFade);
      systems->transitions->Restart(givenSlide);
      systems->transitions->Pause(givenSlide);
      given->SetAlpha(0.0f);
      given->visible = false;
    }
  }
  if (systems->transitions->IsRunning(slide)) {
    if (disconnected) {
      if (state == SHOWN) {
        SlideOut();
      } else {
        visible = false;
        toggle->SetDisabled(true);
      }
    }
    return;
  }
  float at = systems->transitions->GetValue(slide);
  panel->SetX(at);
  if (!systems->transitions->IsDone(slide)) return;
  if (state == COMING) {
    toggle->SetDisabled(false);
    send->SetDisabled(false);
    request->SetDisabled(false);
    state = SHOWN;
  } else if (state == GOING) {
    toggle->SetDisabled(false);
    send->SetDisabled(true);
    request->SetDisabled(true);
    state = HIDDEN;
  }
  systems->transitions->Pause(slide);
}

void CCoopAllyInfoSlider::OnDeleteChildren() {
  panel = 0;
  toggle = send = request = 0;
  asked = 0;
  allyCash = sendText = 0;
}

void CCoopAllyInfoSlider::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (!button || (state & ~2) == COMING || disconnected) return;
  if (button->name == "Toggle") {
    if (state) {
      if (state == SHOWN) SlideOut();
    } else {
      SlideIn();
    }
  } else if (button->name == "SendCash") {
    SAllyGaveMoney gave;
    gave.amount = CashToSend();
    SendNetworkEvent(gave, reinterpret_cast<CLegacyNetworkQueue *>(systems->connection));
    systems->mode->SpendCash(gave.amount);
  } else if (button->name == "RequestCash") {
    SendNetworkEvent(SNetworkEventData(41), reinterpret_cast<CLegacyNetworkQueue *>(systems->connection));
  }
}

void CCoopAllyInfoSlider::OnMoneyUpdate(SAllyEvent *event) {
  SAllySentMoneyUpdate *update = dynamic_cast<SAllySentMoneyUpdate *>(event->data);
  allyCash->SetText(StringHelper::Format("%.0f", update->money));
}

void CCoopAllyInfoSlider::OnCashRequest(SAllyEvent *event) {
  if (!systems->transitions->IsRunning(askedFade)) return;
  systems->transitions->Resume(askedFade);
  asked->SetAlpha(0.0f, 4);
  asked->visible = true;
}

void CCoopAllyInfoSlider::OnGaveMoney(SAllyEvent *event) {
  SAllyGaveMoney *gave = dynamic_cast<SAllyGaveMoney *>(event->data);
  if (gave->amount == 0) return;
  given->SetText(StringHelper::Format("+$%.0f", gave->amount));
  if (!systems->transitions->IsRunning(givenFade)) return;
  systems->transitions->Resume(givenFade);
  systems->transitions->Resume(givenSlide);
  given->SetAlpha(0.0f);
  given->visible = true;
}

void CCoopAllyInfoSlider::OnDisconnectGame() { disconnected = true; }
