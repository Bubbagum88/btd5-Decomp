// The connection manager of the old co-op code: a thin class over CNetMgrImpl, and the base class of whoever uses a connection.
// MATCH 0x7bdbb4 _GLOBAL__sub_I_LegacyNetConnectionManager.cpp
// MATCH 0x7bde40 _ZN27CLegacyNetConnectionManagerC2Ev
// MATCH 0x7bdf3c _ZN5boost11make_sharedI11CNetMgrImplJEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x7be038 _ZN5boost10shared_ptrI11CNetMgrImplED2Ev
// MATCH 0x7be098 _ZN27CLegacyNetConnectionManager6UpdateERKf
// MATCH 0x7be0a0 _ZN27CLegacyNetConnectionManager7ConnectEi12SNetworkHostPNS_19IConnectionDelegateE
// MATCH 0x7be184 _ZN27CLegacyNetConnectionManager21SetConnectionDelegateEmPNS_19IConnectionDelegateE
// MATCH 0x7be18c _ZN27CLegacyNetConnectionManager4SendEPNS_19IConnectionDelegateEm15CNetworkMessage
// MATCH 0x7be194 _ZN27CLegacyNetConnectionManager10DisconnectEm
// MATCH 0x7be19c _ZN27CLegacyNetConnectionManager7GetHostEm
// MATCH 0x7be1a4 _ZN27CLegacyNetConnectionManager14GetCloseReasonERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// MATCH 0x7be1ac _ZN27CLegacyNetConnectionManager9IsAddressERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7be1b0 _ZN27CLegacyNetConnectionManager3LogEmPKcz
// MATCH 0x7be340 _ZN27CLegacyNetConnectionManager19IConnectionDelegateD2Ev
// MATCH 0x7be430 _ZN27CLegacyNetConnectionManager19IConnectionDelegateD0Ev
// MATCH 0x7be434 _ZN27CLegacyNetConnectionManager19IConnectionDelegate23ConnectionStateChanged_EmNS_17eConnectionStatusE
// MATCH 0x7be564 _ZN5boost4asio6detail13posix_tss_ptrINS1_10call_stackINS1_15task_io_serviceENS1_27task_io_service_thread_infoEE7contextEED2Ev
// MATCH 0x7be5b4 _ZN5boost4asio6detail13posix_tss_ptrINS1_10call_stackINS1_15task_io_serviceENS1_27task_io_service_thread_infoEE7contextEEC2Ev
// MATCH 0x7be648 _ZN5boost15throw_exceptionINS_6system12system_errorEEEvRKT_
// MATCH 0x7be790 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEED1Ev
// MATCH 0x7be7f4 _ZN5boost16exception_detail19error_info_injectorINS_6system12system_errorEED2Ev
// MATCH 0x7be858 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEEC1ERKS5_
// MATCH 0x7be94c _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEED0Ev
// MATCH 0x7be9b8 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEE5cloneEv
// MATCH 0x7bea04 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEE7rethrowEv
// MATCH 0x7bea50 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEED1Ev
// MATCH 0x7beab8 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEED0Ev
// MATCH 0x7beb28 _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEE5cloneEv
// MATCH 0x7beb7c _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEE7rethrowEv
// MATCH 0x7bebd0 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEED1Ev
// MATCH 0x7bec3c _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEED0Ev
// MATCH 0x7becb0 _ZN5boost16exception_detail19error_info_injectorINS_6system12system_errorEED0Ev
// MATCH 0x7bed1c _ZThn56_N5boost16exception_detail19error_info_injectorINS_6system12system_errorEED1Ev
// MATCH 0x7bed84 _ZThn56_N5boost16exception_detail19error_info_injectorINS_6system12system_errorEED0Ev
// MATCH 0x7bedf4 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEEC1ERKS6_NS6_9clone_tagE
// MATCH 0x7beee8 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_6system12system_errorEEEEC1ERKS6_
// MATCH 0x7befbc _ZN5boost6detail18sp_counted_impl_pdIP11CNetMgrImplNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x7befec _ZN5boost6detail18sp_counted_impl_pdIP11CNetMgrImplNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x7bf01c _ZN5boost6detail18sp_counted_impl_pdIP11CNetMgrImplNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x7bf040 _ZN5boost6detail18sp_counted_impl_pdIP11CNetMgrImplNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x7bf05c _ZN5boost6detail18sp_counted_impl_pdIP11CNetMgrImplNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x7be510 __cxx_global_var_init.23
// MATCH 0x7be57c __cxx_global_var_init.24
// MATCH 0x7be598 __cxx_global_var_init.25
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "net_manager_impl.h"
#include <boost/make_shared.hpp>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include "../ability/logger.h"
static const char *const SOURCE = "Networking/Legacy/Multiplayer/LegacyNetConnectionManager.cpp";

CLegacyNetConnectionManager *gLegacyConnections;
boost::mutex gLogMutex;  // 0xbe88e0
char gLogText[0x5000];  // 0xbe8908

CLegacyNetConnectionManager::CLegacyNetConnectionManager() {
  gLegacyConnections = this;
  impl = boost::make_shared<CNetMgrImpl>();
}
CLegacyNetConnectionManager::~CLegacyNetConnectionManager() {}
void CLegacyNetConnectionManager::Update(const float &dt) { impl->Update(dt); }
tConnectionHandle CLegacyNetConnectionManager::Connect(int protocol, SNetworkHost host, IConnectionDelegate *delegate) {
  return impl->Connect((eRealtimeProtocol)protocol, host, delegate);
}
void CLegacyNetConnectionManager::SetConnectionDelegate(tConnectionHandle handle, IConnectionDelegate *delegate) {
  impl->SetConnectionDelegate(handle, delegate);
}
bool CLegacyNetConnectionManager::Send(IConnectionDelegate *delegate, tConnectionHandle handle, CNetworkMessage message) {
  return impl->Send(delegate, handle, message);
}
void CLegacyNetConnectionManager::Disconnect(tConnectionHandle handle) { impl->Disconnect(handle); }
SNetworkHost CLegacyNetConnectionManager::GetHost(tConnectionHandle handle) { return impl->GetHost(handle); }
void CLegacyNetConnectionManager::GetCloseReason(std::string &reason, tConnectionHandle handle) {
  impl->GetCloseReason(reason, handle);
}
bool CLegacyNetConnectionManager::IsAddress(const std::string &host) { return CNetMgrImpl::IsAddress(host); }
void CLegacyNetConnectionManager::Log(tConnectionHandle handle, const char *format, ...) {
  if (!format) return;
  boost::mutex::scoped_lock lock(gLogMutex);
  SNetworkHost host = gLegacyConnections->GetHost(handle);
  snprintf(gLogText, sizeof(gLogText), "(%lu : %s) ", handle, host.host.c_str());
  strncat(gLogText, format, sizeof(gLogText) - strlen(gLogText));
  va_list arguments;
  va_start(arguments, format);
  Logger::Get().Trace(gLogText, arguments);
  va_end(arguments);
}
CLegacyNetConnectionManager::IConnectionDelegate::~IConnectionDelegate() {
  if (gUseLegacyConnections) gLegacyConnections->GetImpl()->RemoveDelegate(this);
}
void CLegacyNetConnectionManager::IConnectionDelegate::ConnectionStateChanged_(tConnectionHandle handle, CLegacyNetConnectionManager::eConnectionStatus status) {
  try {
    boost::mutex::scoped_lock lock(mutex);
    ConnectionStateChanged(handle, status);
  } catch (...) {
    Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, 0xe4, "Can't lock mutex: %s");
  }
}
