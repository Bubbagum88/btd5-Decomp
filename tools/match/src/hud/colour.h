// Colours. Red in the lowest byte. Names are ours.
#pragma once

union UColour {
  unsigned value;
  struct {
    unsigned char r, g, b, a;
  };
};

inline unsigned PackColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
  UColour c;
  c.r = r;
  c.g = g;
  c.b = b;
  c.a = a;
  return c.value;
}

struct CColour {
  CColour();                             // 0x879af4
  CColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a);  // 0x879afc
  CColour(unsigned colour);              // 0x879b1c
  CColour(const CColour &o);             // 0x879b24
  CColour(const struct SFloatColour &c);  // 0x879b30
  ~CColour();                            // 0x879b7c
  UColour colour;
};

extern const CColour kColourGreen;       // 0xb851f0 (94, 214, 0)
extern const CColour kColourRed;         // 0xb85214 (233, 0, 0)
extern const CColour kColourWhite;       // 0xb8521c

struct SFloatColour {
  SFloatColour() : r(1), g(1), b(1), a(1) {}
  SFloatColour(const CColour &c) : r(c.colour.r / 255.0f), g(c.colour.g / 255.0f), b(c.colour.b / 255.0f), a(c.colour.a / 255.0f) {}
  SFloatColour operator*(const SFloatColour &o) const {
    SFloatColour c;
    c.r = r * o.r;
    c.g = g * o.g;
    c.b = b * o.b;
    c.a = a * o.a;
    return c;
  }
  bool operator!=(const SFloatColour &o) const { return r != o.r || g != o.g || b != o.b || a != o.a; }
  bool IsWhite() const { return r == 1 && g == 1 && b == 1 && a == 1; }
  float r, g, b, a;
};
inline SFloatColour ToFloat(const CColour &c) { return SFloatColour(c); }  // 0x844b90
