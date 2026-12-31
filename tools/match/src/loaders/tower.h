// CBaseTower, as far as the loaders, the rules and the track use it. The "Match BTD5 tower" thread matches its methods.
#pragma once
#include "../map/map_mask.h"

struct TowerPriceModifier {
  virtual ~TowerPriceModifier();
  virtual void unknown2();
  virtual void unknown3();
  virtual float Apply(const float &price) const;    // vf4
};
struct PlaceRect {
  float x, y, width, height;
};
class CColour {
public:
  CColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a);  // 0x879afc
  ~CColour();                                                                   // 0x879b7c
  unsigned char r, g, b, a;
};
class CBaseTower {
public:
  virtual ~CBaseTower();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void v38();
  virtual void v40();
  virtual void v48();
  virtual void v50();
  virtual void MoveTo(Vec2 at);                    // +0x58
  virtual void v60();
  virtual void v68();
  virtual void v70();
  virtual void v78();
  virtual void v80();
  virtual void v88();
  virtual void v90();
  virtual void v98();
  virtual void va0();
  virtual void va8();
  virtual void vb0();
  virtual void vb8();
  virtual void vc0();
  virtual void vc8();
  virtual void vd0();
  virtual void vd8();
  virtual void ve0();
  virtual void ve8();
  virtual void vf0();
  virtual void vf8();
  virtual void v100();
  virtual const Vec2 &GetPosition() const;         // +0x108
  PlaceRect GetPlace() const;                      // 0x4b9190
  void SetShadow(CColour c);                       // 0x4b7944

  const TowerPriceModifier &Price() const { return price; }

  char pad8[0x100];
  unsigned long type;                              // +0x108, one bit
  char pad110[0x25];
  bool unknown135;
  char pad136[0x66];
  unsigned worth;                                  // +0x19c, what has been paid for it
  TowerPriceModifier price;                        // +0x1a0
  char padprice[0x1c9 - 0x1a0 - sizeof(TowerPriceModifier)];
  bool onWater, onLand, onTrack;                   // +0x1c9
  char pad1cc[2];
  bool isRound;                                    // +0x1ce
  char pad1cf;
  float radius;                                    // +0x1d0
  char pad1d4[0x11a];
  bool usesCrucible;                               // +0x2ee, name guessed
};
