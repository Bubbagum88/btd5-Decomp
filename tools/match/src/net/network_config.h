// The settings of the connections that the server can change.
#pragma once
#include "../online/nk_sku_settings.h"
#include "../bloon/events.h"

class CNetworkConfig : public CObserver<NKSKUSettingsUpdatedEvent> {
public:
  CNetworkConfig(CEventManager *events);            // 0x81b768
  void LoadFromSKUSettings();                       // 0x81b830
  virtual void On(NKSKUSettingsUpdatedEvent *event, bool *stop);  // 0x81c664
  unsigned GetMaxTries() const;                          // 0x81c668, sends without an answer before the connection is dropped

private:
  bool loaded;                                      // +0x10
  double minimumSlowdownTimeScale;                  // +0x18
  double inactiveConnectionTimeout;                 // +0x20, seconds
  uint32_t maxFailedSendAttempts;                        // +0x28
  uint32_t maxFlushAttemptsBeforeShutdown;
  bool assertOnAuthorityTimeout;                    // +0x30
  bool assertOnOperationsTimeout;
  bool dropTimedOutQueuedOperations;
  double authorityRequestTimeout;                   // +0x38, seconds
  double queuedOperationsTimeout;                   // +0x40, seconds
  uint32_t greenConnectionMaxLatency;                    // +0x48, ms
  uint32_t yellowConnectionMaxLatency;
  uint32_t orangeConnectionMaxLatency;
};
