// The sockets of a co-op game on Boost.Asio. Class names and some signatures are in the binary, member names are ours.
#pragma once
#include <boost/asio.hpp>
#include <boost/thread.hpp>
#include <list>
#include <map>
#include <vector>
#include "legacy_connection.h"

typedef CLegacyNetConnectionManager tNetMgr;
enum eRealtimeProtocol { kLegacyProtocol, kMultiProtocol, kNoProtocol };

class CNetMgrImpl {
public:
  class CConnection {
  public:
    CConnection(eRealtimeProtocol protocol);        // 0x7c2c40
    ~CConnection();                                 // 0x7c1cf8
    void Close();                                   // 0x7c1a00
    void SetStatus(tNetMgr::eConnectionStatus status, std::string reason);  // 0x7c0520
    tNetMgr::eConnectionStatus GetStatus();         // 0x7c05ac
    void Start(unsigned attempt);                   // 0x7c0610
    void Run(tConnectionHandle handle, unsigned attempt);  // 0x7c2ef0, the thread that connects
    void Connect(tConnectionHandle handle, const boost::asio::ip::tcp::endpoint &endpoint, boost::system::error_code &error);  // 0x7c4ce8
    bool SendData(std::vector<unsigned char> &data);  // 0x7c4430
    bool Queue(const CNetworkMessage &message);     // the names of these two are lost, both are inlined
    uint32_t Receive();                             // 0x7c1e88
    unsigned SendWaiting(const float &dt);          // 0x7c27a4

    SNetworkHost host;                              // +0x0
    boost::asio::ip::tcp::socket *socket;           // +0x38
    tConnectionHandle handle;                       // +0x40
    tNetMgr::IConnectionDelegate *delegate;         // +0x48
    tNetMgr::eConnectionType type;                          // +0x50
    unsigned char buffer[0xa000];                   // +0x54
    size_t buffered;                                // +0xa058
    boost::thread thread;                           // +0xa060
    boost::mutex statusMutex;                       // +0xa070
    boost::mutex interruptMutex;                    // +0xa098
    boost::mutex delegateMutex;                     // +0xa0c0
    bool interrupted;                               // +0xa0e8
    struct SStatus { tNetMgr::eConnectionStatus value; int unknown4; } status;  // +0xa0ec
    eRealtimeProtocol protocol;                     // +0xa0f4
    std::list<std::vector<unsigned char> > waiting; // +0xa0f8
    unsigned failures, maxFailures;                 // +0xa110
    double timer;                                   // +0xa118
    float retryTime, firstRetryTime, retryFactor;   // +0xa120
    std::string reason;                             // +0xa130
  };
  class CListener {
  public:
    void Close();                                   // 0x7c13a4
    bool Accept();                                  // 0x7c1430

    eRealtimeProtocol protocol;                     // +0x0
    boost::asio::ip::tcp::acceptor *acceptor;       // +0x8
    tNetMgr::IConnectionDelegate *delegate;         // +0x10
    boost::asio::ip::tcp::socket *socket;           // +0x18
    bool closed;                                    // +0x20
    int port;                                       // +0x24
  };
  CNetMgrImpl();                                    // 0x7bf360
  ~CNetMgrImpl();                                   // 0x7bf458
  void Update(const float &dt);                     // 0x7c0f80
  tConnectionHandle Connect(const eRealtimeProtocol protocol, SNetworkHost host, tNetMgr::IConnectionDelegate *delegate);  // 0x7bf7e0
  void SetConnectionDelegate(tConnectionHandle handle, tNetMgr::IConnectionDelegate *delegate);  // 0x7c0d48
  bool Send(tNetMgr::IConnectionDelegate *delegate, tConnectionHandle handle, const CNetworkMessage &message);  // 0x7c0c34
  void Disconnect(tConnectionHandle handle);        // 0x7c06cc
  SNetworkHost GetHost(tConnectionHandle handle);   // 0x7c0e58
  void GetCloseReason(std::string &reason, tConnectionHandle handle);  // 0x7c0f04
  static bool IsAddress(const std::string &host);   // 0x7c01e4
  bool Listen(const eRealtimeProtocol protocol, unsigned short port, tNetMgr::IConnectionDelegate *delegate);
  CConnection *AddConnection(const eRealtimeProtocol protocol, SNetworkHost host, tNetMgr::eConnectionType type,
                             tNetMgr::IConnectionDelegate *delegate, boost::asio::ip::tcp::socket *socket);  // 0x7c0258
  void CloseConnections();                          // 0x7bf584
  void CloseAcceptors();                            // 0x7bf63c
  CConnection *Find(tConnectionHandle handle) {
    std::map<tConnectionHandle, CConnection *>::iterator it = connections.find(handle);
    return it != connections.end() ? it->second : NULL;
  }
  void RemoveDelegate(tNetMgr::IConnectionDelegate *delegate);  // 0x7c29ac

  std::map<tConnectionHandle, CConnection *> connections;  // +0x0
  std::map<unsigned short, boost::asio::ip::tcp::acceptor *> acceptors;  // +0x18
  std::vector<CListener *> listeners;               // +0x30
  boost::asio::io_service service;                  // +0x48
  unsigned long unknown58;
  unsigned long elapsed, lastUpdate;                        // +0x60, in ms
  unsigned long accepted, sent, received;           // +0x70
  int attempts;                                     // +0x88
};
