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

union CColour {
  CColour();                             // 0x879af4
  CColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a);  // 0x879afc
  CColour(unsigned colour);              // 0x879b1c
  CColour(const CColour &o);             // 0x879b24
  CColour(const struct SFloatColour &c);  // 0x879b30
  ~CColour();                            // 0x879b7c
  struct SFloatColour ToFloat() const;   // 0x844b90
  const UColour &Packed() const { return *(const UColour *)this; }
  UColour &Packed() { return *(UColour *)this; }
  // All four at once.
  unsigned &Value() { return *(unsigned *)this; }
  const unsigned &Value() const { return *(const unsigned *)this; }
  float asFloat;
  struct {
    unsigned char r, g, b, a;
  };
};

struct SFloatColour {
  SFloatColour() : r(1), g(1), b(1), a(1) {}
  SFloatColour(const CColour &c) : r(c.r / 255.0f), g(c.g / 255.0f), b(c.b / 255.0f), a(c.a / 255.0f) {}
  SFloatColour operator*(const SFloatColour &o) const {
    SFloatColour c;
    c.r = r * o.r;
    c.g = g * o.g;
    c.b = b * o.b;
    c.a = a * o.a;
    return c;
  }
  bool IsWhite() const { return r == 1 && g == 1 && b == 1 && a == 1; }
  float r, g, b, a;
};

inline SFloatColour CColour::ToFloat() const { return SFloatColour(*this); }
