// TCP through Boost.Asio. The class name is in the binary, the rest is ours.
#pragma once
#include <vector>
#include <boost/asio.hpp>
#include <boost/bind.hpp>
#include "transport_shared.h"

namespace Transport {
namespace Method {

typedef boost::asio::ip::tcp tcp;

class TCP_BoostAsio : public Interface {
public:
  TCP_BoostAsio(Shared **shared);                   // 0x86571c
  virtual ~TCP_BoostAsio();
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

private:
  struct SResolveData {
    SResolveData() : references(0) { magic = kMagic; }
    void AddReference() { ++references; }
    void Release() {                                // 0x863ed0
      if (--references == 0) {
        delete resolver;
        delete query;
        delete this;
      }
    }

    uint32_t magic;                                 // +0x0
    size_t references;                              // +0x8
    SNetworkHost host;                              // +0x10
    tcp::resolver *resolver;                        // +0x48
    tcp::resolver::query *query;                    // +0x50
  };
  struct SConnectionData {
    SConnectionData() : references(0), buffer(NULL) { magic = kMagic; }
    void AddReference() { ++references; }
    void Release() {                                // 0x8651d8
      if (--references == 0) {
        magic = 0;
        delete socket;
        socket = NULL;
        delete this;
      }
    }

    uint32_t magic;                                 // +0x0
    size_t references;                              // +0x8
    tConnectionHandle handle;                       // +0x10
    tConnectCallback connected;                     // +0x18
    tReadCallback read;                             // +0x38
    uint8_t received[1024];                         // +0x58
    tcp::socket *socket;                            // +0x458
    tPacketReceiveBuffer *buffer;                   // +0x460
  };
  struct SListenerData {
    SListenerData() : references(0) { magic = kMagic; }
    void AddReference() { ++references; }

    uint32_t magic;                                 // +0x0
    size_t references;                              // +0x8
    tConnectionHandle handle;                       // +0x10
    tAcceptCallback accepted;                       // +0x18
    tcp::acceptor *acceptor;                        // +0x38
    tcp::socket *socket;                            // +0x40, for the next connection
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

  void OnConnect(const boost::system::error_code &error, tcp::resolver::iterator it, SConnectionData *data);  // 0x86387c
  void OnResolve(SResolveData *resolve, tConnectCallback callback, tConnectionHandle handle,
                 const boost::system::error_code &error, tcp::resolver::iterator it);  // 0x863a44
  void OnAccept(SListenerData *data, const boost::system::error_code &error);  // 0x863fe4
  static void Close(SListenerData *data);                  // 0x864554
  void OnListenResolve(SResolveData *resolve, tListenCallback listened, tAcceptCallback accepted, tConnectionHandle handle,
                       const boost::system::error_code &error, tcp::resolver::iterator it);  // 0x8646c8
  void OnRead(const Connection &connection, const boost::system::error_code &error, size_t size);  // 0x864dd8
  void OnWrite(const Connection &connection, SWriteData *data, const boost::system::error_code &error, size_t size);  // 0x8652e4
  void OnTimer(STimerData *data);                   // 0x86550c
  tConnectionHandle CreateListenerHandle();         // 0x865ad8
  tConnectionHandle CreateTimerHandle();            // 0x865bbc

  Shared **shared;                                  // +0x8
  boost::mutex mutex;                               // +0x10
};

}
}
