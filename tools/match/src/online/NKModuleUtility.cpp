// Asks for the server's clock. File and method names chosen, class name from the binary.
// MATCH 0x806860 _GLOBAL__sub_I_NKModuleUtility.cpp
// MATCH 0x806c7c _ZN15NKModuleUtility7GetTimeERK20NKRequestUtilityTimeN5boost9function2IvPK7NKError21NKResponseUtilityTimeEE
// MATCH 0x807044 _ZN6NKJSON6ToTextI20NKRequestUtilityTimeEEKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEERKT_
// MATCH 0x807140 _ZN15NKModuleUtility6OnTimeEPK7NKError17NKMessageResponse14RequestContext
// MATCH 0x807254 _ZN5boost11make_sharedINS_9function2IvPK7NKError21NKResponseUtilityTimeEEJRS6_EEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x807390 _ZN5boost10shared_ptrINS_9function2IvPK7NKError21NKResponseUtilityTimeEEED2Ev
// MATCH 0x8073f0 _ZN6NKJSON5ParseI21NKResponseUtilityTimeEEbRT_RKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEE
// MATCH 0x80755c _ZN5boost6detail18sp_counted_impl_pdIPNS_9function2IvPK7NKError21NKResponseUtilityTimeEENS0_13sp_ms_deleterIS7_EEED2Ev
// MATCH 0x8075b4 _ZN5boost6detail18sp_counted_impl_pdIPNS_9function2IvPK7NKError21NKResponseUtilityTimeEENS0_13sp_ms_deleterIS7_EEED0Ev
// MATCH 0x807608 _ZN5boost6detail18sp_counted_impl_pdIPNS_9function2IvPK7NKError21NKResponseUtilityTimeEENS0_13sp_ms_deleterIS7_EEE7disposeEv
// MATCH 0x807654 _ZN5boost6detail18sp_counted_impl_pdIPNS_9function2IvPK7NKError21NKResponseUtilityTimeEENS0_13sp_ms_deleterIS7_EEE11get_deleterERKSt9type_info
// MATCH 0x807670 _ZN5boost6detail18sp_counted_impl_pdIPNS_9function2IvPK7NKError21NKResponseUtilityTimeEENS0_13sp_ms_deleterIS7_EEE19get_untyped_deleterEv
// MATCH 0x807678 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf3Iv15NKModuleUtilityPK7NKError17NKMessageResponse14RequestContextEENS3_5list4INS3_5valueIPS7_EENS_3argILi1EEENSI_ILi2EEENSI_ILi3EEEEEEEE6manageERKNS1_15function_bufferERSP_NS1_30functor_manager_operation_typeE
// MATCH 0x807728 _ZN5boost6detail8function26void_function_obj_invoker3INS_3_bi6bind_tIvNS_4_mfi3mf3Iv15NKModuleUtilityPK7NKError17NKMessageResponse14RequestContextEENS3_5list4INS3_5valueIPS7_EENS_3argILi1EEENSI_ILi2EEENSI_ILi3EEEEEEEvSA_SB_SC_E6invokeERNS1_15function_bufferESA_SB_SC_
// MATCH 0x807760 _ZN5boost3_bi5list4INS0_5valueIP15NKModuleUtilityEENS_3argILi1EEENS6_ILi2EEENS6_ILi3EEEEclINS_4_mfi3mf3IvS3_PK7NKError17NKMessageResponse14RequestContextEENS0_7rrlist3ISG_SH_SI_EEEEvNS0_4typeIvEERT_RT0_i
// MATCH 0x8079b8 _ZNK5boost4_mfi3mf3Iv15NKModuleUtilityPK7NKError17NKMessageResponse14RequestContextEclEPS2_S5_S6_S7_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_names.h"
#include "nk_modules.h"

extern bool useTimeServer;  // 0xb6a632, true at start

// 0x806c7c
void NKModuleUtility::GetTime(const NKRequestUtilityTime &request, TimeCallback callback) {
  if (useTimeServer) {
    Request(NKEndpoints::UtilityTimeServer(), NKJSON::ToText(request), kHttpPost, boost::bind(&NKModuleUtility::OnTime, this, _1, _2, _3),
            boost::make_shared<TimeCallback>(callback));
  } else {
    Request(NKEndpoints::UtilityTime(), NKJSON::ToText(request), kHttpPost, boost::bind(&NKModuleUtility::OnTime, this, _1, _2, _3),
            boost::make_shared<TimeCallback>(callback));
  }
}

// 0x807140
void NKModuleUtility::OnTime(const NKError *error, NKMessageResponse response, RequestContext context) {
  NKResponseUtilityTime answer;
  NKJSON::Parse(answer, response.data);
  if (context.user && !context.user->empty()) {
    boost::shared_ptr<TimeCallback> callback = boost::static_pointer_cast<TimeCallback>(context.user);
    (*callback)(error, answer);
  }
}
