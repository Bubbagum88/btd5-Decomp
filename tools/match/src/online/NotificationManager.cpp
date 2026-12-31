// Messages from the server and reminders in the phone's notification bar. File name chosen.
// MATCH 0x81c7d0 _GLOBAL__sub_I_NotificationManager.cpp
// MATCH 0x81cc30 _ZN20CNotificationManager3GetEv
// MATCH 0x81ccfc _ZN20CNotificationManagerD2Ev
// MATCH 0x81cd48 _ZN20CNotificationManagerD0Ev
// MATCH 0x81cd9c _ZN20CNotificationManager13RegisterTokenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x81cfd0 _ZN20CNotificationManager12OnRegisteredEPK7NKError22NKResponsePushRegister
// MATCH 0x81cfdc _ZN5boost9function2IvPK7NKError22NKResponsePushRegisterED2Ev
// MATCH 0x81d01c _ZN21NKRequestPushRegisterD2Ev
// MATCH 0x81d05c _ZN20CNotificationManager8ReceivedER13SNotification
// MATCH 0x81d31c _ZN20CNotificationManager9OnSuccessERK12SHttpRequest
// MATCH 0x81d320 _ZN20CNotificationManager9OnFailureERK12SHttpRequest
// MATCH 0x81d324 _ZN12NKModulePushD0Ev
// MATCH 0x81d33c _ZNSt6__ndk113__vector_baseI13SNotificationNS_9allocatorIS1_EEED2Ev
// MATCH 0x81d408 _ZNSt6__ndk16vectorI13SNotificationNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x81d5e8 _ZN13SNotificationC2ERKS_
// MATCH 0x81d778 _ZNSt6__ndk114__split_bufferI13SNotificationRNS_9allocatorIS1_EEED2Ev
// MATCH 0x81d814 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf2Iv20CNotificationManagerPK7NKError22NKResponsePushRegisterEENS3_5list3INS3_5valueIPS7_EENS_3argILi1EEENSH_ILi2EEEEEEEE6manageERKNS1_15function_bufferERSN_NS1_30functor_manager_operation_typeE
// MATCH 0x81d8c4 _ZN5boost6detail8function26void_function_obj_invoker2INS_3_bi6bind_tIvNS_4_mfi3mf2Iv20CNotificationManagerPK7NKError22NKResponsePushRegisterEENS3_5list3INS3_5valueIPS7_EENS_3argILi1EEENSH_ILi2EEEEEEEvSA_SB_E6invokeERNS1_15function_bufferESA_SB_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <boost/bind.hpp>
#include "../event/analytics.h"
#include "nk_manager.h"
#include "notification_manager.h"

CNotificationManager *CNotificationManager::instance = NULL;

// 0x81cc30
CNotificationManager *CNotificationManager::Get() {
  if (instance == NULL) instance = new CNotificationManager;
  return instance;
}

// 0x81ccfc
CNotificationManager::~CNotificationManager() {
  if (module) {
    delete module;
    module = NULL;
  }
}

// 0x81cd9c
void CNotificationManager::RegisterToken(const std::string &token) {
  if (registered) return;
  NKRequestPushRegister request;
  request.accessToken = token;
  request.identifier = NKManager::Get()->GetSettings()->GetUserID();
  NKModulePush::RegisterCallback callback = boost::bind(&CNotificationManager::OnRegistered, this, _1, _2);
  NKManager::Get()->GetModules()->GetPush()->Register(request, callback);
}

// 0x81cfd0
void CNotificationManager::OnRegistered(const NKError *error, NKResponsePushRegister response) { registered = response.success; }

// 0x81d05c
void CNotificationManager::Received(SNotification &notification) {
  notification.time = time(NULL);
  if (notification.time + interval > nextTime) nextTime = notification.time + interval;
  CTracking::Get()->Send(CTrackingEvent("pushNoteReceived")
                             .Add("type", notification.type)
                             .Add("title", notification.title)
                             .Add("body", notification.body)
                             .Add("launched", (int)notification.launched),
                         true, 0, 2);
  received.push_back(notification);
}

// 0x81d31c
void CNotificationManager::OnSuccess(const SHttpRequest &request) {}
// 0x81d320
void CNotificationManager::OnFailure(const SHttpRequest &request) {}
