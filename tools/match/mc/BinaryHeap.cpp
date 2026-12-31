// Files: a header, of what pops up first. Its classes are used by the screens' constructors.
// MATCH 0xaeb530 _ZN3DTS16binary_heap_baseIP11CPopupEventNSt6__ndk16vectorINS3_4pairIS2_yEENS3_9allocatorIS6_EEEEED2Ev
// MATCH 0xaeb6a4 _ZN3DTS16binary_heap_baseIP11CPopupEventNSt6__ndk16vectorINS3_4pairIS2_yEENS3_9allocatorIS6_EEEEE6removeEj
// MATCH 0xaed388 _ZN3DTS19binary_heap_orderedIP11CPopupEventyNSt6__ndk16vectorINS3_4pairIS2_yEENS3_9allocatorIS6_EEEEE4pushERKS2_
// MATCH 0xaed46c _ZNK3DTS19binary_heap_orderedIP11CPopupEventyNSt6__ndk16vectorINS3_4pairIS2_yEENS3_9allocatorIS6_EEEEE3getEj
// MATCH 0xaed478 _ZN3DTS19binary_heap_orderedIP11CPopupEventyNSt6__ndk16vectorINS3_4pairIS2_yEENS3_9allocatorIS6_EEEEE7compareEjj
// MATCH 0x8421d8 _ZN5boost15throw_exceptionINS_17bad_function_callEEEvRKT_
// MATCH 0x8422ac _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_17bad_function_callEEEED1Ev
// MATCH 0x84234c _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_17bad_function_callEEEEC1ERKS4_

#include <boost/none.hpp>
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/pixel_formats.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/link_error.h"
#include "constants/territory_colours.h"
#include "constants/terrain_names.h"
#include "constants/link_names.h"
#include "constants/building_kinds.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "constants/effect_names.h"
#include "constants/sound_names.h"
#include "constants/tutorial_names.h"
#include "game_screen.h"




template class DTS::binary_heap_ordered<CPopupEvent *, unsigned long long, std::vector<std::pair<CPopupEvent *, unsigned long long> > >;
