// A screen: its children, and in which order they are updated, get input and are drawn.
// MATCH 0x75cc00 _GLOBAL__sub_I_BaseScreen.cpp
// MATCH 0x75d14c _ZL7IsAbovePK11CBaseScreenS1_
// MATCH 0x75d160 _ZN11CBaseScreenC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x75d1f8 _ZNSt6__ndk110__list_impIP11CBaseScreenNS_9allocatorIS2_EEED2Ev
// MATCH 0x75d254 _ZN11CBaseScreenD2Ev
// MATCH 0x75d3ec _ZN11CBaseScreenD0Ev
// MATCH 0x75d404 _ZN11CBaseScreen4InitEP11IScreenData
// MATCH 0x75d510 _ZN5boost11make_sharedI9CAssetBagJP11CBaseScreenRNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x75d628 _ZN11CBaseScreen6UninitEv
// MATCH 0x75d64c _ZN11CBaseScreen4ShowEv
// MATCH 0x75d658 _ZN11CBaseScreen5CloseEv
// MATCH 0x75d664 _ZN11CBaseScreen7OnPauseEv
// MATCH 0x75d6a4 _ZN11CBaseScreen8OnResumeEv
// MATCH 0x75d6e4 _ZN11CBaseScreen8OnResizeEv
// MATCH 0x75d724 _ZN11CBaseScreen6OnBackEv
// MATCH 0x75d778 _ZN11CBaseScreen9OnRefreshEv
// MATCH 0x75d7c8 _ZN11CBaseScreen4FindERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x75d8e8 _ZN11CBaseScreen5CloseEPS_
// MATCH 0x75d928 _ZN11CBaseScreen7DestroyEv
// MATCH 0x75d9ac _ZN11CBaseScreen11CloseOthersEPS_
// MATCH 0x75d9f8 _ZN11CBaseScreen4SortEv
// MATCH 0x75db58 _ZN11CBaseScreen12FindFromSelfERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x75dcf4 _ZN11CBaseScreen3AddEPS_P11IScreenDatafRK9SAddFlags
// MATCH 0x75ded4 _ZN11CBaseScreen5AdoptEPS_
// MATCH 0x75deec _ZN11CBaseScreen7ForEachEMS_FvvE
// MATCH 0x75e110 _ZN11CBaseScreen5StopsEj
// MATCH 0x75e19c _ZN11CBaseScreen13UpdateOpeningERKf
// MATCH 0x75e234 _ZN11CBaseScreen13UpdateClosingERKf
// MATCH 0x75e25c _ZN11CBaseScreen6UpdateERKf
// MATCH 0x75e704 _ZN11CBaseScreen8DrawTreeEv
// MATCH 0x75e85c _ZN11CBaseScreen12RemoveClosedEv
// MATCH 0x75e8f0 _ZN11CBaseScreen7FindAnyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x75ea10 _ZN11CBaseScreen6RemoveEPS_
// MATCH 0x75ea28 _ZNSt6__ndk14listIP11CBaseScreenNS_9allocatorIS2_EEE6removeERKS2_
// MATCH 0x75ec48 _ZN11CBaseScreen15StartUsingAssetERKN9CAssetBag10eAssetTypeERKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEE
// MATCH 0x75ecb4 _ZN11CBaseScreen8IsLoadedEv
// MATCH 0x75ecc4 _ZN11CBaseScreen5PrintEiRNSt6__ndk118basic_stringstreamIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x75ee44 _ZNSt6__ndk14listIP11CBaseScreenNS_9allocatorIS2_EEE6__sortIPFbPKS1_S8_EEENS_15__list_iteratorIS2_PvEESD_SD_mRT_
// NEAR  0x75df60 _ZN11CBaseScreen8SendBackEMS_FvvE
// NEAR  0x75e260 _ZN11CBaseScreen10UpdateTreeERKf
// NEAR  0x75e5c0 _ZN11CBaseScreen15UpdateInputTreeERKf
// MATCH 0x39f5a4 _ZN14CScreenSystemsD2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "assert_reporter.h"
#include "base_screen.h"

static bool IsAbove(const CBaseScreen *a, const CBaseScreen *b) { return a->z > b->z; }

CBaseScreen::CBaseScreen(const std::string &n) : flags(0), name(n), parent(0), state(NEW), z(0), showsWhenLoaded(false) {}

CBaseScreen::~CBaseScreen() {
  order.clear();
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) {
    if (*i) {
      delete *i;
      *i = 0;
    }
  }
  children.clear();
}

void CBaseScreen::Init(IScreenData *data) {
  if (!assets) assets = boost::make_shared<CAssetBag>(this, name);
  LoadAssets();
  state = OPENING;
}
void CBaseScreen::Uninit() {
  if (assets) assets->StopUsingAll();
  state = REMOVED;
}
void CBaseScreen::Show() { state = ACTIVE; }
void CBaseScreen::Close() { state = CLOSED; }

void CBaseScreen::OnPause() {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) (*i)->OnPause();
}
void CBaseScreen::OnResume() {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) (*i)->OnResume();
}
void CBaseScreen::OnResize() {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) (*i)->OnResize();
}
void CBaseScreen::OnBack() {
  if (byOrder) return;
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) (*i)->OnBack();
}
void CBaseScreen::OnRefresh() {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i)
    if (*i && (*i)->state == ACTIVE) (*i)->OnRefresh();
}

CBaseScreen *CBaseScreen::Find(const std::string &n) {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) {
    if ((*i)->name == n) return *i;
    CBaseScreen *found = (*i)->Find(n);
    if (found) return found;
  }
  return 0;
}

void CBaseScreen::Close(CBaseScreen *screen) {
  screen->state = TO_CLOSE;
  for (std::list<CBaseScreen *>::iterator i = screen->children.begin(); i != screen->children.end(); ++i) screen->Close(*i);
}

void CBaseScreen::Destroy() {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end();) {
    (*i)->Destroy();
    i = children.erase(i);
  }
  Uninit();
  delete this;
}

void CBaseScreen::CloseOthers(CBaseScreen *screen) {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i)
    if (*i != screen) Close(*i);
}

void CBaseScreen::Sort() {
  order.clear();
  children.sort(IsAbove);
  for (std::list<CBaseScreen *>::reverse_iterator i = children.rbegin(), end = children.rend(); i != end; ++i) order.push_back(*i);
}

CBaseScreen *CBaseScreen::FindFromSelf(const std::string &n) {
  if (name == n) return this;
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) {
    if ((*i)->name == n) return *i;
    CBaseScreen *found = (*i)->FindFromSelf(n);
    if (found) return found;
  }
  return 0;
}

void CBaseScreen::Add(CBaseScreen *screen, IScreenData *data, float z, const SAddFlags &how) {
  if (how.value & CLOSES_OTHERS)
    for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) Close(*i);
  if (how.value & CLOSES_OTHERS_LATER) screen->flags |= CLOSES_OTHERS_LATER;
  Adopt(screen);
  screen->z = z;
  if (screen->state == NEW) screen->Init(data);
  children.push_back(screen);
  if (!(how.value & WAITS)) screen->showsWhenLoaded = true;
  if (!(how.value & OUT_OF_ORDER)) order.push_back(screen);
}

void CBaseScreen::Adopt(CBaseScreen *child) {
  child->parent = this;
  child->CScreenSystems::operator=(*this);
}

void CBaseScreen::ForEach(void (CBaseScreen::*f)()) {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) ((*i)->*f)();
}

void CBaseScreen::SendBack(void (CBaseScreen::*f)()) {
  if (!byOrder) {
    for (std::list<CBaseScreen *>::reverse_iterator i = children.rbegin(), end = children.rend(); i != end; ++i) {
      CBaseScreen *s = *i;
      if (!(s->flags & NO_INPUT)) (s->*f)();
      if (s->Stops(STOPS_INPUT)) break;
    }
  } else {
    bool done = false;
    for (size_t i = 0, n = order.size(); i < n; ++i) {
      CBaseScreen *s = order[i];
      if (s->z > 0 && !done) {
        if (!(flags & NO_INPUT)) OnBack();
        if (Stops(STOPS_INPUT)) return;
        done = true;
      }
      s->SendBack(f);
      if (s->Stops(STOPS_INPUT)) return;
    }
    if (!done && !(flags & NO_INPUT)) OnBack();
  }
}

bool CBaseScreen::Stops(unsigned f) {
  if (flags & f) return true;
  if (childrenStop)
    for (size_t i = 0, n = order.size(); i < n; ++i)
      if (order[i]->Stops(f)) return true;
  return false;
}

void CBaseScreen::UpdateOpening(const float &dt) {
  if (!IsLoaded()) return;
  for (std::vector<CBaseScreen *>::iterator i = order.begin(); i != order.end(); ++i)
    if ((*i)->state != ACTIVE) return;
  if (showsWhenLoaded) Show();
  if (flags & CLOSES_OTHERS_LATER) ((CBaseScreen *)screens)->CloseOthers(this);
}
void CBaseScreen::UpdateClosing(const float &dt) {
  if (!IsLoaded()) state = CLOSING;
}
void CBaseScreen::Update(const float &dt) {}

void CBaseScreen::UpdateTree(const float &dt) {
  Sort();
  bool done = false;
  size_t i = 0, n = order.size();
  for (; i < n; ++i) {
    CBaseScreen *s = order[i];
    if (s->z > 0 && !done) {
      // An update can remove this screen.
      CBaseScreen *p = parent;
      std::string was = name;
      UpdateSelf(dt);
      if (p && name != was && !p->FindFromSelf(was)) return;
      if (Stops(STOPS_UPDATE)) return;
      done = true;
    }
    s->UpdateTree(dt);
    if (s->Stops(STOPS_UPDATE)) break;
  }
  if (i < n) return;
  if (!done) UpdateSelf(dt);
}

void CBaseScreen::UpdateInputTree(const float &dt) {
  Sort();
  bool done = false;
  for (size_t i = 0, n = order.size(); i < n; ++i) {
    CBaseScreen *s = order[i];
    if (s->z > 0 && !done) {
      UpdateSelfInput(dt);
      if (Stops(STOPS_INPUT)) return;
      done = true;
    }
    s->UpdateInputTree(dt);
    if (s->Stops(STOPS_INPUT)) return;
  }
  if (!done) UpdateSelfInput(dt);
}

void CBaseScreen::DrawTree() {
  Sort();
  int first = 0, n = 0;
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) {
    CBaseScreen *s = *i;
    if (s->Stops(STOPS_DRAW) && !s->IsClosed()) first = n;
    ++n;
  }
  bool done = false;
  int k = 0;
  if ((int)children.size() > 0)
    for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) {
      CBaseScreen *s = *i;
      if (s->z < 0 && !done) {
        DrawSelf();
        done = true;
      }
      if (k >= first) s->DrawTree();
      ++k;
    }
  if (!done) DrawSelf();
  DrawLast();
}

void CBaseScreen::RemoveClosed() {
  Sort();
  if (IsClosed()) {
    parent->Remove(this);
    Destroy();
    return;
  }
  for (size_t i = 0, n = order.size(); i < n; ++i) order[i]->RemoveClosed();
}

CBaseScreen *CBaseScreen::FindAny(const std::string &n) {
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) {
    if ((*i)->name == n) return *i;
    CBaseScreen *found = (*i)->FindAny(n);
    if (found) return found;
  }
  return 0;
}

void CBaseScreen::Remove(CBaseScreen *child) { children.remove(child); }

void CBaseScreen::StartUsingAsset(const CAssetBag::eAssetType &type, const std::string &n) {
  if (!assets)
    NKAssertReporter::Instance().Report(
        "BaseApplication/Screens/BaseScreen/BaseScreen.cpp",
        "void CBaseScreen::StartUsingAsset(const CAssetBag::eAssetType &, const std::string &)", 794,
        "Asset Bag doesn't exist! Maybe you've not called BaseScreen::Init() yet. You should probably do that.");
  assets->StartUsing(type, n);
}

bool CBaseScreen::IsLoaded() { return assets && assets->IsLoaded(); }

void CBaseScreen::Print(int depth, std::stringstream &out) {
  std::string line = "";
  for (int i = depth; i != 0; --i) line += "\t";
  line += name;
  line += "  ";
  if (flags & STOPS_INPUT) line += "I";
  if (flags & STOPS_UPDATE) line += "P";
  if (flags & STOPS_DRAW) line += "D";
  out << line;
  out << "\n";
  for (std::list<CBaseScreen *>::iterator i = children.begin(); i != children.end(); ++i) (*i)->Print(depth + 1, out);
}
