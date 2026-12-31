#pragma once
struct SProgress {
  SProgress();                               // 0x4730f0
  float GetFraction() const;                 // 0x4730fc, 1 without a next limit
  double Add(const double &amount);          // 0x47315c, up to the limit; returns what is left over
  double at, from, to;
};
