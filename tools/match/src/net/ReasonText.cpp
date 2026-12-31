// The text for why a connection of the newer code ended.
// MATCH 0x861678 _Z13GetReasonTextN16CConnectionStats7eReasonE
#include <boost/system/error_code.hpp>
#include <string>
#include "connection_stats.h"

std::string GetReasonText(CConnectionStats::eReason reason) {
  std::string text = "No reason";
  switch (reason) {
    case 1: text = "Could Not Establish"; break;
    case 2: text = "Could Not Accept"; break;
    case 3: text = "Local"; break;
    case 4: text = "Read Error"; break;
    case 5: text = "Write Error"; break;
    case 6: text = "Receive Timeout"; break;
    case 7: text = "Saturated"; break;
    case 8: text = "Session Expired"; break;
    case 9: text = "Other"; break;
  }
  return text;
}
