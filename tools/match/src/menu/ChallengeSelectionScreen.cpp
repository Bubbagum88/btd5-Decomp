// CChallengeSelectionScreen: the challenges of friends, one card at a time. The class names are in the binary, the member
// and helper names are ours. Filling the list (0x61858c) isn't written yet.
// MATCH 0x617b20 _GLOBAL__sub_I_ChallengeSelectionScreen.cpp
// MATCH 0x61829c _ZNSt6__ndk16vectorIP22CChallengeScrollerItemNS_9allocatorIS2_EEED2Ev
// NEAR  0x6182b4 _ZN25CChallengeSelectionScreenD2Ev
// MATCH 0x618438 _ZThn392_N25CChallengeSelectionScreenD1Ev
// MATCH 0x618440 _ZThn1032_N25CChallengeSelectionScreenD1Ev
// MATCH 0x618448 _ZN25CChallengeSelectionScreenD0Ev
// MATCH 0x618460 _ZThn392_N25CChallengeSelectionScreenD0Ev
// MATCH 0x61847c _ZThn1032_N25CChallengeSelectionScreenD0Ev
// MATCH 0x618498 _ZN25CChallengeSelectionScreen4InitEP11IScreenData
// MATCH 0x6196d8 _ZN25CChallengeSelectionScreen6UninitEv
// MATCH 0x619958 _ZN25CChallengeSelectionScreen14UpdatePicturesEv
// MATCH 0x619a24 _ZN25CChallengeSelectionScreen15LoadNewPicturesEv
// MATCH 0x619d70 _ZN25CChallengeSelectionScreen4DrawEv
// MATCH 0x619dec _ZN25CChallengeSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x619e84 _ZThn392_N25CChallengeSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x619f20 _ZN25CChallengeSelectionScreen11UpdateInputERKf
// MATCH 0x61a0e4 _ZN25CChallengeSelectionScreen12MoveToTargetERKf
// MATCH 0x61a1c8 _ZN25CChallengeSelectionScreen6UpdateERKf
// MATCH 0x61a320 _ZN25CChallengeSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x61a324 _ZThn1024_N25CChallengeSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x61a328 _ZN25CChallengeSelectionScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x61a9a0 _ZN25CChallengeSelectionScreen12OnChallengesEv
// MATCH 0x61a9b8 _ZThn1032_N25CChallengeSelectionScreen12OnChallengesEv
// MATCH 0x61a9d4 _ZN25CAchievementScoreDelegate10OnLoggedInEv
// MATCH 0x61a9d8 _ZN25CAchievementScoreDelegate11OnLoggedOutEv
// MATCH 0x61a9dc _ZN25CAchievementScoreDelegate9OnFriendsERKNSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE6SScore
// MATCH 0x61a9e0 _ZN25CAchievementScoreDelegate9OnFriendsERKNSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE20SAchievementProgress
// MATCH 0x61a9e4 _ZN25CAchievementScoreDelegate11OnNoFriendsEv
// MATCH 0x61a9e8 _ZN25CAchievementScoreDelegate6score7Ev
// MATCH 0x61a9ec _ZN25CAchievementScoreDelegate6score8Ev
// MATCH 0x61a9f0 _ZN25CAchievementScoreDelegate6score9Ev
// MATCH 0x61a9f4 _ZN25CAchievementScoreDelegate7score10Ev
// MATCH 0x61a9f8 _ZN25CAchievementScoreDelegate7score11Ev
// MATCH 0x61a9fc _ZN25CAchievementScoreDelegate8OnScoresERKNSt6__ndk16vectorI6SScoreNS0_9allocatorIS2_EEEE
// MATCH 0x61aa54 _ZN11CBaseScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../bloon/string_helper.h"
#include "../coop/popup.h"
#include "../hud/dynamic_scroller.h"
#include "../hud/math_helper.h"
#include "../hud/renderable.h"
#include "../hud/screen.h"
#include "../hud/sprite.h"
#include "../hud/sprite_button.h"
#include "../shop/hall_of_fame_leaderboards_screen.h"
#include "../shop/hall_of_fame_screen.h"
#include "friend_selection_screen.h"
#include "../coop/transition_screen.h"

// The head of a texture, as far as used.
struct SPictureSheet {
  char pad0[0x18];
  std::string name;                                // +0x18
};

void UnloadTexture(const std::string &name);      // 0x8298d4
void LoadTexture(const std::string &name);        // 0x829728
unsigned long HashDJB2(const std::string &text);  // 0x878c78

CBaseScreen *GetScreenForParadigm(const std::string &name, int device, CGameSystemPointers *systems);  // 0x59bfd8

class CChallengeScrollerItem : public CBaseScrollerItem {
public:
  SChallenge GetChallenge() const { return challenge; }  // name is a guess
  char pade8[0xf0 - 0xe8];
  SChallenge challenge;                            // +0xf0
  char pad190[0x198 - 0x190];
  CSprite *picture;                                // +0x198
};

class CChallengeSelectionScreen : public CPopupScreenBase, public CDynamicScrollerDelegate, public CAchievementScoreDelegate {
public:
  virtual ~CChallengeSelectionScreen();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void OnChallenges();
  virtual void OnMiddle(CDynamicScroller *s, int item) {}
  virtual void OnTap(CDynamicScroller *s, int item);

private:
  void FillList();                                 // 0x61858c, name is a guess
  void UpdatePictures();                           // 0x619958, name is a guess
  void LoadNewPictures();                          // 0x619a24, name is a guess
  void MoveToTarget(const float &dt);              // 0x61a0e4, name is a guess

  SSpriteInfo *card;                               // +0x410, name is a guess
  CDynamicScroller *scroller;                      // +0x418
  CSpriteButton *previous, *next;                  // +0x420
  bool moving;                                     // +0x430
  int target, current;                             // +0x434, entries
  std::vector<CChallengeScrollerItem *> items;     // +0x440
  bool keepsPictures;                              // +0x458, name is a guess
};

CChallengeSelectionScreen::~CChallengeSelectionScreen() {
  systems->social->RemoveDelegate(this);
  if (keepsPictures) {
    for (size_t i = 0; i < items.size(); i++) {
      CSprite *picture = items[i]->picture;
      if (picture && picture->texture) {
        if (reinterpret_cast<SPictureSheet *>(picture->texture)->name != "shared_sheet")
          UnloadTexture(reinterpret_cast<SPictureSheet *>(picture->texture)->name);
      }
    }
  }
  items.clear();
  if (scroller != NULL) {
    delete scroller;
    scroller = NULL;
  }
  if (previous != NULL) {
    delete previous;
    previous = NULL;
  }
  if (next != NULL) {
    delete next;
    next = NULL;
  }
}

void CChallengeSelectionScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  keepsPictures = static_cast<SChallengeSelectionScreenData *>(data)->unknown8;
  AddCloseButton(0, "");
  FillList();
  systems->social->AddDelegate(this);
}

void CChallengeSelectionScreen::Uninit() {
  CPopupScreenBase::Uninit();
  scroller = NULL;
  previous = NULL;
  next = NULL;
  input->Reset();
}

void CChallengeSelectionScreen::UpdatePictures() {
  for (size_t i = 0; i < items.size(); i++) {
    CChallengeScrollerItem *item = items[i];
    if (item->isShown && item->picture && item->picture->texture)
      systems->social->UsePicture(reinterpret_cast<SPictureSheet *>(item->picture->texture)->name);
  }
  LoadNewPictures();
}

void CChallengeSelectionScreen::OnTap(CDynamicScroller *s, int item) {
  if ((int)s->items.size() > 0 && popupState == 2) {
    CChallengeScrollerItem *picked = static_cast<CChallengeScrollerItem *>(scroller->GetItem(item));
    SChallenge challenge = picked->GetChallenge();
    CScreenManager *root = systems->screens;
    CHallOfFameScreen *hall = static_cast<CHallOfFameScreen *>(root->Find("HallOfFameScreen"));
    if (challenge.unknown98) {
      if (hall) {
        hall->GoTo(picked->GetChallenge().unknown0);
        ClosePopup();
      } else {
        STransitionScreenData data;
        SHallOfFameScreenData *info = new SHallOfFameScreenData(picked->GetChallenge().unknown0);
        data.data = info;
        data.screen = GetScreenForParadigm("HallOfFameScreen", CScreen::Instance()->device, systems);
        screens->Add(new CTransitionScreen(systems), &data, 5.0f, 0);
        ClosePopup();
      }
    } else {
      CHallOfFameLeaderboardsScreen *boards =
          static_cast<CHallOfFameLeaderboardsScreen *>(root->Find("HallOfFameLeaderboards"));
      if (boards) {
        boards->ShowFriends();
        ClosePopup();
      } else if (hall) {
        SHallOfFameLeaderboardScreenData data(true);
        hall->Add(GetScreenForParadigm("HallOfFameLeaderboards", CScreen::Instance()->device, systems), &data, -1.0f, 0);
        unknown208 = false;
        Close();
        ClosePopup();
      } else {
        STransitionScreenData data;
        data.data = new SHallOfFameLeaderboardScreenData(true);
        data.screen = GetScreenForParadigm("HallOfFameLeaderboards", CScreen::Instance()->device, systems);
        screens->Add(new CTransitionScreen(systems), &data, -1.0f, 0);
        ClosePopup();
      }
    }
  }
}

void CChallengeSelectionScreen::LoadNewPictures() {
  CAchievementScoreInterface *social = systems->social;
  std::string id = social->GetPlayer().id;
  std::string own = StringHelper::Format<unsigned long>("%lu", HashDJB2(id));
  if (std::map<std::string, int> *pictures = social->GetPictures()) {
    for (std::map<std::string, int>::iterator i = pictures->begin(); i != pictures->end(); ++i) {
      std::string name = i->first;
      if (CTexture *texture = textures->GetTexture(name)) {
        if (i->second) {
          if (texture->state == 5 || texture->state == 0) LoadTexture(name);
          i->second = 0;
        } else if (name != "shared_sheet" && name != own && texture->state == 3) {
          UnloadTexture(name);
        }
      }
    }
  }
}

void CChallengeSelectionScreen::Draw() {
  CPopupScreenBase::Draw();
  float y = content->GetY() + -66.0f + card->height;
  SetScissor(0, y, CScreen::Instance()->width, 150);
  scroller->Draw(true);
  ClearScissor();
}

void CChallengeSelectionScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == previous) {
    if (scroller->GetMiddle() != 0 && !moving) {
      moving = true;
      target = scroller->GetMiddle() - 1;
    }
  } else if (button == next) {
    if (scroller->GetMiddle() != scroller->GetCount() - 1 && !moving) {
      moving = true;
      target = scroller->GetMiddle() + 1;
    }
  } else if (button == closeButton) {
    ClosePopup();
  }
}

void CChallengeSelectionScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (previous != NULL) previous->UpdateTouches(dt);
  if (next != NULL) next->UpdateTouches(dt);
  if (input->IsTouch(0, 8) && scroller->GetMiddle() == current && !moving && scroller->Contains(input->GetTouchPosition(0, 0))) {
    float time = input->GetTouchTime(0, 3) - input->GetTouchTime(0, 0);
    float speed = (input->GetTouchPosition(0, 3).x - input->GetTouchPosition(0, 0).x) / time;
    if (speed >= 500) {
      if (scroller->GetMiddle() > 0) {
        moving = true;
        target = scroller->GetMiddle() - 1;
      }
    } else if (speed <= -500 && scroller->GetMiddle() < scroller->GetCount() - 1) {
      moving = true;
      target = scroller->GetMiddle() + 1;
    }
  }
  if (scroller != NULL) {
    scroller->UpdateInput(dt);
    if (scroller->dragging) {
      moving = false;
    } else if (scroller->GetCount() != 0) {
      current = scroller->GetMiddle();
    }
  }
}

void CChallengeSelectionScreen::MoveToTarget(const float &dt) {
  if (scroller == NULL) return;
  float from = scroller->offset;
  float offset = scroller->GetItem(target)->GetOffset();
  float by = Clamp((double)(offset * -5 * dt), (double)-Abs(offset), (double)Abs(offset));
  scroller->ScrollTo(from + by);
  scroller->snaps = false;
  scroller->Update(dt);
  scroller->snaps = true;
  if (scroller->GetMiddle() == target) moving = false;
}

void CChallengeSelectionScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (previous != NULL) {
    if (scroller != NULL) {
      previous->visible = scroller->GetMiddle() != 0;
      previous->SetDisabled(!previous->visible);
    }
    static_cast<CSprite *>(previous)->Update(dt);
  }
  if (next != NULL) {
    if (scroller != NULL) {
      next->visible = scroller->GetMiddle() != scroller->GetCount() - 1;
      next->SetDisabled(!next->visible);
    }
    static_cast<CSprite *>(next)->Update(dt);
  }
  if (scroller != NULL) {
    scroller->SetY(content->GetY() + -48.0f + card->height);
    if (moving) {
      MoveToTarget(dt);
    } else {
      scroller->Update(dt);
    }
  }
  UpdatePictures();
}

void CChallengeSelectionScreen::OnChallenges() {
  FillList();
  UpdatePictures();
}
