// The ice of the Absolute Zero ability.
// MATCH 0xa2ddf0 _ZN25CAbsoluteZeroStatusEffectD0Ev
// MATCH 0xa2de20 _ZNK25CAbsoluteZeroStatusEffect5CloneEv
// MATCH 0xa2dedc _ZNK25CAbsoluteZeroStatusEffect7GetFlagEv
// MATCH 0xa2dee4 _ZThn56_N25CAbsoluteZeroStatusEffectD1Ev
// MATCH 0xa2df08 _ZThn56_N25CAbsoluteZeroStatusEffectD0Ev
#include "status_effect.h"

CStatusEffect *CAbsoluteZeroStatusEffect::Clone() const {
  CAbsoluteZeroStatusEffect *e = new CAbsoluteZeroStatusEffect(textures, duration, layers);
  e->layers = layers;
  e->layersLeft = layersLeft;
  e->wasImmune = wasImmune;
  return e;
}
