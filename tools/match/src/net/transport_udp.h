// UDP through Boost.Asio. The names of the class, SConnectionData, SListenerData and of the functions with a report are in the binary,
// the rest is ours.
#pragma once
#include <map>
#include <vector>
#include <boost/asio.hpp>
#include <boost/bind.hpp>
#include "transport_shared.h"

namespace Transport {
namespace Method {

typedef boost::asio::ip::udp udp;

class UDP_BoostAsio : public Interface {
public:
  UDP_BoostAsio(Shared **shared);                   // 0x870dc8
  virtual ~UDP_BoostAsio();
  virtual tConnectionHandle CreateHandle();
  virtual void Connect(tConnectionHandle handle, const SNetworkHost &host, tConnectCallback callback);
  virtual void DeleteConnection(const Connection &connection);
  virtual tConnectionHandle Listen(const SNetworkHost &host, tListenCallback listened, tAcceptCallback accepted);
  virtual void DeleteListener(const Listener &listener);
  virtual void Read(const Connection &connection, tPacketReceiveBuffer &buffer, tReadCallback callback);
  virtual void Write(const Connection &connection, tSendBuffer &packets, tWriteCallback callback);
  virtual Timer StartTimer(double seconds, const tTimerCallback &callback);
  virtual void StopTimer(Timer &timer);
  virtual bool IsRunning(const Timer &timer);
  virtual void Run();
  virtual void Stop();
  virtual std::string GetStats(const Connection &connection);
  virtual std::string GetStats(const Listener &listener);

  struct SResolveData {
    SResolveData() : references(0), resolver(NULL), query(NULL) { magic = kMagic; }
    void AddReference() { ++references; }
    void Release() {                                // 0x86fc24
      if (--references == 0) {
        delete resolver;
        delete query;
        delete this;
      }
    }

    uint32_t magic;                                 // +0x0
    size_t references;                              // +0x8
    SNetworkHost host;                              // +0x10
    udp::resolver *resolver;                        // +0x48
    udp::resolver::query *query;                    // +0x50
  };
  struct SListenerData;
  // A connection that we opened has its own socket.
  struct SOutgoing {
    SOutgoing() {}

    tConnectCallback connected;                     // +0x0
    udp::socket *socket;                            // +0x20
    udp::endpoint sender;                           // +0x28
    uint8_t received[1024];                         // +0x44
  };
  // One that came in shares the socket of the listener.
  struct SIncoming {
    SListenerData *listener;                        // +0x0
  };
  struct SConnectionData {
    SConnectionData() : references(0), handle(0), buffer(NULL), connections(NULL), checks(2), isOutgoing(false), outgoing(NULL) { magic = kMagic; }
    void AddReference() { ++references; }

    uint32_t magic;                                 // +0x0
    size_t references;                              // +0x8
    tConnectionHandle handle;                       // +0x10
    tReadCallback read;                             // +0x18
    udp::endpoint endpoint;                         // +0x38, the other side
    tPacketReceiveBuffer *buffer;                   // +0x58
    std::vector<SConnectionData *> *connections;    // +0x60, the list that it is in
    int checks;                                     // +0x68, so many checks without data until it times out
    bool isOutgoing;                                // +0x6c
    union {                                         // +0x70
      SOutgoing *outgoing;
      SIncoming *incoming;
    };
  };
  struct SListenerData {
    SListenerData() : references(0), socket(NULL) { magic = kMagic; }
    void AddReference() { ++references; }

    uint32_t magic;                                 // +0x0
    size_t references;                              // +0x8
    tConnectionHandle handle;                       // +0x10
    tAcceptCallback accepted;                       // +0x18
    uint8_t received[1024];                         // +0x38
    udp::socket *socket;                            // +0x438
    udp::endpoint sender;                           // +0x440
    std::map<udp::endpoint, SConnectionData *> connections;  // +0x460
  };
  struct SWriteData {
    SWriteData() : references(0) { magic = kMagic; }
    void AddReference() { ++references; }
    void Release() {
      if (--references == 0) {
        magic = 0;
        delete this;
      }
    }

    uint32_t magic;                                 // +0x0
    size_t references;                              // +0x8
    tWriteCallback written;                         // +0x10
    std::vector<unsigned char> packet;              // +0x30
  };
  struct STimerData {
    STimerData() : references(0) { magic = kMagic; }
    void AddReference() { ++references; }
    void Release() {
      if (--references == 0) {
        magic = 0;
        delete timer;
        timer = NULL;
        delete this;
      }
    }

    uint32_t magic;                                 // +0x0
    size_t references;                              // +0x8
    bool running;                                   // +0x10
    tConnectionHandle handle;                       // +0x18
    tTimerCallback callback;                        // +0x20
    double seconds;                                 // +0x40
    boost::asio::deadline_timer *timer;             // +0x48
  };

private:
  void _Connect_ReceiveFrom(SConnectionData *data, const boost::system::error_code &error, size_t size);  // 0x86eff4
  void _Connect_Resolve(SResolveData *resolve, tConnectCallback callback, tConnectionHandle handle,
                        const boost::system::error_code &error, udp::resolver::iterator it);  // 0x86f6ac
  void _Listen_ReceiveFrom(SListenerData *data, const boost::system::error_code &error, size_t size);  // 0x86fd38
  void _Listen_Resolve(SResolveData *resolve, tListenCallback listened, tAcceptCallback accepted, tConnectionHandle handle,
                       const boost::system::error_code &error, udp::resolver::iterator it);  // 0x8706bc
  void _Write_SendTo(const Connection &connection, SWriteData *data, const boost::system::error_code &error, size_t size);  // 0x870a44
  void _Timer(STimerData *data);                    // 0x870c6c
  void _CheckConnections(const boost::system::error_code &error, int milliseconds);  // 0x870f64
  tConnectionHandle CreateListenerHandle();         // 0x8714f8
  tConnectionHandle CreateTimerHandle();            // 0x8715dc

  Shared **shared;                                  // +0x8
  boost::mutex mutex;                               // +0x10
  boost::asio::deadline_timer *timer;               // +0x38, for the check of the connections
  std::vector<SConnectionData *> connections;       // +0x40
};

}
}
