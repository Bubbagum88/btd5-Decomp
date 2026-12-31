// A colour, CColour in the binary.
#pragma once
class CColour {
public:
  CColour(int r, int g, int b, int a);           // 0x879afc
  CColour(const CColour &o);                     // 0x879b24
  ~CColour();                                    // 0x879b7c
  unsigned char r, g, b, a;
};
