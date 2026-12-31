// An amount on its way from one limit to the next, such as XP in a level. Class and names are ours.
// MATCH 0x472fb4 _GLOBAL__sub_I_Progress.cpp
// MATCH 0x4730f0 _ZN9SProgressC2Ev
// MATCH 0x4730fc _ZNK9SProgress11GetFractionEv
// MATCH 0x47315c _ZN9SProgress3AddERKd
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "progress.h"
#include "../ability/math_helper.h"

SProgress::SProgress() : at(0), from(0), to(0) {}
float SProgress::GetFraction() const {
  if (to == 0) return 1;
  return Clamp((at - from) / (to - from), 0.0, 1.0);
}
double SProgress::Add(const double &amount) {
  double added = at + amount > to ? to - at : amount;
  at += added;
  return amount - added;
}
