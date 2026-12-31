// The messages of a co-op game: from bytes to events and back.
// MATCH 0x3b00f0 _GLOBAL__sub_I_NetworkEvents.cpp
// MATCH 0x3b022c _Z24NetworkMessageTranslatorP13CEventManagerR15CNetworkMessage
// MATCH 0x3b1518 _ZN17SNetworkEventData4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b152c _ZN18SSendingPlayerInfo4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b1d4c _ZN18SSendingPlayerInfoD2Ev
// MATCH 0x3b1ee4 _ZN22SOpponentSelectedTower4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b1f2c _ZN24SOpponentDeselectedTower4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b1f64 _ZN15SChangeGameMode4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b1f9c _ZN10SChangeMap4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2040 _ZN10SChangeMapD2Ev
// MATCH 0x3b2060 _ZN22SOpponentSyncRetrieved4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2098 _ZN17SNetworkEventDataD2Ev
// MATCH 0x3b209c _ZN18SRequestStartRound4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b20d4 _ZN19SHostStartingARound4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b212c _ZN19SRequestFastForward4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2164 _ZN12SFastForward4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b21ac _ZN22SOpponentRoundComplete4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b21e4 _ZN20SOpponentBuiltATower4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b23b4 _ZN20SOpponentBuiltATowerD2Ev
// MATCH 0x3b23d8 _ZN27SOpponentConfirmBuiltATower4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2430 _ZN19SOpponentSoldATower4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2468 _ZN23SOpponentUpgradedATower4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b24d0 _ZN22SOpponentSentBloonWave4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2538 _ZN25SOpponentRemovedBloonWave4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2570 _ZN31SOpponentTowerTargetModeChanged4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b25b8 _ZN26SOpponentFlightPathChanged4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2600 _ZN20SOpponentUsedAbility4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2658 _ZN30SOpponentTargetPositionChanged4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b26b0 _ZN32SOpponentMovementPositionChanged4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2708 _ZN30SOpponentPatrolPositionChanged4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2780 _ZN17SOpponentRedeploy4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b27e8 _ZN18SOpponentOverclock4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2840 _ZN29SOpponentCollectedCollectable4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b28a8 _ZN28SOpponentActivatedTowerBoost4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b28bc _ZN28SOpponentActivatedBloonBoost4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b28d0 _ZN14SAllyGaveMoney4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2908 _ZN20SAllySentMoneyUpdate4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2940 _ZN21SAllyFreeplayDecision4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2978 _ZN12SGameNetTick4ReadERNSt6__ndk113basic_istreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b2ccc _ZN12SGameNetTickD2Ev
// MATCH 0x3b2d0c _ZN9LegacyNet9CReceivedINS_24CGameEventNetworkMessageEED2Ev
// MATCH 0x3b2d58 _ZN17SNetworkEventData12ReadFromJSONER19JSON_PropertyReader
// MATCH 0x3b2e3c _Z23SetNetworkEventsEnabledb
// MATCH 0x3b2e48 _Z16SendNetworkEventRK17SNetworkEventDataP19CLegacyNetworkQueue
// MATCH 0x3b3098 _ZN9LegacyNet24CGameEventNetworkMessageC2ERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0x3b31a0 _ZN9LegacyNet24CGameEventNetworkMessageD2Ev
// MATCH 0x3b31ec _ZNK17SNetworkEventData5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3200 _ZNK18SSendingPlayerInfo5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b36d4 _ZNK22SOpponentSelectedTower5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b371c _ZNK24SOpponentDeselectedTower5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3754 _ZNK15SChangeGameMode5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b378c _ZNK10SChangeMap5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3800 _ZNK22SOpponentSyncRetrieved5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3838 _ZNK18SRequestStartRound5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3870 _ZNK19SHostStartingARound5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b38c8 _ZNK19SRequestFastForward5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3900 _ZNK12SFastForward5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3948 _ZNK22SOpponentRoundComplete5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3980 _ZN20SOpponentBuiltATower12ReadFromJSONER19JSON_PropertyReader
// MATCH 0x3b3c38 _ZNK20SOpponentBuiltATower5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3d20 _ZNK27SOpponentConfirmBuiltATower5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3d78 _ZNK19SOpponentSoldATower5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3db0 _ZN22SOpponentSentBloonWave12ReadFromJSONER19JSON_PropertyReader
// MATCH 0x3b3f50 _ZNK22SOpponentSentBloonWave5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3fb8 _ZNK25SOpponentRemovedBloonWave5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b3ff0 _ZN23SOpponentUpgradedATower12ReadFromJSONER19JSON_PropertyReader
// MATCH 0x3b41f8 _ZNK23SOpponentUpgradedATower5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b4260 _ZNK31SOpponentTowerTargetModeChanged5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b42a8 _ZNK26SOpponentFlightPathChanged5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b42f0 _ZNK20SOpponentUsedAbility5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b4348 _ZNK30SOpponentTargetPositionChanged5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b43a0 _ZNK32SOpponentMovementPositionChanged5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b43f8 _ZNK30SOpponentPatrolPositionChanged5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b4470 _ZNK17SOpponentRedeploy5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b44d8 _ZNK18SOpponentOverclock5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b4530 _ZNK29SOpponentCollectedCollectable5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b4598 _ZNK28SOpponentActivatedTowerBoost5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b45ac _ZNK28SOpponentActivatedBloonBoost5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b45c0 _ZNK14SAllyGaveMoney5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b45f8 _ZNK20SAllySentMoneyUpdate5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b4630 _ZNK21SAllyFreeplayDecision5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b4668 _ZNK12SGameNetTick5WriteERNSt6__ndk113basic_ostreamIcNS0_11char_traitsIcEEEE
// MATCH 0x3b47d4 _ZN17SNetworkEventDataD0Ev
// MATCH 0x3b47d8 _ZN18SSendingPlayerInfoD0Ev
// MATCH 0x3b47f0 _ZN22SOpponentSelectedTowerD0Ev
// MATCH 0x3b47f4 _ZN24SOpponentDeselectedTowerD0Ev
// MATCH 0x3b47f8 _ZN15SChangeGameModeD0Ev
// MATCH 0x3b47fc _ZN10SChangeMapD0Ev
// MATCH 0x3b482c _ZN22SOpponentSyncRetrievedD0Ev
// MATCH 0x3b4830 _ZN18SRequestStartRoundD0Ev
// MATCH 0x3b4834 _ZN19SHostStartingARoundD0Ev
// MATCH 0x3b4838 _ZN19SRequestFastForwardD0Ev
// MATCH 0x3b483c _ZN12SFastForwardD0Ev
// MATCH 0x3b4840 _ZN22SOpponentRoundCompleteD0Ev
// MATCH 0x3b4844 _ZN20SOpponentBuiltATowerD0Ev
// MATCH 0x3b4874 _ZN27SOpponentConfirmBuiltATowerD0Ev
// MATCH 0x3b4878 _ZN19SOpponentSoldATowerD0Ev
// MATCH 0x3b487c _ZN23SOpponentUpgradedATowerD0Ev
// MATCH 0x3b4880 _ZN22SOpponentSentBloonWaveD0Ev
// MATCH 0x3b4884 _ZN25SOpponentRemovedBloonWaveD0Ev
// MATCH 0x3b4888 _ZN31SOpponentTowerTargetModeChangedD0Ev
// MATCH 0x3b488c _ZN26SOpponentFlightPathChangedD0Ev
// MATCH 0x3b4890 _ZN20SOpponentUsedAbilityD0Ev
// MATCH 0x3b4894 _ZN30SOpponentTargetPositionChangedD0Ev
// MATCH 0x3b4898 _ZN32SOpponentMovementPositionChangedD0Ev
// MATCH 0x3b489c _ZN30SOpponentPatrolPositionChangedD0Ev
// MATCH 0x3b48a0 _ZN17SOpponentRedeployD0Ev
// MATCH 0x3b48a4 _ZN18SOpponentOverclockD0Ev
// MATCH 0x3b48a8 _ZN29SOpponentCollectedCollectableD0Ev
// MATCH 0x3b48ac _ZN28SOpponentActivatedTowerBoostD0Ev
// MATCH 0x3b48b0 _ZN28SOpponentActivatedBloonBoostD0Ev
// MATCH 0x3b48b4 _ZN14SAllyGaveMoneyD0Ev
// MATCH 0x3b48b8 _ZN20SAllySentMoneyUpdateD0Ev
// MATCH 0x3b48bc _ZN21SAllyFreeplayDecisionD0Ev
// MATCH 0x3b48c0 _ZN12SGameNetTickD0Ev
// MATCH 0x3b4900 _ZN15CNetworkMessage5WriteERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3b4a88 _ZN9LegacyNet24CGameEventNetworkMessageD0Ev
// MATCH 0x3b4ad4 _ZN9LegacyNet24CGameEventNetworkMessage6DecodeERK15CNetworkMessage
// MATCH 0x3b4d34 _ZNSt6__ndk16vectorIcNS_9allocatorIcEEE6assignIPcEENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIcNS_15iterator_traitsIS7_E9referenceEEE5valueEvE4typeES7_S7_
// MATCH 0x3b4e74 _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
// MATCH 0x3b4f98 _ZN17CGameNetworkEventIL17eNetworkEventType1EED0Ev
// MATCH 0x3b4f9c _ZN17CGameNetworkEventIL17eNetworkEventType2EED0Ev
// MATCH 0x3b4fa0 _ZN17CGameNetworkEventIL17eNetworkEventType5EED0Ev
// MATCH 0x3b4fa4 _ZN17CGameNetworkEventIL17eNetworkEventType3EED0Ev
// MATCH 0x3b4fa8 _ZN17CGameNetworkEventIL17eNetworkEventType4EED0Ev
// MATCH 0x3b4fac _ZN17CGameNetworkEventIL17eNetworkEventType6EED0Ev
// MATCH 0x3b4fb0 _ZN17CGameNetworkEventIL17eNetworkEventType7EED0Ev
// MATCH 0x3b4fb4 _ZN17CGameNetworkEventIL17eNetworkEventType8EED0Ev
// MATCH 0x3b4fb8 _ZN17CGameNetworkEventIL17eNetworkEventType9EED0Ev
// MATCH 0x3b4fbc _ZN17CGameNetworkEventIL17eNetworkEventType10EED0Ev
// MATCH 0x3b4fc0 _ZN17CGameNetworkEventIL17eNetworkEventType11EED0Ev
// MATCH 0x3b4fc4 _ZN17CGameNetworkEventIL17eNetworkEventType12EED0Ev
// MATCH 0x3b4fc8 _ZN17CGameNetworkEventIL17eNetworkEventType13EED0Ev
// MATCH 0x3b4fcc _ZN17CGameNetworkEventIL17eNetworkEventType14EED0Ev
// MATCH 0x3b4fd0 _ZN17CGameNetworkEventIL17eNetworkEventType15EED0Ev
// MATCH 0x3b4fd4 _ZN17CGameNetworkEventIL17eNetworkEventType16EED0Ev
// MATCH 0x3b4fd8 _ZN17CGameNetworkEventIL17eNetworkEventType17EED0Ev
// MATCH 0x3b4fdc _ZN17CGameNetworkEventIL17eNetworkEventType18EED0Ev
// MATCH 0x3b4fe0 _ZN17CGameNetworkEventIL17eNetworkEventType19EED0Ev
// MATCH 0x3b4fe4 _ZN17CGameNetworkEventIL17eNetworkEventType20EED0Ev
// MATCH 0x3b4fe8 _ZN17CGameNetworkEventIL17eNetworkEventType21EED0Ev
// MATCH 0x3b4fec _ZN17CGameNetworkEventIL17eNetworkEventType22EED0Ev
// MATCH 0x3b4ff0 _ZN17CGameNetworkEventIL17eNetworkEventType23EED0Ev
// MATCH 0x3b4ff4 _ZN17CGameNetworkEventIL17eNetworkEventType24EED0Ev
// MATCH 0x3b4ff8 _ZN17CGameNetworkEventIL17eNetworkEventType25EED0Ev
// MATCH 0x3b4ffc _ZN17CGameNetworkEventIL17eNetworkEventType26EED0Ev
// MATCH 0x3b5000 _ZN17CGameNetworkEventIL17eNetworkEventType27EED0Ev
// MATCH 0x3b5004 _ZN17CGameNetworkEventIL17eNetworkEventType28EED0Ev
// MATCH 0x3b5008 _ZN17CGameNetworkEventIL17eNetworkEventType29EED0Ev
// MATCH 0x3b500c _ZN17CGameNetworkEventIL17eNetworkEventType30EED0Ev
// MATCH 0x3b5010 _ZN17CGameNetworkEventIL17eNetworkEventType31EED0Ev
// MATCH 0x3b5014 _ZN17CGameNetworkEventIL17eNetworkEventType32EED0Ev
// MATCH 0x3b5018 _ZN17CGameNetworkEventIL17eNetworkEventType33EED0Ev
// MATCH 0x3b501c _ZN17CGameNetworkEventIL17eNetworkEventType34EED0Ev
// MATCH 0x3b5020 _ZN17CGameNetworkEventIL17eNetworkEventType35EED0Ev
// MATCH 0x3b5024 _ZN17CGameNetworkEventIL17eNetworkEventType36EED0Ev
// MATCH 0x3b5028 _ZN17CGameNetworkEventIL17eNetworkEventType37EED0Ev
// MATCH 0x3b502c _ZN17CGameNetworkEventIL17eNetworkEventType38EED0Ev
// MATCH 0x3b5030 _ZN17CGameNetworkEventIL17eNetworkEventType39EED0Ev
// MATCH 0x3b5034 _ZN17CGameNetworkEventIL17eNetworkEventType40EED0Ev
// MATCH 0x3b5038 _ZN17CGameNetworkEventIL17eNetworkEventType41EED0Ev
// MATCH 0x3b503c _ZN17CGameNetworkEventIL17eNetworkEventType42EED0Ev
// MATCH 0x3b5040 _ZN19JSON_PropertyReader9ReadValueIdEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x3b51b4 _Z18GetValueFromObjectIdEbPKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERT_S7_
// MATCH 0x3b5284 _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE8get_realEv
// MATCH 0x3b534c _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorIKdEEEEPKvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1W_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x3b5390 _ZN5boost6detail7variant13forced_returnIPKlEET_v
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <sstream>
#include <cstring>
#define SOURCE "Game/Events/NetworkEvents.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "../ability/logger.h"
#include "../ability/events.h"
#include "../boss/json_read.h"
#include "network_message.h"
#include "network_events.h"

#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)

namespace LegacyNet {
class CGameEventNetworkMessage : public CNetworkMessage {
public:
  CGameEventNetworkMessage(const std::string &p) {
    CNetworkMessage::Write("GE", p);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string kind;
    return Read(kind) && kind == "GE" && Read(payload);
  }
  std::string payload;                              // +0x40
};
// A message of a kind, from the bytes of any message.
template <class T> struct CReceived {
  CReceived(const CNetworkMessage &raw) : message("") { valid = message.Decode(raw); }
  T message;
  bool valid;
};
}

static bool s_enabled = true;

#define EVENT(number, Data)                              \
  case number: {                                         \
    Data data;                                           \
    data.Read(stream);                                   \
    events->Send(new CGameNetworkEvent<number>(&data));  \
    break;                                               \
  }
void NetworkMessageTranslator(CEventManager *const events, CNetworkMessage &raw) {
  if (!events) {
    LOG(0x4b, "No event manager to post network event");
    return;
  }
  LegacyNet::CReceived<LegacyNet::CGameEventNetworkMessage> received(raw);
  if (!received.valid) return;
  std::stringstream stream(received.message.payload);
  SNetworkEventData kind;
  kind.Read(stream);
  stream.seekg(0);
  switch (kind.type) {
    EVENT(kPlayerInfo, SSendingPlayerInfo)
    EVENT(kNetwork2, SNetworkEventData)
    EVENT(kSelectedTower, SOpponentSelectedTower)
    EVENT(kDeselectedTower, SOpponentDeselectedTower)
    EVENT(kNetwork5, SNetworkEventData)
    EVENT(kChangeGameMode, SChangeGameMode)
    EVENT(kChangeMap, SChangeMap)
    EVENT(kNetwork8, SNetworkEventData)
    EVENT(kSyncLives, SOpponentSyncRetrieved)
    EVENT(kNetwork10, SNetworkEventData)
    EVENT(kNetwork11, SNetworkEventData)
    EVENT(kNetwork12, SNetworkEventData)
    EVENT(kRequestStartRound, SRequestStartRound)
    EVENT(kStartRound, SHostStartingARound)
    EVENT(kRequestFastForward, SRequestFastForward)
    EVENT(kFastForward, SFastForward)
    EVENT(kRoundComplete, SOpponentRoundComplete)
    EVENT(kBuiltTower, SOpponentBuiltATower)
    EVENT(kConfirmBuiltTower, SOpponentConfirmBuiltATower)
    EVENT(kSoldTower, SOpponentSoldATower)
    EVENT(kUpgradedTower, SOpponentUpgradedATower)
    EVENT(kSentBloonWave, SOpponentSentBloonWave)
    EVENT(kRemovedBloonWave, SOpponentRemovedBloonWave)
    EVENT(kNetwork24, SNetworkEventData)
    EVENT(kNetwork25, SNetworkEventData)
    EVENT(kNetwork26, SNetworkEventData)
    EVENT(kTargetModeChanged, SOpponentTowerTargetModeChanged)
    EVENT(kFlightPathChanged, SOpponentFlightPathChanged)
    EVENT(kUsedAbility, SOpponentUsedAbility)
    EVENT(kTargetPositionChanged, SOpponentTargetPositionChanged)
    EVENT(kMovementPositionChanged, SOpponentMovementPositionChanged)
    EVENT(kPatrolPositionChanged, SOpponentPatrolPositionChanged)
    EVENT(kRedeploy, SOpponentRedeploy)
    EVENT(kOverclock, SOpponentOverclock)
    EVENT(kCollected, SOpponentCollectedCollectable)
    EVENT(kTowerBoost, SOpponentActivatedTowerBoost)
    EVENT(kBloonBoost, SOpponentActivatedBloonBoost)
    EVENT(kGaveMoney, SAllyGaveMoney)
    EVENT(kMoneyUpdate, SAllySentMoneyUpdate)
    EVENT(kFreeplayDecision, SAllyFreeplayDecision)
    EVENT(kNetwork41, SNetworkEventData)
    EVENT(kNetTick, SGameNetTick)
    default: LOG(0x65, "Unsupported network event type");
  }
}
void SetNetworkEventsEnabled(bool enabled) { s_enabled = enabled; }
void SendNetworkEvent(const SNetworkEventData &event, class CLegacyNetworkQueue *const queue) {
  if (!s_enabled) return;
  if (!queue) {
    LOG(0x8f, "No Network Queue given");
    return;
  }
  std::stringstream stream;
  event.Write(stream);
  LegacyNet::CGameEventNetworkMessage message(stream.str());
  queue->Send(message);
}
