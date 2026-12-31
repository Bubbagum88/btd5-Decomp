// CEveryplayPopup: swaps the game's textures out while the Everyplay video overlay is open. CEveryplayPopup is in the binary,
// member and interface names are ours.
// MATCH 0x64706c _GLOBAL__sub_I_EveryplayPopup.cpp
// MATCH 0x6475b8 _ZN15CEveryplayPopupC2EP17IEveryplayOverlayPPKci
// MATCH 0x6475d4 _ZN18IEveryplayListenerD2Ev
// MATCH 0x6475d8 _ZN15CEveryplayPopupD0Ev
// MATCH 0x6475dc _ZN15CEveryplayPopup6IsDoneEv
// MATCH 0x6475e4 _ZN15CEveryplayPopup4ShowEv
// MATCH 0x6475fc _ZN15CEveryplayPopup6UpdateEP19CGameSystemPointers
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <string>
#include "../hud/input.h"
#include "../hud/sprite.h"
#include "../hud/systems.h"
#include "menu_systems.h"

void LoadTexture(const std::string &texture);     // 0x829728
void UnloadTexture(const std::string &texture);   // 0x8298d4

// The overlay's side, as far as this file calls it.
class IEveryplayOverlay {
public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual void v11(); virtual void v12();
  virtual void Hide();                             // slot 13
  virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void Open();                             // slot 20
  virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
  virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
  virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
  virtual void Prepare();                          // slot 39
  virtual void Stop();                             // slot 40
  virtual bool IsBusy();                           // slot 41
};

class IEveryplayListener {
public:
  virtual ~IEveryplayListener() {}
  virtual bool IsDone() { return false; }
  virtual void OnOne() {}
  virtual void OnTwo() {}
  virtual void OnThree() {}
  virtual void Show() {}
};

class CEveryplayPopup : public IEveryplayListener {
public:
  CEveryplayPopup(IEveryplayOverlay *overlay, const char **textures, int count);  // 0x6475b8
  virtual bool IsDone();                           // 0x6475dc
  virtual void Show();                             // 0x6475e4
  void Update(CGameSystemPointers *systems);       // 0x6475fc
  // A touch closes a busy overlay. Inlined; the name is ours.
  bool IsBusyAfterTouch(bool touched) {
    bool busy = overlay->IsBusy();
    if (touched && busy) {
      overlay->Hide();
      overlay->Stop();
      return false;
    }
    return busy;
  }

private:
  IEveryplayOverlay *overlay;                      // +0x8
  bool shown, loading, open, done;                 // +0x10
  const char **textures;                           // +0x18
  int count;                                       // +0x20
};

CEveryplayPopup::CEveryplayPopup(IEveryplayOverlay *overlay, const char **textures, int count)
    : overlay(overlay), shown(false), loading(false), open(false), done(false), textures(textures), count(count) {}

bool CEveryplayPopup::IsDone() { return done; }

void CEveryplayPopup::Show() {
  shown = true;
  C_GameMusicManager::Instance()->Push();
}

void CEveryplayPopup::Update(CGameSystemPointers *systems) {
  bool touched = systems->input->IsTouch(0, 2);
  if (!IsBusyAfterTouch(touched) && shown) {
    if (!open && !done) {
      for (int i = 0; i < count; i++) UnloadTexture(textures[i]);
      open = true;
      overlay->Prepare();
      overlay->Open();
      loading = false;
      systems->input->Reset();
    } else if (open && !done) {
      bool loaded = true;
      for (int i = 0; i < count; i++) {
        CTexture *texture = systems->textures->GetTexture(textures[i]);
        if (texture) {
          if (loading) {
            loaded = loaded & (*reinterpret_cast<int *>(reinterpret_cast<char *>(texture) + 0x4c) == 3);
          } else {
            LoadTexture(textures[i]);
            loaded = false;
          }
        }
      }
      if (!loading) loading = true;
      if (loaded) {
        done = true;
        C_GameMusicManager::Instance()->Pop();
      }
    }
  }
}
