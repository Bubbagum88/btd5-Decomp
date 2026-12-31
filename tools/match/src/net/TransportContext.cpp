// The layer that sends the bytes: picks TCP or UDP and passes everything on.
// MATCH 0x862ef0 _ZN9Transport7ContextC2EPPNS_6SharedENS_7eMethodE
// MATCH 0x862f80 _ZN9Transport7ContextD2Ev
// MATCH 0x862fb4 _ZN9Transport7ContextD0Ev
// MATCH 0x862fe8 _ZN9Transport7Context12CreateHandleEv
// MATCH 0x862ff8 _ZN9Transport7Context7ConnectEmRK12SNetworkHostN5boost8functionIFvRKNS_5ErrorERKNS_10ConnectionEEEE
// MATCH 0x8630c8 _ZN9Transport7Context16DeleteConnectionERKNS_10ConnectionE
// MATCH 0x8630d8 _ZN9Transport7Context6ListenERK12SNetworkHostN5boost8functionIFvRKNS_5ErrorERKNS_8ListenerEEEENS5_IFvS8_SB_RKNS_10ConnectionES3_EEE
// MATCH 0x863244 _ZN9Transport7Context14DeleteListenerERKNS_8ListenerE
// MATCH 0x863254 _ZN9Transport7Context4ReadERKNS_10ConnectionER11CRingBufferIhLm65535EEN5boost8functionIFvRKNS_5ErrorES3_EEE
// MATCH 0x863324 _ZN9Transport7Context5WriteERKNS_10ConnectionER11CRingBufferINSt6__ndk16vectorIhNS5_9allocatorIhEEEELm1024EEN5boost8functionIFvRKNS_5ErrorES3_jEEE
// MATCH 0x8633f4 _ZN9Transport7Context10StartTimerEdRKN5boost8functionIFvvEEE
// MATCH 0x863404 _ZN9Transport7Context9StopTimerERNS_5TimerE
// MATCH 0x863414 _ZN9Transport7Context9IsRunningERKNS_5TimerE
// MATCH 0x863424 _ZN9Transport7Context8GetStatsERKNS_10ConnectionE
// MATCH 0x863434 _ZN9Transport7Context8GetStatsERKNS_8ListenerE
// MATCH 0x863444 _ZN9Transport7Context3RunEv
// MATCH 0x863454 _ZN9Transport7Context4StopEv
#include "transport_tcp.h"
#include "transport_udp.h"

namespace Transport {

Context::Context(Shared **shared, eMethod method) {
  if (method == kTCP) {
    this->method = new Method::TCP_BoostAsio(shared);
  } else if (method == kUDP) {
    this->method = new Method::UDP_BoostAsio(shared);
  } else {
    this->method = NULL;
  }
}
Context::~Context() {
  delete method;
  method = NULL;
}
tConnectionHandle Context::CreateHandle() {
  return method->CreateHandle();
}
void Context::Connect(tConnectionHandle handle, const SNetworkHost &host, tConnectCallback callback) {
  method->Connect(handle, host, callback);
}
void Context::DeleteConnection(const Connection &connection) {
  method->DeleteConnection(connection);
}
tConnectionHandle Context::Listen(const SNetworkHost &host, tListenCallback listened, tAcceptCallback accepted) {
  return method->Listen(host, listened, accepted);
}
void Context::DeleteListener(const Listener &listener) {
  method->DeleteListener(listener);
}
void Context::Read(const Connection &connection, tPacketReceiveBuffer &buffer, tReadCallback callback) {
  method->Read(connection, buffer, callback);
}
void Context::Write(const Connection &connection, tSendBuffer &packets, tWriteCallback callback) {
  method->Write(connection, packets, callback);
}
Timer Context::StartTimer(double seconds, const tTimerCallback &callback) {
  return method->StartTimer(seconds, callback);
}
void Context::StopTimer(Timer &timer) {
  method->StopTimer(timer);
}
bool Context::IsRunning(const Timer &timer) {
  return method->IsRunning(timer);
}
std::string Context::GetStats(const Connection &connection) {
  return method->GetStats(connection);
}
std::string Context::GetStats(const Listener &listener) {
  return method->GetStats(listener);
}
void Context::Run() {
  method->Run();
}
void Context::Stop() {
  method->Stop();
}

}
