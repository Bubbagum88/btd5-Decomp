// BTD5
// MATCH 0x7afe90 _ZN15IGameController6CreateEv
// MATCH 0x7afee8 _ZN15IGameControllerD2Ev
// MATCH 0x7afeec _ZN16C_GameControllerD0Ev
// MATCH 0x7afef0 _ZN16C_GameController8GetValueEj
// MATCH 0x7afefc _ZN16C_GameController8GetStateEj
// MATCH 0x7aff08 _ZN16C_GameController6UpdateEv
#include "input.h"

class C_GameController : public IGameController {
public:
  C_GameController() : unknown8(false), unknownc(0), unknown10(0), unknown14(0) { memset(buttons, 0, sizeof buttons); }
  virtual float GetValue(unsigned button) { return buttons[button].value; }
  virtual int GetState(unsigned button) { return buttons[button].state; }
  virtual void Update() {}
private:
  bool unknown8;
  int unknownc, unknown10, unknown14;
  struct SButton {
    float value;
    int state;
  } buttons[21];                           // +0x18
};

IGameController *IGameController::Create() { return new C_GameController; }
