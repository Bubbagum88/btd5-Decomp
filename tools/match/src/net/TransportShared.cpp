// The part that both sides of the transport use.
// MATCH 0x86ecf0 _ZN9Transport6Shared3GetEPPS0_
#include "transport_shared.h"

namespace Transport {

Shared *Shared::Get(Shared **shared) {
  return *shared;
}

}
