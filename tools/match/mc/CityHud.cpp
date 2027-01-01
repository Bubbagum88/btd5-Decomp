// The city screen's buttons and bars.
// MATCH 0xa9750c _ZN8CCityHud13InitBuildMenuEPK13SSideMenuInit
// MATCH 0xa97908 _ZN8CCityHud18InitDecorationMenuEPK13SSideMenuInit
// MATCH 0xa98290 _ZN8CCityHud17InitMyMonkeysMenuEv
// MATCH 0xa98608 _ZN8CCityHud16InitMyTracksMenuEv
// MATCH 0xa97d00 _ZN8CCityHud15InitUpgradeMenuEPK20SSideMenuInitUpgrade
// MATCH 0xa996f0 _ZN8CCityHud14ShowClosedMenuEv
// MATCH 0xa99894 _ZN8CCityHud10ChangeListEPK13SHudListEvent
// MATCH 0xa96cb4 _ZN8CCityHud14ToggleSideMenuEPK18SSideMenuKindEvent
// MATCH 0xa9c304 _ZN8CCityHud16ShowNotificationEP18SNotificationEvent
// MATCH 0xa9eb84 _ZN8CCityHud7SetNameEPK10SNameEvent
// MATCH 0xa9c48c _ZN8CCityHud21ShowKnowledgeTutorialEv
// MATCH 0xa913a0 _ZN8CCityHud6UninitEv
// MATCH 0xa91438 _ZN8CCityHud4DrawEv
// MATCH 0xa9728c _ZN8CCityHud10SetCounterEPK14SHudValueEvent
// MATCH 0xa9ae7c _ZN8CCityHud12ShowMenuItemEPK15SHudSelectEvent
// MATCH 0xa9aedc _ZN8CCityHud9CloseMenuEv
// MATCH 0xa9eb18 _ZN8CCityHud11RebuildMenuEv
// MATCH 0xa9b014 _ZN8CCityHud8OpenMenuEv
// MATCH 0xa9c2e4 _ZN8CCityHud11RefreshMenuEv
// MATCH 0xa9c46c _ZN8CCityHud12ShowUpgradesEv
// MATCH 0xa9c7a0 _ZN8CCityHud13ShowMiniEventEv
// MATCH 0xa9e728 _ZN8CCityHud15GreyBuildButtonEPK9SHudEvent
// MATCH 0xa9e878 _ZN8CCityHud15GreyQuestButtonEPK9SHudEvent
// MATCH 0xa9e9c8 _ZN8CCityHud14GreyMenuButtonEPK9SHudEvent
// MATCH 0xa9ad58 _ZN8CCityHud14CloseAllPanelsEv
// MATCH 0xa972bc _ZN8CCityHud12PlaceButtonsEv
// MATCH 0xa991c4 _ZN8CCityHud9ShowQuestEPK10SNameEvent
// NEAR 0xa96e54 _ZN8CCityHud10QueuePanelEPK15CPanelInitEvent
// SYM 0x165cc58 g_hudHidden
// MATCH 0xa8e590 _ZN8CCityHud3vf2Ev
// NEAR 0xa953f0 _ZN8CCityHud5InputERKf
// MATCH 0xa966e4 _ZN8CCityHud13OnBackPressedEv
// MATCH 0xaa1c5c _ZNSt6__ndk15dequeIiNS_9allocatorIiEEE19__add_back_capacityEv
// MATCH 0xaa20d4 _ZNSt6__ndk114__split_bufferIPiNS_9allocatorIS1_EEE9push_backEOS1_
// MATCH 0xaa2264 _ZNSt6__ndk114__split_bufferIPiNS_9allocatorIS1_EEE10push_frontEOS1_
// MATCH 0xaa23f4 _ZNSt6__ndk114__split_bufferIPiRNS_9allocatorIS1_EEE9push_backEOS1_
// MATCH 0xaa2584 _ZNSt6__ndk114__split_bufferIPiRNS_9allocatorIS1_EEE10push_frontERKS1_
// MATCH 0xa9fb8c _ZN22SNotificationPopupDataC2ERKS_
// MATCH 0xaa2b4c _ZNSt6__ndk16vectorI22SNotificationPopupDataNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x925a44 _ZN18CSideMenuShowEventD0Ev
// MATCH 0xa2b3f8 _ZN15CPanelShowEventD0Ev
// MATCH 0xa9fec8 _ZN26CMonkeyAdvisorDisplayEventD0Ev
// MATCH 0xaa2e98 _ZN33SMonkeyKnowledgeTutorialPanelDataD0Ev
#include "city_hud.h"

#define SIDE_MENU At<CSideMenu *>(0x480)

void CCityHud::vf2() {
  StartUsingAsset(CAssetBag::kFont, "small_hud_font");
  StartUsingAsset(CAssetBag::kFont, "oetztype_20_black_stroke");
  StartUsingAsset(CAssetBag::kFont, "oetztype_20");
  StartUsingAsset(CAssetBag::kSheet, "city_ui");
  StartUsingAsset(CAssetBag::kSheet, "monkey_knowledge_gifting");
  StartUsingAsset(CAssetBag::kSheet, "mini_events");
  StartUsingAsset(CAssetBag::kSheet, "ufo_sheet");
}

void CCityHud::Uninit() {
  CBaseScreen::Uninit();
  At<CHudPart *>(0x438)->Uninit();
  At<CHudPart *>(0x448)->Uninit();
  if (At<CHudPart *>(0x438)) {
    delete At<CHudPart *>(0x438);
    At<CHudPart *>(0x438) = 0;
  }
  if (At<CHudPart *>(0x448)) {
    delete At<CHudPart *>(0x448);
    At<CHudPart *>(0x448) = 0;
  }
  At<CHudPart *>(0x520)->Uninit();
  if (At<CHudPart *>(0x520)) {
    delete At<CHudPart *>(0x520);
    At<CHudPart *>(0x520) = 0;
  }
}

void CCityHud::Draw() {
  At<CHudPart *>(0x520)->Show(true);
  if (At<bool>(0x594)) {
    At<CHudPart *>(0x448)->Show(true);
    At<CHudPart *>(0x4c0)->Show(true);
  } else {
    At<CHudPart *>(0x438)->Show(true);
  }
  At<CHudTicker *>(0x460)->Draw();
  At<CHudPart *>(0x450)->Draw();
}

void CCityHud::SetCounter(const SHudValueEvent *e) { At<CHudCounter **>(0x5d8)[e->part]->SetValue(e->value); }

void CCityHud::ShowMenuItem(const SHudSelectEvent *e) {
  At<CBottomMenu *>(0x478)->SetItem(e->item);
  At<CBottomMenu *>(0x478)->SetOpening(11);
}

void CCityHud::CloseMenu() {
  At<CBottomMenu *>(0x478)->SetSection(0, false);
  At<CBottomMenu *>(0x478)->SetOpening(0);
}

void CCityHud::RebuildMenu() {
  At<CBottomMenu *>(0x478)->SetOpening(11);
  At<CBottomMenu *>(0x478)->Rebuild();
  UpdateLayout();
}

void CCityHud::OpenMenu() { At<CBottomMenu *>(0x478)->SetOpening(11); }

void CCityHud::RefreshMenu() {
  if (At<CBottomMenu *>(0x478)) At<CBottomMenu *>(0x478)->Refresh();
}

void CCityHud::ShowUpgrades() { At<CBottomMenu *>(0x478)->SetSection(8, true); }

void CCityHud::ShowMiniEvent() { At<CMiniEventDisplay *>(0x490)->SetShown(0, true); }

#define GREY_BUTTON(Name, stateAt, buttonAt)                          \
  void CCityHud::Name(const SHudEvent *e) {                           \
    if (At<SHudButtonState *>(stateAt) && At<SHudButtonState *>(stateAt)->waiting) { \
      CHudButton *button = At<CHudButton *>(buttonAt);                \
      if (e->greyed)                                                  \
        CButtonFace::SetColour(button, CColour(100, 100, 100, 255));                  \
      else                                                            \
        button->SetEnabled(false);                                    \
      At<SHudButtonState *>(stateAt)->waiting = false;                \
    }                                                                 \
  }

GREY_BUTTON(GreyBuildButton, 0x4e8, 0x4d8)
GREY_BUTTON(GreyQuestButton, 0x4f0, 0x4d0)
GREY_BUTTON(GreyMenuButton, 0x4f8, 0x4e0)

void CCityHud::InitBuildMenu(const SSideMenuInit *e) {
  boost::shared_ptr<SideMenuController> controller =
      boost::make_shared<SideMenuController_Build>(systems, e->section, e->item, e->First(), e->Second());
  SIDE_MENU->Show(controller, e->open);
  if (!SIDE_MENU->IsOpen() && !SIDE_MENU->IsOpening()) events->Send(new CSideMenuShowEvent(true));
}

void CCityHud::InitDecorationMenu(const SSideMenuInit *e) {
  boost::shared_ptr<SideMenuController> controller =
      boost::make_shared<SideMenuController_Decorations>(systems, e->section, e->item, e->First(), e->Second(), e->name);
  SIDE_MENU->Show(controller, e->open);
  if (!SIDE_MENU->IsOpen()) events->Send(new CSideMenuShowEvent(true));
}

void CCityHud::InitMyMonkeysMenu() {
  boost::shared_ptr<SideMenuController> controller = boost::make_shared<SideMenuController_MyMonkeys>(systems);
  SIDE_MENU->Show(controller, true);
  events->Send(new CSideMenuShowEvent(true));
}

void CCityHud::InitMyTracksMenu() {
  boost::shared_ptr<SideMenuController> controller = boost::make_shared<SideMenuController_MyTracks>(systems);
  SIDE_MENU->Show(controller, true);
  events->Send(new CSideMenuShowEvent(true));
}

void CCityHud::InitUpgradeMenu(const SSideMenuInitUpgrade *e) {
  boost::shared_ptr<SideMenuController> controller =
      e->section != -1 ? boost::make_shared<SideMenuController_Upgrade>(systems, e->section, e->unknown10, e->unknown18,
                                                                        e->unknown1c, e->Flag())
                       : boost::make_shared<SideMenuController_Upgrade>(systems);
  SIDE_MENU->Show(controller, true);
  if (!SIDE_MENU->IsOpen()) events->Send(new CSideMenuShowEvent(true));
}

void CCityHud::ShowClosedMenu() {
  if (SIDE_MENU->IsOpen() && !SIDE_MENU->IsOpening() && SIDE_MENU->IsShowing())
    events->Send(new CSideMenuShowEvent(true, 2));
  if ((int)At<std::vector<std::pair<long, long> > >(0x5f8).size() > 0 && At<int>(0x5d0) < 54) {
    At<CHudCounter **>(0x5d8)[At<unsigned>(0x5d0)]->SetValue(2);
    return;
  }
  for (unsigned long i = 0; i < 54; ++i)
    if (At<CHudCounter **>(0x5d8)[i]->IsOpen() && At<CHudCounter **>(0x5d8)[i]->modal) return;
  for (int i = 0; i != 54; ++i)
    if (At<CHudCounter **>(0x5d8)[i]->IsOpen() && !At<CHudCounter **>(0x5d8)[i]->IsOpening())
      events->Send(new CPanelShowEvent(i, 2));
}

void CCityHud::ChangeList(const SHudListEvent *e) {
  std::deque<int> &list = At<std::deque<int> >(0x598);
  if (e->add)
    list.push_back(e->value);
  else if (!list.empty())
    list.pop_back();
}

void CCityHud::ToggleSideMenu(const SSideMenuKindEvent *e) {
  int kind = e->kind;
  bool closing = kind == 0;
  if (SIDE_MENU->IsOpen() == closing) {
    return;
  }
  SIDE_MENU->Toggle(kind);
  CSideMenu *menu = SIDE_MENU;
  menu->sticky = e->sticky;
  if (kind >= 3u) {
    bool sticky = e->sticky;
    for (int i = 0; i != 54; ++i)
      if (At<CHudCounter **>(0x5d8)[i]->IsOpen()) events->Send(new CPanelShowEvent(i, 2));
    if (sticky) systems->events->Send(new CMonkeyAdvisorDisplayEvent(false, 2));
  }
}

void CCityHud::ShowNotification(SNotificationEvent *e) {
  std::vector<SNotificationPopupData> &waiting = At<std::vector<SNotificationPopupData> >(0x578);
  SNotificationPopupData *data = &e->data;
  if (!waiting.empty() || Find("NotificationPopup"))
    waiting.push_back(*data);
  else
    Open(CreateScreen("NotificationPopup", GetScreenSize().device, systems), data, ScreenChange(0), -3);
}

void CCityHud::SetName(const SNameEvent *e) {
  std::string name = e->Name();
  At<std::string>(0x558) = name;
}

void CCityHud::ShowKnowledgeTutorial() {
  events->Send(new CPanelInitEvent(49, boost::make_shared<SMonkeyKnowledgeTutorialPanelData>()));
}

void CCityHud::CloseAllPanels() {
  for (unsigned long i = 0; i < 54; ++i)
    if (At<CHudCounter **>(0x5d8)[i]->IsOpen()) events->Send(new CPanelShowEvent(i, 2));
  systems->events->Send(new CMonkeyAdvisorDisplayEvent(false, 2));
  while ((int)At<std::vector<std::pair<long, long> > >(0x5f8).size() > 0) delete At<PanelQueue>(0x5f0).remove(0);
}

void CCityHud::PlaceButtons() {
  if (At<CHudButton *>(0x4b8))
    At<CHudButton *>(0x4b8)->SetFaceX(ScreenLeft() + At<CHudButton *>(0x4b8)->HalfWidth() + 3.0f);
  if (At<CHudPart *>(0x6f8)) At<CHudPart *>(0x6f8)->SetX(ScreenLeft() + 35.0f);
  if (At<CHudButton *>(0x4d8))
    At<CHudButton *>(0x4d8)->SetFaceX(ScreenRight() - At<CHudButton *>(0x4d8)->HalfWidth() + -5.0f);
  if (At<CHudButton *>(0x4d0))
    At<CHudButton *>(0x4d0)->SetFaceX(At<CHudButton *>(0x4d8)->FaceX() - At<CHudButton *>(0x4d8)->FaceWidth() + -5.0f);
  if (At<CHudPart *>(0x570)) At<CHudPart *>(0x570)->SetX(ScreenRight() + -27.0f);
  if (At<CHudPart *>(0x440)) At<CHudPart *>(0x440)->SetX(ScreenRight());
}

void CCityHud::ShowQuest(const SNameEvent *e) {
  boost::shared_ptr<SQuestPanelData> data = boost::make_shared<SQuestPanelData>();
  data->quest = (*reinterpret_cast<CPlayerTaskManager **>(reinterpret_cast<char *>(systems) + 0x120))->FindQuest(e->name);
  data->flag19 = false;
  data->flag1a = true;
  systems->events->Send(new CPanelInitEvent(26, data));
}

void CCityHud::QueuePanel(const CPanelInitEvent *e) {
  if (CanShowNow(e)) {
    if (AnyPanelOpen()) {
      At<int>(0x71c) = At<int>(0x5d0);
    } else {
      if (SIDE_MENU->IsOpen()) SIDE_MENU->Toggle(1);
      systems->events->Send(new CCloseScreensEvent);
    }
  }
  At<CMiniEventDisplay *>(0x490)->SetShown(0, true);
  At<std::string>(0x558) = "";
  CPanelInitEvent *copy = new CPanelInitEvent(*e);
  reinterpret_cast<SHudQueueView *>(this)->queue.PanelQueue::push(copy);
  if (g_hudHidden) {
    g_hudHidden = false;
    flags &= ~0xa0;
  }
}

void CCityHud::Input(const float &dt) {
  At<bool>(0x590) = false;
  At<CCityTutorialButton *>(0x470)->SetActive(false);
  At<CBottomMenu *>(0x478)->SetActive(false);
  SIDE_MENU->SetActive(false);
  std::vector<CHudCounter *> &panels = At<std::vector<CHudCounter *> >(0x5d8);
  for (std::vector<CHudCounter *>::iterator i = panels.begin(); i != panels.end(); ++i) (*i)->SetActive(false);
  if (At<bool>(0x591)) return;
  if (SIDE_MENU && !SIDE_MENU->IsOpening() && !AnyPanelOpening()) SIDE_MENU->Input(dt);
  if (!SIDE_MENU->IsBusy() && !At<bool>(0x592)) {
    if (At<bool>(0x594)) {
      At<CHudPart *>(0x4b8)->Input(dt);
      if (At<CHudPart *>(0x4d8)) At<CHudPart *>(0x4d8)->Input(dt);
      if (At<CHudPart *>(0x4d0)) At<CHudPart *>(0x4d0)->Input(dt);
      if (At<CHudPart *>(0x4e0)) At<CHudPart *>(0x4e0)->Input(dt);
      return;
    }
    if (SIDE_MENU->IsOpening() || AnyPanelOpening() || At<CHudModal *>(0x488)->IsBlocking()) {
      touch->Reset();
      return;
    }
    if (!AnyPanelOpen()) {
      if (At<CBottomMenu *>(0x478)) At<CBottomMenu *>(0x478)->Input(dt);
      if (At<CMiniEventDisplay *>(0x490)) {
        At<CMiniEventDisplay *>(0x490)->Input(dt);
        if (At<CMiniEventDisplay *>(0x490)->pressed) At<bool>(0x590) = true;
      }
    }
    if (At<CHudPart *>(0x4a8)) At<CHudPart *>(0x4a8)->Input(dt);
    if (At<CHudPart *>(0x4b0)) At<CHudPart *>(0x4b0)->Input(dt);
    if (At<CCityTutorialButton *>(0x470) && At<CBottomMenu *>(0x478) && At<CBottomMenu *>(0x478)->opening() == 11) {
      if (TutorialAllowed())
        At<CCityTutorialButton *>(0x470)->Input(dt);
    }
  }
  for (std::vector<CHudCounter *>::iterator i = panels.begin(); i != panels.end(); ++i)
    if ((*i)->IsOpen() && !(*i)->IsOpening()) (*i)->Input(dt);
  if (At<CHudCrate *>(0x570) && !SIDE_MENU->IsOpen()) At<CHudCrate *>(0x570)->Input(dt);
}

void CCityHud::OnBackPressed() {
  CBaseScreen::vf10();
  if ((*reinterpret_cast<char **>(reinterpret_cast<char *>(systems) + 0x130))[0x38]) return;
  if (AnyPanelOpen()) {
    if (!AnyPanelOpening()) At<CHudCounter **>(0x5d8)[At<unsigned>(0x5d0)]->Close();
    return;
  }
  if (screens->Find("CityTutorialPopup")) return;
  if (screens->Find("TileBuildingOverlay")) {
    systems->events->Send(new CCloseScreensEvent);
    return;
  }
  if (screens->Find("ContestedTerritory")) return;
  if (screens->Find("FriendCity")) {
    systems->events->Send(new CCloseFriendCityEvent);
    return;
  }
  if (SIDE_MENU->IsOpen() && !AnyPanelOpen() && !AnyPanelOpening() &&
      At<std::vector<std::pair<long, long> > >(0x5f8).empty()) {
    events->Send(new CSideMenuShowEvent(true, 2));
    return;
  }
  if (At<CMiniEventDisplay *>(0x490)->open) {
    At<CMiniEventDisplay *>(0x490)->SetShown(0, true);
    return;
  }
  if (AnyPanelOpen() || AnyPanelOpening() || !At<std::vector<std::pair<long, long> > >(0x5f8).empty()) return;
  CCityScreen *city = dynamic_cast<CCityScreen *>(
      (*reinterpret_cast<CScreenManager **>(reinterpret_cast<char *>(systems) + 0x38))->Find("CityScreen"));
  if (city && city->state == CBaseScreen::kOpen && !city->unknown8d4)
    events->Send(new CPanelInitEvent(0, MakeMenuPanelData(systems)));
}
