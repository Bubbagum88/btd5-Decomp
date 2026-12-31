// The buttons of the screens and who gets their presses. Class names are in the binary.
#pragma once
#include <string>
#include "sprite.h"

class CSpriteButton;
class IButtonDelegate {
public:
  IButtonDelegate();                               // 0xb6b738
  virtual ~IButtonDelegate();                      // 0xb6b774
  virtual void OnButton(CSpriteButton *button);
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  char pad8[0x68];
};
class CBaseButton {
public:
  virtual ~CBaseButton();
  virtual void button_vf2();
  virtual void button_vf3();
  virtual void button_vf4();
  virtual void button_vf5();
  virtual void button_vf6();
  virtual void button_vf7();
  virtual void button_vf8();
  virtual void button_vf9();
  virtual void button_vf10();
  virtual void InputButton(const float &dt);
  virtual void AddDelegate(void *delegate);
  virtual void button_vf13();
  virtual void button_vf14();
  virtual void button_vf15();
  virtual void button_vf16();
  virtual void button_vf17();
  virtual void button_vf18();
  virtual void button_vf19();
  virtual void DrawButton(int pass);
  const std::string &GetName() const { return name; }
  char pad8[0x78];
  std::string name;                                // +0x80
  char pad98[0x70];
};
class CSpriteButton : public CBaseButton, public CBasePositionableObject {
public:
  virtual ~CSpriteButton();
};
