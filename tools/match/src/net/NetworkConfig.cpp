// The settings of the connections that the server can change (Networking/Core/NetworkConfig.cpp).
// MATCH 0x81b62c _GLOBAL__sub_I_NetworkConfig.cpp
// MATCH 0x81b768 _ZN14CNetworkConfigC2EP13CEventManager
// MATCH 0x81b830 _ZN14CNetworkConfig19LoadFromSKUSettingsEv
// MATCH 0x81c664 _ZN14CNetworkConfig2OnEP25NKSKUSettingsUpdatedEventPb
// MATCH 0x81c668 _ZNK14CNetworkConfig11GetMaxTriesEv
// MATCH 0x81c670 _ZN14CNetworkConfigD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "assert_reporter.h"
#include "legacy_queue.h"
#include "network_config.h"

#define SOURCE "Networking/Core/NetworkConfig.cpp"

// 0x81b768
CNetworkConfig::CNetworkConfig(CEventManager *events)
    : loaded(false), minimumSlowdownTimeScale(0), inactiveConnectionTimeout(0), maxFailedSendAttempts(0), maxFlushAttemptsBeforeShutdown(0),
      assertOnAuthorityTimeout(false), assertOnOperationsTimeout(false), dropTimedOutQueuedOperations(false), authorityRequestTimeout(0),
      queuedOperationsTimeout(0), greenConnectionMaxLatency(0), yellowConnectionMaxLatency(0), orangeConnectionMaxLatency(0) {
  if (events || _NKAssert(0, "No EventManager set", SOURCE, __PRETTY_FUNCTION__, 0x17)) Observe(events);
  LoadFromSKUSettings();
}

// 0x81b830
void CNetworkConfig::LoadFromSKUSettings() {
  loaded = false;
  NKSKUSettings *settings = NKSKUSettings::Get();
  if (settings->IsLoaded()) {
    try {
      json_spirit::mObject all = settings->GetAll();
      if (!all["network_config"].is_null()) {
        json_spirit::mObject config = all["network_config"].get_obj();
        minimumSlowdownTimeScale = config["minimum_slowdown_time_scale"].get_real();
        inactiveConnectionTimeout = config["inactive_connection_timeout"].get_real();
        maxFailedSendAttempts = config["max_failed_send_attempts"].get_uint64();
        maxFlushAttemptsBeforeShutdown = config["max_flush_attempts_before_shutdown"].get_uint64();
        assertOnAuthorityTimeout = config["assert_on_authority_timeout"].get_bool();
        assertOnOperationsTimeout = config["assert_on_operations_timeout"].get_bool();
        dropTimedOutQueuedOperations = config["drop_timed_out_queued_operations"].get_bool();
        authorityRequestTimeout = config["authority_request_timeout"].get_real();
        queuedOperationsTimeout = config["queued_operations_timeout"].get_real();
        greenConnectionMaxLatency = config["green_connection_max_latency"].get_uint64();
        yellowConnectionMaxLatency = config["yellow_connection_max_latency"].get_uint64();
        orangeConnectionMaxLatency = config["orange_connection_max_latency"].get_uint64();
        loaded = true;
      }
    } catch (const std::exception &problem) {
      NKAssertReporter::Instance()->Report(SOURCE, __PRETTY_FUNCTION__, 0x4b, "Error loading network config: %s", problem.what());
    }
  }
  if (loaded) return;
  minimumSlowdownTimeScale = 0.75;
  inactiveConnectionTimeout = 15;
  maxFailedSendAttempts = 30;
  maxFlushAttemptsBeforeShutdown = 10;
  assertOnAuthorityTimeout = true;
  assertOnOperationsTimeout = true;
  dropTimedOutQueuedOperations = true;
  authorityRequestTimeout = 24;
  queuedOperationsTimeout = 20;
  greenConnectionMaxLatency = 200;
  yellowConnectionMaxLatency = 500;
  orangeConnectionMaxLatency = 1000;
  loaded = true;
}

// 0x81c664
void CNetworkConfig::On(NKSKUSettingsUpdatedEvent *event, bool *stop) { LoadFromSKUSettings(); }

// 0x81c668
unsigned CNetworkConfig::GetMaxTries() const { return maxFailedSendAttempts; }
