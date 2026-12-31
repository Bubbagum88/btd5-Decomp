// A colour, CColour in the binary.
#pragma once
class CColour {
public:
  CColour();                                     // 0x879af4
  CColour(int r, int g, int b, int a);           // 0x879afc
  CColour(const CColour &o);                     // 0x879b24
  ~CColour();                                    // 0x879b7c
  CColour(const struct SFloatColour &c);         // 0x879b30
  CColour &operator=(const CColour &o) {
    r = o.r;
    g = o.g;
    b = o.b;
    a = o.a;
    return *this;
  }
  // From 0xb851e8; the names are ours, the values are what the start-up code sets.
  static const CColour kText;                    // 0xb851e8, not traced
  static const CColour kLabel;                   // 0xb851ec, not traced
  static const CColour kMoney;                   // 0xb851f0, 94 214 0
  static const CColour kOffer;                   // 0xb851f4, not traced
  static const CColour kBlue;                    // 0xb85208, 72 185 255
  static const CColour kGreen;                   // 0xb85210, 94 214 0
  static const CColour kRed;                     // 0xb85214, 233 0 0
  static const CColour kGold;                    // 0xb85218, 255 204 0
  static const CColour kWhite;                   // 0xb8521c
  static const CColour kReward;                  // 0xb8522c, 94 214 0
  static const CColour kGrey;                    // 0xb85230, 175 175 175
  static const CColour kOff;                     // 0xb85234
  unsigned char r, g, b, a;
};
