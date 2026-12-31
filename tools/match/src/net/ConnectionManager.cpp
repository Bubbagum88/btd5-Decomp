// Runs the connections of the newer co-op code: a thread of its own connects, reads, writes and closes them.
// MATCH 0x764dfc _GLOBAL__sub_I_ConnectionManager.cpp
// MATCH 0x764ff0 _ZN18CConnectionManagerC2EP13CEventManagerP12CDebugStream
// MATCH 0x765414 _ZNSt6__ndk16vectorIN18CConnectionManager5STaskENS_9allocatorIS2_EEED2Ev
// MATCH 0x7654a8 _ZN12CDelegateMapD2Ev
// MATCH 0x765558 _ZNSt6__ndk112__deque_baseINS_4pairIP9CListenerP19IConnectionDelegateEENS_9allocatorIS6_EEED2Ev
// MATCH 0x765614 _ZNSt6__ndk110__list_impIP11CConnectionNS_9allocatorIS2_EEED2Ev
// MATCH 0x765670 _ZNSt6__ndk112__deque_baseINS_4pairIP11CConnectionP19IConnectionDelegateEENS_9allocatorIS6_EEED2Ev
// MATCH 0x76572c _ZN18CConnectionManagerD2Ev
// MATCH 0x765a38 _ZN18CConnectionManager13MarkAsGarbageEP11CConnectionP19IConnectionDelegate
// MATCH 0x765b48 _ZN18CConnectionManager3LogEmPKcz
// MATCH 0x765d30 _ZN18CConnectionManager25SetReceiveOnNetworkThreadEb
// MATCH 0x765d38 _ZN18CConnectionManager13TrackDelegateEmP19IConnectionDelegateNS_9eTrackingE
// NEAR  0x7660a0 _ZN18CConnectionManager7ConnectERmP19IConnectionDelegateN11CConnection9eProtocolEb12SNetworkHostRKNSt6__ndk112basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEE
// NEAR  0x7660a0 _ZN18CConnectionManager7ConnectERmP19IConnectionDelegateN11CConnection9eProtocolEb12SNetworkHostRKNSt6__ndk112basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEE (stack slots)
// MATCH 0x76627c _ZN18CConnectionManager13TransportLostERKN9Transport10ConnectionE
// MATCH 0x76655c _ZN18CConnectionManager10DisconnectERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x766674 _ZN18CConnectionManager14CloseListenersEP19IConnectionDelegate
// MATCH 0x766958 _ZN18CConnectionManager7GetHostER12SNetworkHostm
// MATCH 0x7669d4 _ZN18CConnectionManager14RemoveDelegateEP19IConnectionDelegate
// NEAR  0x766bbc _ZN18CConnectionManager20FlushDelegateReceiveEmP19IConnectionDelegate (the game keeps the answer of the queue in a register)
// MATCH 0x766dd8 _ZN18CConnectionManager7UntrackEm
// MATCH 0x766ec8 _ZN18CConnectionManager14FlushReceivingEv
// MATCH 0x76701c _ZN18CConnectionManager4LockEv
// MATCH 0x7670ec _ZN18CConnectionManager6UnlockEv
// MATCH 0x767124 _ZN18CConnectionManager18StartNetworkThreadEv
// MATCH 0x767218 _ZN18CConnectionManager13NetworkThreadEv
// MATCH 0x76747c _ZN5boost6threadC2IM18CConnectionManagerFvvEPS2_EET_T0_NS_10disable_ifINS_13thread_detail14is_convertibleIRS6_NS_17thread_attributesEEEPNS0_5dummyEE4typeE
// MATCH 0x7675a0 _ZN18CConnectionManager17StopNetworkThreadEv
// MATCH 0x767738 _ZN5boost9function0IvED2Ev
// MATCH 0x767778 _ZN18CConnectionManager27_NetworkThread_CleanGarbageEv
// MATCH 0x767a80 _ZN18CConnectionManager30_NetworkThread_UpdateDelegatesEv
// MATCH 0x767b08 _ZN18CConnectionManager26_NetworkThread_RunAsyncOpsEv
// MATCH 0x767d68 _ZN18CConnectionManager44_NetworkThread_UpdateTrackedSendingDelegatesEv
// MATCH 0x768194 _ZN18CConnectionManager22_NetworkThread_WriteCBERKN9Transport5ErrorERKNS0_10ConnectionEj
// MATCH 0x7684e0 _ZN5boost9function3IvRKN9Transport5ErrorERKNS1_10ConnectionEjED2Ev
// MATCH 0x768520 _ZN11CConnectionD2Ev
// MATCH 0x768608 _ZN18CConnectionManager40_NetworkThread_ProcessPendingConnectionsEv
// MATCH 0x76888c _ZN18CConnectionManager38_NetworkThread_ProcessPendingListenersEv
// MATCH 0x768b48 _ZNSt6__ndk16vectorIN18CConnectionManager5STaskENS_9allocatorIS2_EEE5eraseENS_11__wrap_iterIPKS2_EE
// MATCH 0x768ca0 _ZN18CConnectionManager24_NetworkThread_ConnectCBERKN9Transport5ErrorERKNS0_10ConnectionE
// NEAR  0x769068 _ZN18CConnectionManager21_NetworkThread_ReadCBERKN9Transport5ErrorERKNS0_10ConnectionE (one call too many, 4 bytes)
// MATCH 0x769428 _ZN5boost9function2IvRKN9Transport5ErrorERKNS1_10ConnectionEED2Ev
// MATCH 0x769468 _ZN18CConnectionManager23_NetworkThread_ListenCBERKN9Transport5ErrorERKNS0_8ListenerE
// MATCH 0x769578 _ZN18CConnectionManager23_NetworkThread_AcceptCBERKN9Transport5ErrorERKNS0_8ListenerERKNS0_10ConnectionERK12SNetworkHost
// MATCH 0x769a10 _ZN11CRingBufferINSt6__ndk16vectorIhNS0_9allocatorIhEEEELm1024EE7DiscardEm
// MATCH 0x769b50 _ZN5boost9function4IvRKN9Transport5ErrorERKNS1_8ListenerERKNS1_10ConnectionERK12SNetworkHostED2Ev
// MATCH 0x769b90 _ZN5boost9function2IvRKN9Transport5ErrorERKNS1_8ListenerEED2Ev
// MATCH 0x769bd0 _ZN18CConnectionManager14SetCloseReasonEmN16CConnectionStats7eReasonE
// MATCH 0x769c24 _ZN18CConnectionManager14GetCloseReasonEm
// MATCH 0x769c90 _ZNSt6__ndk16__treeINS_12__value_typeImP11CConnectionEENS_19__map_value_compareImS4_NS_4lessImEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// MATCH 0x769ccc _ZNSt6__ndk120__throw_bad_weak_ptrEv
// MATCH 0x769cfc _ZNSt6__ndk15dequeINS_4pairIP11CConnectionP19IConnectionDelegateEENS_9allocatorIS6_EEE19__add_back_capacityEv
// MATCH 0x76a2f0 _ZNSt6__ndk114__split_bufferIPNS_4pairIP11CConnectionP19IConnectionDelegateEENS_9allocatorIS7_EEE9push_backEOS7_
// MATCH 0x76a49c _ZNSt6__ndk114__split_bufferIPNS_4pairIP11CConnectionP19IConnectionDelegateEENS_9allocatorIS7_EEE10push_frontEOS7_
// MATCH 0x76a650 _ZN5boost6detail11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS2_5list1INS2_5valueIPS6_EEEEEEED0Ev
// MATCH 0x76a668 _ZN5boost6detail11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS2_5list1INS2_5valueIPS6_EEEEEEE3runEv
// MATCH 0x76a684 _ZN5boost6detail20sp_pointer_constructINS0_16thread_data_baseENS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS4_5list1INS4_5valueIPS8_EEEEEEEEEEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x76a774 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS3_5list1INS3_5valueIPS7_EEEEEEEEED0Ev
// MATCH 0x76a778 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS3_5list1INS3_5valueIPS7_EEEEEEEEE7disposeEv
// MATCH 0x76a790 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS3_5list1INS3_5valueIPS7_EEEEEEEEE11get_deleterERKSt9type_info
// MATCH 0x76a798 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS3_5list1INS3_5valueIPS7_EEEEEEEEE19get_untyped_deleterEv
// MATCH 0x76a7a0 _ZNK5boost23enable_shared_from_thisINS_6detail16thread_data_baseEE22_internal_accept_ownerIS2_NS1_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS6_5list1INS6_5valueIPSA_EEEEEEEEEEvPKNS_10shared_ptrIT_EEPT0_
// MATCH 0x76a8a0 _ZN5boost9function0IvE11move_assignERS1_
// MATCH 0x76a960 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS3_5list1INS3_5valueIPS7_EEEEEEE6manageERKNS1_15function_bufferERSG_NS1_30functor_manager_operation_typeE
// MATCH 0x76aa10 _ZN5boost6detail8function26void_function_obj_invoker0INS_3_bi6bind_tIvNS_4_mfi3mf0Iv18CConnectionManagerEENS3_5list1INS3_5valueIPS7_EEEEEEvE6invokeERNS1_15function_bufferE
// MATCH 0x76aa2c _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf3Iv18CConnectionManagerRKN9Transport5ErrorERKNS8_10ConnectionEjEENS3_5list4INS3_5valueIPS7_EENS_3argILi1EEENSK_ILi2EEENSK_ILi3EEEEEEEE6manageERKNS1_15function_bufferERSR_NS1_30functor_manager_operation_typeE
// MATCH 0x76aadc _ZN5boost6detail8function26void_function_obj_invoker3INS_3_bi6bind_tIvNS_4_mfi3mf3Iv18CConnectionManagerRKN9Transport5ErrorERKNS8_10ConnectionEjEENS3_5list4INS3_5valueIPS7_EENS_3argILi1EEENSK_ILi2EEENSK_ILi3EEEEEEEvSB_SE_jE6invokeERNS1_15function_bufferESB_SE_j
// MATCH 0x76aaf8 _ZN5boost9function0IvE4swapERS1_
// MATCH 0x76ab90 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf2Iv18CConnectionManagerRKN9Transport5ErrorERKNS8_10ConnectionEEENS3_5list3INS3_5valueIPS7_EENS_3argILi1EEENSK_ILi2EEEEEEEE6manageERKNS1_15function_bufferERSQ_NS1_30functor_manager_operation_typeE
// MATCH 0x76ac40 _ZN5boost6detail8function26void_function_obj_invoker2INS_3_bi6bind_tIvNS_4_mfi3mf2Iv18CConnectionManagerRKN9Transport5ErrorERKNS8_10ConnectionEEENS3_5list3INS3_5valueIPS7_EENS_3argILi1EEENSK_ILi2EEEEEEEvSB_SE_E6invokeERNS1_15function_bufferESB_SE_
// MATCH 0x76ac5c _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf2Iv18CConnectionManagerRKN9Transport5ErrorERKNS8_8ListenerEEENS3_5list3INS3_5valueIPS7_EENS_3argILi1EEENSK_ILi2EEEEEEEE6manageERKNS1_15function_bufferERSQ_NS1_30functor_manager_operation_typeE
// MATCH 0x76ad0c _ZN5boost6detail8function26void_function_obj_invoker2INS_3_bi6bind_tIvNS_4_mfi3mf2Iv18CConnectionManagerRKN9Transport5ErrorERKNS8_8ListenerEEENS3_5list3INS3_5valueIPS7_EENS_3argILi1EEENSK_ILi2EEEEEEEvSB_SE_E6invokeERNS1_15function_bufferESB_SE_
// MATCH 0x76ad28 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf4Iv18CConnectionManagerRKN9Transport5ErrorERKNS8_8ListenerERKNS8_10ConnectionERK12SNetworkHostEENS3_5list5INS3_5valueIPS7_EENS_3argILi1EEENSQ_ILi2EEENSQ_ILi3EEENSQ_ILi4EEEEEEEE6manageERKNS1_15function_bufferERSY_NS1_30functor_manager_operation_typeE
// MATCH 0x76add8 _ZN5boost6detail8function26void_function_obj_invoker4INS_3_bi6bind_tIvNS_4_mfi3mf4Iv18CConnectionManagerRKN9Transport5ErrorERKNS8_8ListenerERKNS8_10ConnectionERK12SNetworkHostEENS3_5list5INS3_5valueIPS7_EENS_3argILi1EEENSQ_ILi2EEENSQ_ILi3EEENSQ_ILi4EEEEEEEvSB_SE_SH_SK_E6invokeERNS1_15function_bufferESB_SE_SH_SK_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "connection_manager.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <boost/bind.hpp>
#include "assert_reporter.h"

#define SAFE_DELETE(p) \
  if (p) {             \
    delete p;          \
    p = NULL;          \
  }
#define SOURCE "Networking/Core/ConnectionManager/ConnectionManager.cpp"
#define ASSERT(condition, line, text) \
  if (!(condition)) _NKAssert(condition, text, SOURCE, __PRETTY_FUNCTION__, line)
#define CHECK_THREAD(line) ASSERT(CCore::IsThread(THREAD_NETWORK) || !running, line, "Unsafe access to network thread method")

enum THREAD_ID { THREAD_NETWORK = 5 };
class CCore {
public:
  static void SetThreadID(THREAD_ID id);            // 0x76ec9c
  static void ForgetThread();                       // 0x76ed34
  static bool IsThread(THREAD_ID id);               // 0x76ee1c
};
double GetTime();                                   // 0x77c5a0
void SetThreadName(const char *name);               // 0x77d370
std::string ResolveHost(const std::string &host);   // 0x7ae548, writes an IPv4 address as a name

CConnectionManager::CConnectionManager(CEventManager *events, CDebugStream *stream)
    : shared(NULL), locked(false), config(NULL), running(false), stop(false), receiveOnNetworkThread(true), asyncInterval(0.0125f),
      garbageInterval(1.0f), delegateInterval(0.0125f), interval274(1.0f), lateness(20), stream(stream) {
  if (events || _NKAssert(0, "Event manager not set", SOURCE, __PRETTY_FUNCTION__, 0x29)) config = new CNetworkConfig(events);
  tcp = new Transport::Context(&shared, Transport::kTCP);
  udp = new Transport::Context(&shared, Transport::kUDP);
}
CConnectionManager::~CConnectionManager() {
  SAFE_DELETE(udp);
  SAFE_DELETE(tcp);
  SAFE_DELETE(config);
}
void CConnectionManager::MarkAsGarbage(CConnection *connection, IConnectionDelegate *delegate) {
  connectionMutex.lock();
  if (!connection->garbage) {
    tConnectionHandle handle = connection->handle;
    if (std::find(garbage.begin(), garbage.end(), connection) == garbage.end()) {
      garbage.push_back(connection);
      connection->garbage = true;
      Log(handle, "Connection has been marked as garbage (session ID: %s)", connection->session.c_str());
      if (delegate) {
        delegate->RemoveQueues(handle);
        delegate->Closed(handle);
      }
    }
  }
  connectionMutex.unlock();
}
boost::mutex logMutex;
char logText[0x5000];
void CConnectionManager::Log(tConnectionHandle handle, const char *format, ...) {
  if (!format) return;
  va_list arguments;
  logMutex.lock();
  SNetworkHost host;
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(handle);
  if (connection) host = connection->host;
  connectionMutex.unlock();
  snprintf(logText, sizeof(logText), "(%lu : %s) ", handle, host.host.c_str());
  strncat(logText, format, sizeof(logText) - strlen(logText));
  va_start(arguments, format);
  NKAssertReporter::Instance()->Log(logText, arguments);
  va_end(arguments);
  logMutex.unlock();
}
void CConnectionManager::SetReceiveOnNetworkThread(bool receive) {
  receiveOnNetworkThread = receive;
}
void CConnectionManager::TrackDelegate(tConnectionHandle handle, IConnectionDelegate *delegate, eTracking tracking) {
  if (IsGarbage(handle)) return;
  if (tracking == kSending) {
    sendingMutex.lock();
    bool add = true;
    unsigned count = sending.size();
    for (unsigned i = 0; i < count && add; ++i) {
      STracked tracked = sending[i];
      add = tracked.delegate != delegate || tracked.handle != handle;
    }
    if (add) {
      STracked tracked = {kSending, NULL, 0, 1, handle, delegate, false};
      sending.push_back(tracked);
    }
    sendingMutex.unlock();
  } else if (tracking == kReceiving) {
    receivingMutex.lock();
    // Only the last one counts, the game doesn't stop at the first hit.
    bool add = true;
    for (std::vector<STracked>::iterator it = receiving.begin(); it != receiving.end(); ++it) {
      STracked tracked = *it;
      add = tracked.delegate != delegate || tracked.handle != handle;
    }
    if (add) {
      STracked tracked = {kReceiving, NULL, 0, 1, handle, delegate, false};
      receiving.push_back(tracked);
    }
    receivingMutex.unlock();
  }
}
void CConnectionManager::Connect(tConnectionHandle &handle, IConnectionDelegate *delegate, CConnection::eProtocol protocol,
                                 bool reliable, SNetworkHost host, const std::string &session) {
  host.host = ResolveHost(host.host);
  handle = GetTransport(reliable)->CreateHandle();
  delegate->SetManager(shared_from_this());
  CConnection *connection = new CConnection(false, reliable, protocol, session);
  connection->handle = handle;
  connection->host = host;
  connectionMutex.lock();
  pendingConnections.push(std::make_pair(connection, delegate));
  connectionMutex.unlock();
}
void CConnectionManager::TransportLost(const Transport::Connection &transport) {
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(transport.handle);
  if (connection && !connection->IsHungUp()) {
    if (connection->GetProtocol() != CConnection::kNKMulti2 || connection->shookHands) {
      for (std::vector<Transport::Connection>::iterator it = connection->transports.begin(); it != connection->transports.end();) {
        if (it->handle == transport.handle) {
          if (connection->IsReliable()) {
            udpGarbage.push_back(*it);
          } else {
            tcpGarbage.push_back(*it);
          }
          it = connection->transports.erase(it);
        } else {
          ++it;
        }
      }
      IConnectionDelegate *delegate = delegates.GetDelegate(transport.handle);
      if (delegate) delegate->Closed(transport.handle);
    } else {
      MarkAsGarbage(connection, NULL);
    }
  }
  connectionMutex.unlock();
}
void CConnectionManager::Disconnect(const std::string &session) {
  if (session.empty()) return;
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(session);
  if (connection && !connection->garbage && !connection->IsHungUp()) {
    IConnectionDelegate *delegate = delegates.GetDelegate(connection->handle);
    if (connection->GetProtocol() == CConnection::kNKMulti2 && connection->IsReliable() && !connection->transports.empty()) {
      connection->HangUp();
      TrackDelegate(connection->handle, delegate, kSending);
    } else {
      MarkAsGarbage(connection, delegate);
    }
  }
  connectionMutex.unlock();
}
void CConnectionManager::CloseListeners(IConnectionDelegate *delegate) {
  connectionMutex.lock();
  std::vector<CListener *> found;
  delegates.GetListeners(found, delegate);
  for (std::vector<CListener *>::iterator it = found.begin(); it != found.end(); ++it) {
    CListener *listener = *it;
    delegates.Remove(listener);
    if (listener->IsReliable()) {
      udpListenerGarbage.push_back(listener->transport);
    } else {
      tcpListenerGarbage.push_back(listener->transport);
    }
    delete *it;
  }
  found.clear();
  connectionMutex.unlock();
}
bool CConnectionManager::GetHost(SNetworkHost &host, tConnectionHandle handle) {
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(handle);
  if (connection) host = connection->host;
  connectionMutex.unlock();
  return connection != NULL;
}
void CConnectionManager::RemoveDelegate(IConnectionDelegate *delegate) {
  connectionMutex.lock();
  CloseListeners(delegate);
  std::vector<tConnectionHandle> handles;
  delegates.GetConnections(handles, delegate);
  std::vector<tConnectionHandle>::iterator it = handles.begin(), end = handles.end();
  for (; it != end; ++it) {
    tConnectionHandle &handle = *it;
    delegates.Remove(handle);
    CConnection *connection = connections.GetConnection(handle);
    if (connection && !connection->garbage) {
      connection->closeReason = CConnectionStats::kNoDelegate;
      MarkAsGarbage(connection, NULL);
    }
  }
  connectionMutex.unlock();

  receivingMutex.lock();
  for (std::vector<STracked>::iterator it = receiving.begin(); it != receiving.end();) {
    if (it->delegate == delegate) {
      it = receiving.erase(it);
    } else {
      ++it;
    }
  }
  receivingMutex.unlock();
  sendingMutex.lock();
  for (std::vector<STracked>::iterator it = sending.begin(); it != sending.end();) {
    if (it->delegate == delegate) {
      it = sending.erase(it);
    } else {
      ++it;
    }
  }
  sendingMutex.unlock();
}
bool CConnectionManager::FlushDelegateReceive(const tConnectionHandle handle, IConnectionDelegate *delegate) {
  connectionMutex.lock();
  CNetworkMessage message;
  bool received;
  do {
    received = delegate->queue.Receive(message, handle);
    if (received) {
      delegate->queue.PopReceiveQueue(handle);
      if (message.GetSize() == 0) {
        REPORT(0x284, "Received a zero-length message queued from connection %lu- message was dropped", handle);
        break;
      }
      CConnection *connection = connections.GetConnection(handle);
      if (!connection) {
        REPORT(0x291, "Error! Message received for connection %lu, which is no longer in the connection map (we need it in the map so we can check DC state!) - message was dropped", handle);
        break;
      }
      if (connection->garbage) {
        REPORT(0x299, "Error! Message received for garbage connection %lu - message was dropped", handle);
        break;
      }
      if (connection->IsHungUp()) {
        REPORT(0x2a1, "Error! Message received for connection that has started its hangup flow %lu - message was dropped", handle);
        break;
      }
      bool consumed = delegate->Received(handle, message);
      if (!consumed) {
        REPORT(0x2ac, "Error! Delegate of connection %lu didn't consume a message - message was dropped", handle);
        break;
      }
    }
  } while (received);
  connectionMutex.unlock();
  return !received;
}
void CConnectionManager::Untrack(tConnectionHandle handle) {
  sendingMutex.lock();
  for (std::vector<STracked>::iterator it = sending.begin(); it != sending.end();) {
    if (it->handle == handle) {
      it = sending.erase(it);
    } else {
      ++it;
    }
  }
  sendingMutex.unlock();
  receivingMutex.lock();
  for (std::vector<STracked>::iterator it = receiving.begin(); it != receiving.end();) {
    if (it->handle == handle) {
      it = receiving.erase(it);
    } else {
      ++it;
    }
  }
  receivingMutex.unlock();
}
void CConnectionManager::FlushReceiving() {
  connectionMutex.lock();
  receivingMutex.lock();
  for (std::vector<STracked>::iterator it = receiving.begin(); it != receiving.end();) {
    bool done = IsGarbage(it->handle);
    if (!done) {
      CConnection *connection = connections.GetConnection(it->handle);
      done = connection && connection->IsReliable() && connection->IsHungUp();
      if (!done) done = it->tracking == kReceiving && FlushDelegateReceive(it->handle, it->delegate);
    }
    if (done) {
      it = receiving.erase(it);
    } else {
      ++it;
    }
  }
  receivingMutex.unlock();
  connectionMutex.unlock();
}
void CConnectionManager::Lock() {
  if (locked) return;
  mutex.lock();
  locked = true;
}
void CConnectionManager::Unlock() {
  if (!locked) return;
  mutex.unlock();
  locked = false;
}
void CConnectionManager::StartNetworkThread() {
  if (!running) {
    running = true;
    thread = boost::thread(&CConnectionManager::NetworkThread, this);
  } else {
    _NKAssert(0, "Tried to make another network thread", SOURCE, __PRETTY_FUNCTION__, 0x422);
  }
}
void CConnectionManager::NetworkThread() {
  std::shared_ptr<CConnectionManager> self;         // so that it lives as long as the thread
  if (running) {
    SetThreadName("Network Transport");
    CCore::SetThreadID(THREAD_NETWORK);
    self = shared_from_this();
  }
  garbageTimer = tcp->StartTimer(garbageInterval, boost::bind(&CConnectionManager::_NetworkThread_CleanGarbage, this));
  delegateTimer = tcp->StartTimer(delegateInterval, boost::bind(&CConnectionManager::_NetworkThread_UpdateDelegates, this));
  asyncTimer = tcp->StartTimer(asyncInterval, boost::bind(&CConnectionManager::_NetworkThread_RunAsyncOps, this));
  tcp->Run();
  if (running) running = false;
  CCore::ForgetThread();
}
void CConnectionManager::StopNetworkThread() {
  if (CCore::IsThread(THREAD_NETWORK)) return;
  connectionMutex.lock();
  for (CConnectionMap::tMap::iterator it = connections.connections.begin(); it != connections.connections.end(); ++it) {
    if (it->second->GetProtocol() == CConnection::kNKMulti2 || !it->second->IsServer()) Disconnect(it->second->session);
  }
  connectionMutex.unlock();
  stop = true;
  if (thread.joinable()) thread.join();
}
void CConnectionManager::_NetworkThread_CleanGarbage() {
  CHECK_THREAD(0x5ff);
  connectionMutex.lock();
  for (Transport::Connection connection : tcpGarbage) tcp->DeleteConnection(connection);
  tcpGarbage.clear();
  for (Transport::Listener listener : tcpListenerGarbage) tcp->DeleteListener(listener);
  tcpListenerGarbage.clear();
  for (Transport::Connection connection : udpGarbage) udp->DeleteConnection(connection);
  udpGarbage.clear();
  for (Transport::Listener listener : udpListenerGarbage) udp->DeleteListener(listener);
  udpListenerGarbage.clear();
  for (std::list<CConnection *>::iterator it = garbage.begin(); it != garbage.end();) {
    CConnection *connection = *it;
    tConnectionHandle handle = connection->handle;
    for (Transport::Connection &transport : connection->transports) GetTransport(connection->IsReliable())->DeleteConnection(transport);
    connection->transports.clear();
    Untrack(handle);
    delegates.Remove(handle);
    connections.RemoveConnection(*it);
    stats.Add((CConnectionStats::eReason)(*it)->closeReason);
    SAFE_DELETE(*it);
    it = garbage.erase(it);
  }
  connectionMutex.unlock();
  if (stop) {
    tcp->StopTimer(garbageTimer);
    tcp->StopTimer(delegateTimer);
    tcp->StopTimer(asyncTimer);
    tcp->Stop();
    udp->Stop();
  }
}
void CConnectionManager::_NetworkThread_UpdateDelegates() {
  CHECK_THREAD(0x675);
  _NetworkThread_UpdateTrackedSendingDelegates();
  if (receiveOnNetworkThread) FlushReceiving();
}
void CConnectionManager::_NetworkThread_RunAsyncOps() {
  CHECK_THREAD(0x681);
  mutex.lock();
  connectionMutex.lock();
  static double last = GetTime();
  double now = GetTime();
  lateness.Add(now - last - asyncInterval);
  last = now;
  connectionMutex.unlock();
  _NetworkThread_ProcessPendingConnections();
  _NetworkThread_ProcessPendingListeners();
  connectionMutex.lock();
  for (std::vector<STask>::iterator it = tasks.begin(); it != tasks.end();) {
    it->remaining -= asyncInterval;
    if (it->remaining <= 0) {
      it->callback();
      it->remaining = it->interval;
      if (!it->repeat) {
        it = tasks.erase(it);
        continue;
      }
    }
    ++it;
  }
  mutex.unlock();
  connectionMutex.unlock();
}
void CConnectionManager::_NetworkThread_UpdateTrackedSendingDelegates() {
  CHECK_THREAD(0x4f9);
  connectionMutex.lock();
  sendingMutex.lock();
  if (sending.empty()) {
    sendingMutex.unlock();
    connectionMutex.unlock();
    return;
  }
  for (std::vector<STracked>::iterator it = sending.begin(); it != sending.end();) {
    if (!it->connection) it->connection = connections.GetConnection(it->handle);
    if (!it->connection || it->connection->garbage || it->connection->transports.empty()) {
      it = sending.erase(it);
      continue;
    }
    if (it->writing) {
      ++it;
      continue;
    }
    bool drop = false, done = false;
    if (it->tries > config->GetMaxTries()) {
      it->connection->closeReason = CConnectionStats::kNoAnswer;
      drop = true;
    } else if (it->wait <= 1) {
      ++it->tries;
      it->wait = it->tries;
      bool sent = it->delegate->queue.FlushSendQueueToConnection(it->connection);
      if (it->connection->GetProtocol() == CConnection::kNKMulti2 && it->connection->IsReliable()) it->connection->Update(delegateInterval);
      Transport::tSendBuffer &packets = it->connection->packets;
      if (packets.GetLength() > 0) {
        Transport::Connection &transport = it->connection->transports.back();
        if (it->connection->handle == transport.handle) {
          GetTransport(it->connection->IsReliable())->Write(transport, packets, boost::bind(&CConnectionManager::_NetworkThread_WriteCB, this, _1, _2, _3));
          it->writing = true;
        } else {
          REPORT(0x5a6, "## Connection Manager - ERROR! The last transport connection is not the current one");
          done = true;
        }
      } else if (!it->connection->IsReliable()) {
        done = true;
      } else if (it->connection->HasOutgoing()) {
        it->tries = 0;
        it->wait = 1;
      } else if (sent) {
        done = true;
      }
      if (!done && it->tries >= 2) it->connection->IsReliable();
      if (it->connection->GetProtocol() == CConnection::kNKMulti2) {
        switch (it->connection->GetState()) {
          case CConnection::kHungUp:
            drop = true;
            break;
          case CConnection::kHungUpSaturated:
            it->connection->closeReason = CConnectionStats::kNoAnswer;
            drop = true;
            break;
          default:
            break;
        }
      }
    } else {
      ++it;
      continue;
    }
    if (drop) {
      sendingMutex.unlock();
      MarkAsGarbage(it->connection, it->delegate);
      sendingMutex.lock();
      done = true;
    }
    if (done) {
      it = sending.erase(it);
    } else {
      ++it;
    }
  }
  sendingMutex.unlock();
  connectionMutex.unlock();
}
void CConnectionManager::_NetworkThread_WriteCB(const Transport::Error &error, const Transport::Connection &transport, uint32_t size) {
  CHECK_THREAD(0x7bb);
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(transport.handle);
  if (!connection) {
    Log(transport.handle, "Received write callback on null connection");
    connectionMutex.unlock();
    return;
  }
  if (connection->garbage) {
    Log(transport.handle, "Received write callback on garbage connection");
    connectionMutex.unlock();
    return;
  }
  IConnectionDelegate *delegate = delegates.GetDelegate(transport.handle);
  if (error.failed) {
    REPORT(0x7e6, "ERROR: Write error on connection %lu: %s", transport.handle, error.message.c_str());
    if (connection->IsReliable()) connection->packets.Clear();
    TransportLost(transport);
  } else {
    Transport::tSendBuffer &packets = connection->packets;
    size_t left = size;
    bool more = true;
    while (more) {
      std::vector<unsigned char> packet;
      if (packets.ReadChecked(packet).state == kReadAll && packet.size() <= left) {
        packets.Discard(1);
        left -= packet.size();
      } else {
        packets.Rewind();
        more = false;
      }
    }
    packets.GetLength();
  }
  for (std::vector<STracked>::iterator it = sending.begin(); it != sending.end(); ++it) {
    if (it->delegate == delegate && it->handle == transport.handle) {
      it->writing = false;
      it->tries = 0;
      break;
    }
  }
  if (connection->GetState() == CConnection::kWaitSendHangupAck) MarkAsGarbage(connection, delegate);
  connectionMutex.unlock();
}
void CConnectionManager::_NetworkThread_ProcessPendingConnections() {
  CHECK_THREAD(0x94e);
  connectionMutex.lock();
  while (!pendingConnections.empty()) {
    CConnection *connection = pendingConnections.front().first;
    IConnectionDelegate *delegate = pendingConnections.front().second;
    if (connection) {
      tConnectionHandle handle = connection->handle;
      GetTransport(connection->IsReliable())->Connect(handle, connection->host, boost::bind(&CConnectionManager::_NetworkThread_ConnectCB, this, _1, _2));
      AddConnection(connection);
      SetDelegate(delegate, handle);
    } else {
      _NKAssert(0, "Error - invalid connection in pending connections list", SOURCE, __PRETTY_FUNCTION__, 0x968);
    }
    pendingConnections.pop();
  }
  connectionMutex.unlock();
}
void CConnectionManager::_NetworkThread_ProcessPendingListeners() {
  CHECK_THREAD(0x91c);
  connectionMutex.lock();
  while (!pendingListeners.empty()) {
    CListener *listener = pendingListeners.front().first;
    IConnectionDelegate *delegate = pendingListeners.front().second;
    tConnectionHandle handle = GetTransport(listener->IsReliable())->Listen(
        listener->GetHost(), boost::bind(&CConnectionManager::_NetworkThread_ListenCB, this, _1, _2),
        boost::bind(&CConnectionManager::_NetworkThread_AcceptCB, this, _1, _2, _3, _4));
    listener->handle = handle;
    CListener *replaced = NULL;
    listeners.Add(replaced, listener);
    delegates.SetDelegate(delegate, listener);
    if (replaced) {
      REPORT(0x93f, "ERROR: Listener ID clash (handle %lu already in map)", handle);
      SAFE_DELETE(replaced);
    }
    pendingListeners.pop();
  }
  connectionMutex.unlock();
}
void CConnectionManager::_NetworkThread_ConnectCB(const Transport::Error &error, const Transport::Connection &transport) {
  CHECK_THREAD(0x6d4);
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(transport.handle);
  if (connection && !connection->garbage) {
    IConnectionDelegate *delegate = delegates.GetDelegate(transport.handle);
    if (error.failed) {
      REPORT(0x715, "Error establishing connection: %s", error.message.c_str());
      connection->closeReason = CConnectionStats::kConnectFailed;
      if (connection->reconnected) {
        if (delegate) delegate->Failed(transport.handle);
        connection->reconnected = false;
      } else {
        if (delegate) {
          delegate->RemoveQueues(transport.handle);
          delegate->Failed(transport.handle);
        }
        MarkAsGarbage(connection, NULL);
      }
    } else {
      connection->transports.push_back(transport);
      if (connection->GetProtocol() != CConnection::kNKMulti2) {
        if (delegate) {
          delegate->AddQueues(transport.handle);
          delegate->Opened(transport.handle);
          tcp->Read(transport, connection->received, boost::bind(&CConnectionManager::_NetworkThread_ReadCB, this, _1, _2));
        } else {
          connection->closeReason = CConnectionStats::kConnectFailed;
          MarkAsGarbage(connection, NULL);
        }
      } else {
        if (connection->reconnected) connection->SendReconnectHandshake();
        GetTransport(connection->IsReliable())->Read(transport, connection->received, boost::bind(&CConnectionManager::_NetworkThread_ReadCB, this, _1, _2));
        TrackDelegate(connection->handle, delegate, kSending);
      }
    }
  }
  connectionMutex.unlock();
}
void CConnectionManager::_NetworkThread_ReadCB(const Transport::Error &error, const Transport::Connection &transport) {
  CHECK_THREAD(0x840);
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(transport.handle);
  IConnectionDelegate *delegate = delegates.GetDelegate(transport.handle);
  if (!connection) {
    REPORT(0x862, "ERROR: CONNECTION WAS NULL IN READ CALLBACK - error: %s", error.message.c_str());
  } else if (error.failed) {
    if (!connection->garbage) {
      REPORT(0x874, "Error in read callback: %s", error.message.c_str());
      connection->closeReason = CConnectionStats::kReadError;
      TransportLost(transport);
    }
  } else if (!connection->garbage) {
    if (delegate) {
      tConnectionHandle handle = connection->handle;
      CConnection::eState before = connection->GetState();
      CConnection::eReceiveResult result = connection->Receive(delegate->queue);
      if (connection->GetProtocol() == CConnection::kNKMulti2) {
        switch (connection->GetState()) {
          case CConnection::kActive:
            if (before != CConnection::kActive) {
              if (connection->reconnected) {
                connection->reconnected = false;
                delegate->Reconnected(handle, connection->session);
              } else {
                bool server = connection->IsServer();
                delegate->AddQueues(handle);
                if (server) {
                  delegate->Accepted(handle);
                } else {
                  delegate->Opened(handle);
                }
              }
            }
            break;
          case CConnection::kWaitAdopt: {
            CConnection *previous = connections.GetPrevious(connection);
            if (previous) {
              connection->Adopt(previous);
              IConnectionDelegate *old = delegates.GetDelegate(connection->adopted);
              if (old) {
                delegates.Remove(handle);
                bool replaced = false;
                delegates.SetDelegate(replaced, old, handle);
                old->AdoptQueues(connection->adopted, connection->handle);
                Untrack(connection->adopted);
                MarkAsGarbage(previous, old);
                delegate = old;
              } else {
                REPORT(0x8da, "## Connection Manager - ERROR! Reconnected, but previous connection has no delegate. Making connection %lugarbage.", handle);
                MarkAsGarbage(connection, NULL);
                MarkAsGarbage(previous, NULL);
              }
            } else {
              connection->closeReason = CConnectionStats::kNoDelegate;
              MarkAsGarbage(connection, NULL);
            }
            break;
          }
          case CConnection::kHungUp:
          case CConnection::kHungUpSaturated:
            MarkAsGarbage(connection, delegate);
            break;
          default:
            break;
        }
      }
      if (!connection->garbage) {
        if (result == CConnection::kReceivedBoth) {
          TrackDelegate(handle, delegate, kReceiving);
          TrackDelegate(handle, delegate, kSending);
        } else if (result == CConnection::kMustAnswer) {
          TrackDelegate(handle, delegate, kSending);
        } else if (result == CConnection::kReceivedMessage) {
          TrackDelegate(handle, delegate, kReceiving);
        }
      }
    } else {
      connection->closeReason = CConnectionStats::kNoDelegate;
      MarkAsGarbage(connection, NULL);
    }
  }
  connectionMutex.unlock();
}
void CConnectionManager::_NetworkThread_ListenCB(const Transport::Error &error, const Transport::Listener &transport) {
  CHECK_THREAD(0x744);
  if (error.failed) {
    REPORT(0x749, "Listener error (%lu): %s", transport.handle, error.message.c_str());
    return;
  }
  CListener *listener = listeners.Get(transport.handle);
  if (listener) {
    listener->transport = transport;
  } else {
    REPORT(0x75c, "ERROR! Got ListenCB for invalid listener %lu", transport.handle);
  }
}
void CConnectionManager::_NetworkThread_AcceptCB(const Transport::Error &error, const Transport::Listener &port,
                                                 const Transport::Connection &transport, const SNetworkHost &host) {
  CHECK_THREAD(0x765);
  if (error.failed) {
    REPORT(0x769, "Error accepting connection: %s", error.message.c_str());
    return;
  }
  CListener *listener = listeners.Get(port.handle);
  bool reliable = true;
  CConnection::eProtocol protocol = CConnection::kNKMulti2;
  if (listener) {
    reliable = listener->IsReliable();
    protocol = listener->GetProtocol();
  }
  CConnection *connection = new CConnection(true, reliable, protocol, "");
  IConnectionDelegate *delegate = delegates.GetDelegate(listener);
  connection->handle = transport.handle;
  connection->host = host;
  connection->transports.push_back(transport);
  if (listener && delegate) {
    tConnectionHandle handle = connection->handle;
    AddConnection(connection);
    SetDelegate(delegate, handle);
    GetTransport(connection->IsReliable())->Read(transport, connection->received, boost::bind(&CConnectionManager::_NetworkThread_ReadCB, this, _1, _2));
    if (protocol != CConnection::kNKMulti2) {
      delegate->AddQueues(handle);
      delegate->Accepted(handle);
      TrackDelegate(connection->handle, delegate, kReceiving);
      TrackDelegate(connection->handle, delegate, kSending);
    }
  } else {
    REPORT(0x7b0, "## Connection Manager - Accepted connection %lu, but no delegate is mapped to listener", connection->handle);
    connection->closeReason = CConnectionStats::kNoListener;
    MarkAsGarbage(connection, NULL);
  }
}
void CConnectionManager::SetCloseReason(tConnectionHandle handle, CConnectionStats::eReason reason) {
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(handle);
  if (connection) connection->closeReason = reason;
  connectionMutex.unlock();
}
CConnectionStats::eReason CConnectionManager::GetCloseReason(tConnectionHandle handle) {
  connectionMutex.lock();
  CConnection *connection = connections.GetConnection(handle);
  CConnectionStats::eReason reason = connection ? (CConnectionStats::eReason)connection->closeReason : CConnectionStats::kClosed;
  connectionMutex.unlock();
  return reason;
}
