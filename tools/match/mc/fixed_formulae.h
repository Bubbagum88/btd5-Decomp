// CITY_FORMULA functions used by other units (defined in BloonsMonkeyCityFixedFormulae.cpp).
#pragma once
#include "mc_min.h"
namespace CITY_FORMULA {
int CaptureXP(const int &base, const int &mult, const float &d, const unsigned &tier);
int CaptureCash(const int &base, const float &mult, const int &d, const int &perTier, const int &fixed);
int CaptureBloonstones(const int &base, const float &mult, const int &d);
int CaptureBloontonium(const int &base, const bool &, const float &, const int &);
float SumDifficulty(const unsigned &a, const float &b, const float &c);
int CaptureTier(const unsigned long &level, const float &a, const float &b, const float &c);
int HonorWon();                                                                          // 0x682194
int HonorLost();                                                                         // 0x68219c
unsigned BloontoniumForDefence(bool won, unsigned rounds, unsigned allRounds);  // 0x682248
int CashPerCityLevel(unsigned long level);                                                         // 0x6822ac, lost with a city
int Product(const int &a, const int &b);                                                 // 0x681818
int BloontoniumMade(const double &seconds, float multiplier);
}
