// A colour, four bytes. The class name is in the binary.
#pragma once

struct CRGBA {
  CRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
  explicit CRGBA(unsigned rgba);
  CRGBA(const CRGBA &o);
  ~CRGBA();
  operator unsigned() const { return value; }
  union {
    unsigned value;
    struct {
      unsigned char r, g, b, a;
    };
  };
};
