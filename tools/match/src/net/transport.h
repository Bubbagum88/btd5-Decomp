// The layer that sends the bytes: TCP or UDP through Boost.Asio. The namespace, the classes, Error, Connection and Listener are named
// in the binary, their members and most functions are ours.
#pragma once
#include <string>
#include <vector>
#include <boost/function.hpp>
#include "legacy_connection.h"
#include "transport_types.h"
#include "packets.h"

namespace Transport {

struct Error {
  bool failed;                                      // +0x0
  std::string message;                              // +0x8
};
struct Timer {
  Timer() : handle(0), data(NULL) {}
  Timer(tConnectionHandle h, void *d) : handle(h), data(d) {}

  tConnectionHandle handle;
  void *data;
};
struct Shared;                                      // the io_service and the last handle, the same for TCP and UDP

typedef CRingBuffer<std::vector<unsigned char>, 1024> tSendBuffer;
typedef boost::function<void(const Error &, const Connection &)> tConnectCallback;
typedef boost::function<void(const Error &, const Listener &)> tListenCallback;
typedef boost::function<void(const Error &, const Listener &, const Connection &, const SNetworkHost &)> tAcceptCallback;
typedef boost::function<void(const Error &, const Connection &)> tReadCallback;
typedef boost::function<void(const Error &, const Connection &, uint32_t)> tWriteCallback;
typedef boost::function<void()> tTimerCallback;

class Interface {
public:
  virtual ~Interface() {}
  virtual tConnectionHandle CreateHandle() = 0;     // slot 2
  virtual void Connect(tConnectionHandle handle, const SNetworkHost &host, tConnectCallback callback) = 0;
  virtual void DeleteConnection(const Connection &connection) = 0;
  virtual tConnectionHandle Listen(const SNetworkHost &host, tListenCallback listened, tAcceptCallback accepted) = 0;
  virtual void DeleteListener(const Listener &listener) = 0;
  virtual void Read(const Connection &connection, tPacketReceiveBuffer &buffer, tReadCallback callback) = 0;
  virtual void Write(const Connection &connection, tSendBuffer &packets, tWriteCallback callback) = 0;
  virtual Timer StartTimer(double seconds, const tTimerCallback &callback) = 0;
  virtual void StopTimer(Timer &timer) = 0;
  virtual bool IsRunning(const Timer &timer) = 0;
  virtual void Run() = 0;
  virtual void Stop() = 0;
  virtual std::string GetStats(const Connection &connection) = 0;
  virtual std::string GetStats(const Listener &listener) = 0;
};

enum eMethod { kTCP = 0, kUDP = 1 };

// Passes everything to one of the methods.
class Context : public Interface {
public:
  Context(Shared **shared, eMethod method);         // 0x862ef0
  virtual ~Context();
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
  void *unknown8[2];                                // +0x8, not set
  Interface *method;                                // +0x18
};

namespace Method {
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

  Shared **shared;                                  // +0x8
  boost::mutex mutex;                               // +0x10
};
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

  Shared **shared;                                  // +0x8
  boost::mutex mutex;                               // +0x10
  char unknown38[0x20];                             // +0x38
};
}

}
