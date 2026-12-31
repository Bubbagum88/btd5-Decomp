// Starts the battle on the chosen tile, or skips it. Struct names and CPanelInitEvent are in the binary,
// other names are ours.
// MATCH 0xa69908 _Z17StartOrSkipBattleP10CityScreenb
// MATCH 0xa6a0dc _ZN17SGameScreenPacketD2Ev
// MATCH 0xa7db88 _ZN17SGameScreenPacketD0Ev
// MATCH 0xa5ba3c _ZN5boost11make_sharedI14SAttackResultsJEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0xa64644 _ZN5boost11make_sharedI17SVictoryPanelDataJEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0xa7fe18 _ZN5boost6detail18sp_counted_impl_pdIP14SAttackResultsNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0xa7fe5c _ZN5boost6detail18sp_counted_impl_pdIP14SAttackResultsNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0xa7fea0 _ZN5boost6detail18sp_counted_impl_pdIP14SAttackResultsNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x6a9450 _ZN15CPanelInitEventD2Ev
// MATCH 0x6a94d4 _ZN15CPanelInitEventD0Ev
// MATCH 0xa7fed4 _ZN5boost6detail18sp_counted_impl_pdIP14SAttackResultsNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0xa7fef0 _ZN5boost6detail18sp_counted_impl_pdIP14SAttackResultsNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// SYM 0x1cc040 _Znwm
// SYM 0x1ccf00 _ZdlPv
#include <stdlib.h>
#include <map>
#include <boost/make_shared.hpp>
#include "battle_setup.h"

SGameScreenPacket::~SGameScreenPacket() {}

struct SPanelData {
  SPanelData() : unknown8(true) {}
  virtual ~SPanelData() {}
  bool unknown8;
};

struct SVictoryPanelData : SPanelData {
  SVictoryPanelData() : setup(0), results(0), unknown20(false), packs(0), ancientPacks(0) {}
  virtual ~SVictoryPanelData() {}
  char *setup;                      // +0x10, the chosen battle in the city manager
  SAttackResults *results;          // +0x18
  bool unknown20;
  int packs, ancientPacks;          // +0x24, Monkey Knowledge packs won
  std::vector<int> unknown30;       // its type is not known
};

class CPanelInitEvent : public IEvent {
public:
  CPanelInitEvent(int p, boost::shared_ptr<SPanelData> d) : panel(p), data(d), unknown20(false), unknown21(false) {}
  virtual ~CPanelInitEvent() {}
  int panel;
  boost::shared_ptr<SPanelData> data;
  bool unknown20, unknown21;
};

void SetupTileBattle(CityScreen *screen, SGameScreenPacket &out, bool contested, const CustomBattle *custom);
void OpenBattle(CityScreen *screen, int);  // 0xa65360

void StartOrSkipBattle(CityScreen *screen, bool skip) {
  if (skip) {
    CCityManager *m = screen->systems->cityManager;
    const CTile *tile = screen->grid->GetTile(CVec2i(m->attack.position));
    SGameScreenPacket packet;
    SetupTileBattle(screen, packet, false, 0);
    screen->results = boost::make_shared<SAttackResults>();
    screen->results->skipped = true;
    screen->results->won = true;
    screen->results->roundsBeaten = 1;
    screen->results->unknown8 = 1;
    screen->results->rounds = 0;
    screen->results->unknown14 = 1;
    *(int *)screen->results->rest = m->attack.source;

    boost::shared_ptr<SVictoryPanelData> data = boost::make_shared<SVictoryPanelData>();
    data->setup = (char *)m + 8;
    data->results = screen->results.get();
    if (tile && tile->Chest() && !m->attack.endless2) {
      *(unsigned *)(data->setup + 0x78) = screen->systems->modifiers->PickRandomItem(tile->Chest())->bit;
      if (screen->systems->profile->CityLevel() >= 12) {
        float roll = rand() / (RAND_MAX + 1.0);
        if (roll <= 0.1f) {
          screen->systems->profile->packs[1] += 1;
          screen->systems->profile->packs[0] += 1;
          data->packs = 1;
          data->ancientPacks = 1;
        } else {
          screen->systems->profile->packs[0] += 1;
          data->packs = 1;
        }
      }
    }
    screen->bus->Send(new CPanelInitEvent(2, data));
  } else {
    screen->unknown928 = false;
    OpenBattle(screen, 0);
  }
}
