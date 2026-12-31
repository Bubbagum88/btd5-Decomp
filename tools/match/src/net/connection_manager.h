// The newer connection code. Class and the names of its functions are in the binary where the comment says so.
#pragma once
#include <atomic>
#include <list>
#include <memory>
#include <queue>
#include <vector>
#include <boost/function.hpp>
#include <boost/thread.hpp>
#include "average.h"
#include "connection_delegate.h"
#include "connection_map.h"
#include "connection_stats.h"
#include "delegate_map.h"
#include "listener.h"
#include "transport.h"

class CDebugStream;
class CEventManager;
// The settings that the server can change (0x81b768). Class name ours.
class CNetworkConfig {
public:
  CNetworkConfig(CEventManager *events);            // 0x81b768
  virtual ~CNetworkConfig();
  unsigned GetMaxTries() const;                     // 0x81c668, sends without an answer before the connection is dropped

  char unknown8[0x50];                              // +0x8
};

class CConnectionManager : public std::enable_shared_from_this<CConnectionManager> {
public:
  // A connection has something to send (0) or to read (1).
  enum eTracking { kSending = 0, kReceiving = 1 };

  CConnectionManager(CEventManager *events, CDebugStream *stream);  // 0x764ff0, named in the binary
  ~CConnectionManager();                            // 0x76572c
  void MarkAsGarbage(CConnection *connection, IConnectionDelegate *delegate);  // 0x765a38
  void Log(tConnectionHandle handle, const char *format, ...);  // 0x765b48
  void SetReceiveOnNetworkThread(bool receive);     // 0x765d30
  void TrackDelegate(tConnectionHandle handle, IConnectionDelegate *delegate, eTracking tracking);  // 0x765d38
  // `session` is the one to come back to.
  void Connect(tConnectionHandle &handle, IConnectionDelegate *delegate, CConnection::eProtocol protocol, bool reliable,
               SNetworkHost host, const std::string &session);  // 0x7660a0
  void TransportLost(const Transport::Connection &transport);  // 0x76627c
  // The same address as TransportLost in the binary. Its callers pass a second value that it doesn't read.
  void Disconnect(const tConnectionHandle &handle, bool unknown);  // 0x76627c
  void Disconnect(const std::string &session);      // 0x76655c
  void CloseListeners(IConnectionDelegate *delegate);  // 0x766674
  bool GetHost(SNetworkHost &host, tConnectionHandle handle);  // 0x766958
  void RemoveDelegate(IConnectionDelegate *delegate);  // 0x7669d4
  // True once nothing is left to read. Named in the binary.
  bool FlushDelegateReceive(const tConnectionHandle handle, IConnectionDelegate *delegate);  // 0x766bbc
  void Untrack(tConnectionHandle handle);           // 0x766dd8
  void FlushReceiving();                            // 0x766ec8
  void Lock();                                      // 0x76701c, holds the network thread
  void Unlock();                                    // 0x7670ec
  void StartNetworkThread();                        // 0x767124, named in the binary
  void NetworkThread();                             // 0x767218
  void StopNetworkThread();                         // 0x7675a0
  void SetCloseReason(tConnectionHandle handle, CConnectionStats::eReason reason);  // 0x769bd0
  CConnectionStats::eReason GetCloseReason(tConnectionHandle handle);  // 0x769c24

private:
  struct STracked {
    eTracking tracking;                             // +0x0
    CConnection *connection;                        // +0x8, looked up when it is first needed
    unsigned tries, wait;                           // +0x10, sends since the last answer
    tConnectionHandle handle;                       // +0x18
    IConnectionDelegate *delegate;                  // +0x20
    bool writing;                                   // +0x28, the transport has not called back yet
    bool unknown29[7];                              // zeroed with the rest
  };
  struct STask {
    bool repeat;                                    // +0x0
    float interval;                                 // +0x4
    double remaining;                               // +0x8
    boost::function<void()> callback;               // +0x10
  };

  // All of these are named in the binary.
  void _NetworkThread_CleanGarbage();               // 0x767778
  void _NetworkThread_UpdateDelegates();            // 0x767a80
  void _NetworkThread_RunAsyncOps();                // 0x767b08
  void _NetworkThread_UpdateTrackedSendingDelegates();  // 0x767d68
  void _NetworkThread_WriteCB(const Transport::Error &error, const Transport::Connection &transport, uint32_t size);  // 0x768194
  void _NetworkThread_ProcessPendingConnections();  // 0x768608
  void _NetworkThread_ProcessPendingListeners();    // 0x76888c
  void _NetworkThread_ConnectCB(const Transport::Error &error, const Transport::Connection &transport);  // 0x768ca0
  void _NetworkThread_ReadCB(const Transport::Error &error, const Transport::Connection &transport);  // 0x769068
  void _NetworkThread_ListenCB(const Transport::Error &error, const Transport::Listener &transport);  // 0x769468
  void _NetworkThread_AcceptCB(const Transport::Error &error, const Transport::Listener &listener,
                               const Transport::Connection &transport, const SNetworkHost &host);  // 0x769578

  bool IsGarbage(tConnectionHandle handle) {
    bool found = false;
    connectionMutex.lock();
    for (std::list<CConnection *>::iterator it = garbage.begin(); it != garbage.end() && !found; ++it) {
      if ((*it)->handle == handle) found = true;
    }
    connectionMutex.unlock();
    return found;
  }
  CConnection *AddConnection(CConnection *connection) {
    CConnection *existing;
    connectionMutex.lock();
    connections.AddConnection(existing, connection);
    connectionMutex.unlock();
    return existing;
  }
  void SetDelegate(IConnectionDelegate *delegate, tConnectionHandle handle) {
    bool replaced;
    connectionMutex.lock();
    delegates.SetDelegate(replaced, delegate, handle);
    connectionMutex.unlock();
    if (replaced) {
      TrackDelegate(handle, delegate, kReceiving);
      TrackDelegate(handle, delegate, kSending);
    }
  }
  Transport::Context *GetTransport(bool reliable) { return reliable ? udp : tcp; }

  Transport::Shared *shared;                        // +0x10
  Transport::Context *udp, *tcp;                    // +0x18
  bool locked;                                      // +0x28
  CNetworkConfig *config;                           // +0x30
  std::atomic<bool> running, stop;                  // +0x38
  boost::thread thread;                             // +0x40
  boost::recursive_mutex connectionMutex, sendingMutex, receivingMutex;  // +0x50
  CConnectionMap connections;                       // +0xc8
  std::queue<std::pair<CConnection *, IConnectionDelegate *> > pendingConnections;  // +0xe0
  std::list<CConnection *> garbage;                 // +0x110
  std::vector<Transport::Connection> tcpGarbage, udpGarbage;  // +0x128
  std::vector<Transport::Listener> tcpListenerGarbage, udpListenerGarbage;  // +0x158
  CListenerList listeners;                          // +0x188
  std::queue<std::pair<CListener *, IConnectionDelegate *> > pendingListeners;  // +0x1a0
  CDelegateMap delegates;                           // +0x1d0
  bool receiveOnNetworkThread;                      // +0x230
  std::vector<STracked> sending, receiving;         // +0x238
  float asyncInterval, garbageInterval, delegateInterval, interval274;  // +0x268
  std::vector<STask> tasks;                         // +0x278
  Transport::Timer garbageTimer, delegateTimer, asyncTimer, timer2c0;  // +0x290
  boost::mutex mutex;                               // +0x2d0, held while the network thread works
  CConnectionStats stats;                           // +0x2f8
  CMovingAverage lateness;                          // +0x318, of the async timer
  CDebugStream *stream;                             // +0x348
};
