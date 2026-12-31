// Which friends to challenge, with a score or an achievement. The class names are in the binary, the other names are ours.
// MATCH 0x649470 _GLOBAL__sub_I_FriendSelectionScreen.cpp
// MATCH 0x649afc _ZN22CFriendSelectionScreenC2EP19CGameSystemPointers
// MATCH 0x649bf0 _ZN20SAchievementProgressD2Ev
// MATCH 0x649c04 _ZNSt6__ndk16vectorIP19CFriendScrollerItemNS_9allocatorIS2_EEED2Ev
// MATCH 0x649c1c _ZN22CFriendSelectionScreenD2Ev
// MATCH 0x649e84 _ZThn392_N22CFriendSelectionScreenD1Ev
// MATCH 0x649e8c _ZThn1032_N22CFriendSelectionScreenD1Ev
// MATCH 0x649e94 _ZN22CFriendSelectionScreenD0Ev
// MATCH 0x649eac _ZThn392_N22CFriendSelectionScreenD0Ev
// MATCH 0x649ec8 _ZThn1032_N22CFriendSelectionScreenD0Ev
// MATCH 0x649ee4 _ZN22CFriendSelectionScreen4InitEP11IScreenData
// MATCH 0x64a0e4 _ZN22CFriendSelectionScreen10CreateListEv
// MATCH 0x64b1e8 _ZN22CFriendSelectionScreen11UsePicturesEv
// MATCH 0x64b2b4 _ZN22CFriendSelectionScreen6UninitEv
// MATCH 0x64b2dc _ZN22CFriendSelectionScreen14UpdatePicturesEv
// MATCH 0x64b628 _ZN22CFriendSelectionScreen4DrawEv
// MATCH 0x64b6c8 _ZN22CFriendSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x64be04 _ZThn392_N22CFriendSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x64be0c _ZN22CFriendSelectionScreen11UpdateInputERKf
// MATCH 0x64c044 _ZN22CFriendSelectionScreen10UpdateMoveERKf
// MATCH 0x64c128 _ZN22CFriendSelectionScreen6UpdateERKf
// MATCH 0x64c29c _ZN22CFriendSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x64c2a0 _ZThn1024_N22CFriendSelectionScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x64c2a4 _ZN22CFriendSelectionScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x64c2dc _ZThn1024_N22CFriendSelectionScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x61a9e8 _ZN25CAchievementScoreDelegate6score7Ev
// MATCH 0x61a9ec _ZN25CAchievementScoreDelegate6score8Ev
// MATCH 0x61a9f0 _ZN25CAchievementScoreDelegate6score9Ev
// MATCH 0x61a9f4 _ZN25CAchievementScoreDelegate7score10Ev
// MATCH 0x61a9f8 _ZN25CAchievementScoreDelegate7score11Ev
// MATCH 0x64c314 _ZN25CAchievementScoreDelegate12OnChallengesEv
// MATCH 0x61a9d4 _ZN25CAchievementScoreDelegate10OnLoggedInEv
// MATCH 0x61a9d8 _ZN25CAchievementScoreDelegate11OnLoggedOutEv
// MATCH 0x61a9dc _ZN25CAchievementScoreDelegate9OnFriendsERKNSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE6SScore
// MATCH 0x61a9e0 _ZN25CAchievementScoreDelegate9OnFriendsERKNSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE20SAchievementProgress
// MATCH 0x61a9e4 _ZN25CAchievementScoreDelegate11OnNoFriendsEv
// MATCH 0x61a9fc _ZN25CAchievementScoreDelegate8OnScoresERKNSt6__ndk16vectorI6SScoreNS0_9allocatorIS2_EEEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../coop/popup.h"
#include "../hud/coloured_quad.h"
#include "../hud/dynamic_scroller.h"
#include "../hud/font.h"
#include "../hud/geometry.h"
#include "friend_scroller_item.h"
#include "friend_selection_screen.h"
#include "menu_systems.h"

std::string Shorten(const std::string &text, unsigned length, int where);  // 0x83ca64, "..." at 0 = the start, 1 = the middle
unsigned long HashDJB2(const std::string &text);  // 0x878c78
void LoadTexture(const std::string &name);         // 0x829728
void UnloadTexture(const std::string &name);       // 0x8298d4

class CFriendSelectionScreen : public CPopupScreenBase, public CDynamicScrollerDelegate, public CAchievementScoreDelegate {
public:
  CFriendSelectionScreen(CGameSystemPointers *systems);
  virtual ~CFriendSelectionScreen();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void OnMiddle(CDynamicScroller *scroller, int item);
  virtual void OnTap(CDynamicScroller *scroller, int item);

private:
  void CreateList();
  void UsePictures();
  void UpdatePictures();
  void UpdateMove(const float &dt);

  void *unknown410;                                // never set
  std::vector<CFriendScrollerItem *> items;        // +0x418
  SSpriteInfo *noPicture;                          // +0x430
  CMainButton *send;                               // +0x438
  std::vector<std::string> friends;                // +0x440
  SScore score;                                    // +0x458
  SAchievementProgress achievement;                // +0x4b0
  CDynamicScroller *scroller;                      // +0x4d0
  CSpriteButton *up, *down;                        // +0x4d8
  bool moves;                                      // +0x4e8, to the entry `target`
  int target, lastMiddle;                          // +0x4ec
  bool keepsPictures;                              // +0x4f4
};

CFriendSelectionScreen::CFriendSelectionScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("FriendSelectionScreen", systems), noPicture(0), send(0), scroller(0), up(0), moves(false),
      target(0), lastMiddle(0), keepsPictures(false) {
  flags |= STOPS_INPUT | STOPS_UPDATE;
  down = 0;
}

CFriendSelectionScreen::~CFriendSelectionScreen() {
  if (scroller) {
    delete scroller;
    scroller = 0;
  }
  if (up) {
    delete up;
    up = 0;
  }
  if (down) {
    delete down;
    down = 0;
  }
  if (send) {
    delete send;
    send = 0;
  }
  if (keepsPictures) {
    for (size_t i = 0; i < items.size(); i++) {
      CSprite *picture = items[i]->picture;
      if (picture && picture->texture && picture->texture->name != "shared_sheet") UnloadTexture(picture->texture->name);
    }
  }
  items.clear();
}

void CFriendSelectionScreen::Init(IScreenData *d) {
  CPopupScreenBase::Init(d);
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_44");
  SFriendSelectionScreenData *data = static_cast<SFriendSelectionScreenData *>(d);
  friends = data->friends;
  score = data->score;
  achievement = data->achievement;
  keepsPictures = data->keepsPictures;
  AddCloseButton(0, "");
  CreateList();
  UsePictures();
}

void CFriendSelectionScreen::CreateList() {
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_24");
  noPicture = textures->GetSpriteInfoPtr("shared_sheet", "default_picture_shared");
  if (scroller) {
    delete scroller;
    scroller = 0;
  }
  items.clear();
  scroller = new CDynamicScroller(this, Vec2(CScreen::Instance()->width / 2, content->GetY() + 80 + noPicture->height),
                                  Vec2(CScreen::Instance()->width, 250));
  scroller->snaps = true;
  scroller->SetDirection(Vec2(0, noPicture->height * 1.15f));
  scroller->SetLimit(CDynamicScroller::LIMIT_ITEMS, Vec2(0.5f, 0));
  scroller->wheelPicksItem = true;
  scroller->AddDelegate(this);
  layout.at.y = CScreen::Instance()->height / 2 - 30;
  layout.at.x = 0;
  style.sheet = "newshared";
  style.iconSheet = "achievements";
  style.colour = kColourButton;
  if (friends.empty()) {
    SetTitle(177);
  } else {
    for (size_t i = 0; friends.size() > i; i++) {
      SPlayer player = systems->social->GetFriend(friends[i]);
      if (!player.name.empty()) {
        std::string name = player.name;
        name = Shorten(name, 22, 2);
        CColouredQuad *back = new CColouredQuad(Vec2(noPicture->width / 2.5f, 0), Vec2(240, 30));
        back->SetColour(CColour(23, 14, 14, 128), CColouredQuad::ALL);
        CTextObject *text = 0;
        SetupFontObject(&text, 0, font, Vec2(back->GetScaledWidth() / -2.2f, 0), 1, 0, name, kColourButton);
        CSprite *picture = social->CreatePicture(player.id, textures, files, noPicture->width);
        if (picture) picture->SetX(picture->GetScaledWidth() * -4);
        CSprite *icon = new CSprite(noPicture->width * -4, 0, noPicture, false);
        CFriendScrollerItem *item = new CFriendScrollerItem(
            back, icon, picture, player,
            new CSprite(noPicture->width * 3.2f, 0, textures->GetSpriteInfoPtr("newshared", "newshared_box"), false),
            new CSprite(0, 0, textures->GetSpriteInfoPtr("newshared", "newshared_box_selected"), false), text);
        scroller->Add(item);
        items.push_back(item);
      }
    }
    if (scroller->GetCount())
      SetTitle(176);
    else
      SetTitle(177);
    up = new CSpriteButton(input, "NextFriend", Vec2(0, 0), textures->GetSpriteInfoPtr("shared_sheet", "vertical_scroll_arrow_shared"), true);
    up->AddDelegate(SButtonDelegate(15, SButtonEvent::CLICKED, this));
    up->MoveTo(Vec2(0, noPicture->height * 3.8f));
    up->SetColour((unsigned char)23, (unsigned char)15, (unsigned char)13, (unsigned char)255, 4);
    up->SetParent(content);
    up->SetScaleY(-1);
    down = new CSpriteButton(input, "PrevFriend", Vec2(0, 0), textures->GetSpriteInfoPtr("shared_sheet", "vertical_scroll_arrow_shared"), true);
    down->AddDelegate(SButtonDelegate(15, SButtonEvent::CLICKED, this));
    down->MoveTo(Vec2(0, noPicture->height * -1.2f));
    down->SetColour((unsigned char)23, (unsigned char)15, (unsigned char)13, (unsigned char)255, 4);
    down->SetParent(content);
    send = CreateButton("SendChallenge", "newshared_button_wide", "", systems->loc->GetText(178, 0), Vec2(0, 0));
  }
  scroller->ScrollTo(0);
  Layout();
}

void CFriendSelectionScreen::UsePictures() {
  for (size_t i = 0; i < items.size(); i++) {
    CFriendScrollerItem *item = items[i];
    if (item->isShown && item->picture && item->picture->texture) systems->social->UsePicture(item->picture->texture->name);
  }
  UpdatePictures();
}

void CFriendSelectionScreen::Uninit() {
  CPopupScreenBase::Uninit();
  send = 0;
  scroller = 0;
  up = down = 0;
  input->Reset();
}

// Keeps only the pictures that were used since the last time, and the player's own.
void CFriendSelectionScreen::UpdatePictures() {
  CAchievementScoreInterface *social = systems->social;
  std::string id = social->GetPlayer().id;
  std::string own = StringHelper::Format<unsigned long>("%lu", HashDJB2(id));
  std::map<std::string, int> *pictures = social->GetPictures();
  if (pictures) {
    for (std::map<std::string, int>::iterator i = pictures->begin(); i != pictures->end(); ++i) {
      std::string name = i->first;
      CTexture *texture = textures->GetTexture(name);
      if (texture) {
        if (i->second == 0) {
          if (name != "shared_sheet" && name != own && texture->state == 3) UnloadTexture(name);
        } else {
          if (texture->state == 5 || texture->state == 0) LoadTexture(name);
          i->second = 0;
        }
      }
    }
  }
}

void CFriendSelectionScreen::Draw() {
  CPopupScreenBase::Draw();
  float y = content->GetY() - 66 + noPicture->height;
  SetScissor(0, y, CScreen::Instance()->width, 150);
  scroller->Draw(true);
  ClearScissor();
  if (send) send->Draw(true);
}

void CFriendSelectionScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == up) {
    if (scroller->middle != 0 && !moves) {
      moves = true;
      target = scroller->middle - 1;
    }
  } else if (button == down) {
    if (scroller->middle != scroller->GetCount() - 1 && !moves) {
      moves = true;
      target = scroller->middle + 1;
    }
  } else if (button == closeButton) {
    ClosePopup();
  } else if (button == send) {
    std::vector<std::string> ids;
    for (int i = 0; i < scroller->GetCount(); i++) {
      CFriendScrollerItem *item = static_cast<CFriendScrollerItem *>(scroller->GetItem(i));
      if (item->isChosen) ids.push_back(item->GetPlayer().id);
    }
    bool sent = false;
    if (!achievement.id.empty()) {
      systems->social->ChallengeWithAchievement(ids, achievement, systems->loc->GetText(179, 0));
      sent = true;
    }
    if (!score.board.empty()) {
      systems->social->ChallengeWithScore(ids, score, systems->loc->GetText(180, 0));
      sent = true;
    }
    if (sent) ClosePopup();
  }
}

void CFriendSelectionScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (up) up->UpdateTouches(dt);
  if (down) down->UpdateTouches(dt);
  if (send) send->UpdateTouches(dt);
  if (input->IsTouch(0, HAS_ENDED) && scroller->middle == lastMiddle && !moves &&
      scroller->Contains(input->GetTouchPosition(0, AT_START))) {
    float time = input->GetTouchTime(0, AT_END) - input->GetTouchTime(0, AT_START);
    float speed = (input->GetTouchPosition(0, AT_END).x - input->GetTouchPosition(0, AT_START).x) / time;
    if (speed >= 500) {
      if (scroller->middle > 0) {
        moves = true;
        target = scroller->middle - 1;
      }
    } else if (speed <= -500) {
      if (scroller->middle < scroller->GetCount() - 1) {
        moves = true;
        target = scroller->middle + 1;
      }
    }
  }
  if (scroller) {
    scroller->UpdateInput(dt);
    if (input->IsTouch(0, HAS_ENDED)) {
      for (size_t i = 0; i < items.size(); i++) items[i]->OnTap(input->GetTouchPosition(0, AT_END));
    }
    if (scroller->dragging)
      moves = false;
    else if (scroller->GetCount())
      lastMiddle = scroller->middle;
  }
}

void CFriendSelectionScreen::UpdateMove(const float &dt) {
  if (!scroller) return;
  float offset = scroller->offset;
  float left = scroller->GetItem(target)->GetOffset();
  float by = Clamp(double(left * -5 * dt), double(-Abs(left)), double(Abs(left)));
  scroller->ScrollTo(offset + by);
  scroller->snaps = false;
  scroller->Update(dt);
  scroller->snaps = true;
  if (scroller->middle == target) moves = false;
}

void CFriendSelectionScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (up) {
    if (scroller) {
      up->visible = scroller->middle != 0;
      up->SetDisabled(!up->visible);
    }
    static_cast<CSprite *>(up)->Update(dt);
  }
  if (down) {
    if (scroller) {
      down->visible = scroller->middle != scroller->GetCount() - 1;
      down->SetDisabled(!down->visible);
    }
    static_cast<CSprite *>(down)->Update(dt);
  }
  if (scroller) {
    scroller->SetY(content->GetY() - 48 + noPicture->height);
    if (moves) {
      UpdateMove(dt);
    } else {
      scroller->Update(dt);
      if (send) static_cast<CSprite *>(send)->Update(dt);
    }
  }
  UsePictures();
}

void CFriendSelectionScreen::OnMiddle(CDynamicScroller *, int) {}

void CFriendSelectionScreen::OnTap(CDynamicScroller *, int item) {
  if (item >= 0 && scroller->GetCount()) static_cast<CFriendScrollerItem *>(scroller->GetItem(item))->Toggle();
}
