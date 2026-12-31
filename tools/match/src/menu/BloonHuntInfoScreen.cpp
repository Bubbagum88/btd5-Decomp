// CBloonHuntInfoScreen: the pop-up that explains the Bloon Hunt event. CBloonHuntInfoScreen is in the binary, member
// names are ours. Init (0x603690) isn't written yet.
// MATCH 0x602ca8 _GLOBAL__sub_I_BloonHuntInfoScreen.cpp
// MATCH 0x6034dc _ZN20CBloonHuntInfoScreenC2EP19CGameSystemPointers
// MATCH 0x603580 _ZN20CBloonHuntInfoScreenD2Ev
// MATCH 0x603584 _ZThn392_N20CBloonHuntInfoScreenD1Ev
// MATCH 0x60358c _ZN20CBloonHuntInfoScreenD0Ev
// MATCH 0x6035a4 _ZThn392_N20CBloonHuntInfoScreenD0Ev
// MATCH 0x6035c0 _ZN20CBloonHuntInfoScreen6OnBackEv
// MATCH 0x6035c4 _ZN20CBloonHuntInfoScreen10LoadAssetsEv
// NEAR  0x604be0 _ZN11CBaseScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// NEAR  0x604be4 _ZN11CBaseScreen8screen13Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../coop/popup.h"

class CBloonHuntInfoScreen : public CPopupScreenBase {
public:
  CBloonHuntInfoScreen(CGameSystemPointers *systems);  // 0x6034dc
  virtual ~CBloonHuntInfoScreen();
  virtual void LoadAssets();                       // 0x6035c4
  virtual void Init(IScreenData *data);            // 0x603690
  virtual void OnBack();                           // 0x6035c0, does nothing
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  void *unknown400;
  void *unknown408, *unknown410;
};

CBloonHuntInfoScreen::CBloonHuntInfoScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("BloonHuntInfoScreen", systems), unknown408(0), unknown410(0) {
  flags |= STOPS_INPUT;
}

CBloonHuntInfoScreen::~CBloonHuntInfoScreen() {}

void CBloonHuntInfoScreen::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::eAssetType(0), "bloonhunt_sheet");
  StartUsingAsset(CAssetBag::eAssetType(0), "map_select");
}

void CBloonHuntInfoScreen::OnBack() {}
