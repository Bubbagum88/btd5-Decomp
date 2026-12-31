// MATCH 0xa48bf4 _ZN20CMoveToTouchMovementC2Ev
// MATCH 0xa48c8c _ZN20CMoveToTouchMovementD2Ev
// MATCH 0xa48ce8 _ZN20CMoveToTouchMovementD0Ev
// MATCH 0xa48d4c _ZNK20CMoveToTouchMovement5CloneEv
// MATCH 0xa48d9c _ZN20CMoveToTouchMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa48e5c _ZN20CMoveToTouchMovement6UpdateERKf
#include "movement.h"

class CGameHudScreen {
public:
  virtual ~CGameHudScreen();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void ChangeTouchCount(int by);           // slot 25
};
class CScreenManager {
public:
  CGameHudScreen *Find(const std::string &name);   // 0xb70f98
};

CMoveToTouchMovement::CMoveToTouchMovement()
    : CWeaponTaskMovement(kMoveToTouchMovement), speed(0), goal(GetScreenSize().width / 2, GetScreenSize().height / 2),
      hud(0) {}
CMoveToTouchMovement::~CMoveToTouchMovement() {
  if (hud) hud->ChangeTouchCount(-1);
}
CWeaponTaskMovement *CMoveToTouchMovement::Clone() const { return new CMoveToTouchMovement(*this); }

void CMoveToTouchMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  if (task && !task->done) {
    CGameHudScreen *h = task->systems->screens->Find("GameHudScreen");
    hud = h;
    if (h) h->ChangeTouchCount(1);
  }
}

void CMoveToTouchMovement::Update(const float &dt) {
  if (task && !task->done) {
    goal = task->tower->GetAim();
    CVec2 d = goal - task->GetPosition();
    d.Normalise();
    CVec2 step = d * speed * dt;
    CVec2 to = step + task->GetPosition();
    if (d.Dot(goal - to) < 0) to = goal;
    task->MoveTo(to);
  }
}
