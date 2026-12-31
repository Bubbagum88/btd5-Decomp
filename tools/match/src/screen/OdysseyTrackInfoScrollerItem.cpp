// One map of an odyssey path on the path selection screen: the island with the map's picture, the trail to the next
// one and the ship (COdysseyTrackInfoScrollerItem, its name is in the binary; most member names are ours).
// MATCH 0x50a4c0 _ZN29COdysseyTrackInfoScrollerItemC2EP14CScreenSystemsP7CSprite4Vec2
// MATCH 0x50a59c _ZN29COdysseyTrackInfoScrollerItemC2EP14CScreenSystemsRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEESA_4Vec2
// MATCH 0x50a6c8 _ZN29COdysseyTrackInfoScrollerItem4InitEP19CGameSystemPointers
// MATCH 0x50af2c _ZN29COdysseyTrackInfoScrollerItemD2Ev
// MATCH 0x50af7c _ZN29COdysseyTrackInfoScrollerItemD0Ev
// MATCH 0x50afd4 _ZN29COdysseyTrackInfoScrollerItem7SetNameEN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEE
// MATCH 0x50b108 _ZN29COdysseyTrackInfoScrollerItem8SetPrizeEN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEE
// MATCH 0x50b23c _ZN29COdysseyTrackInfoScrollerItem4DrawEi
// MATCH 0x50b44c _ZNK29COdysseyTrackInfoScrollerItem10IsArrivingEv
// MATCH 0x50b4a8 _ZN29COdysseyTrackInfoScrollerItem10DrawLabelsEv
// MATCH 0x50b58c _ZN29COdysseyTrackInfoScrollerItem6UpdateERKf
// MATCH 0x50b684 _ZN29COdysseyTrackInfoScrollerItem11ShowArrivedEb
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"

// What the screens give their parts; only the first member is used here.
class CScreenSystems {
public:
  CTextureManager *textures;
  void *unused8[8];
  CTransitions *transitions;                       // +0x48
};

void SetScissor(float x, float y, float width, float height);  // 0x8299ac, names are guesses
void ClearScissor();                                           // 0x829a50

static inline bool IsAfter(float mark, float time) { return time > mark; }

class COdysseyTrackInfoScrollerItem : public CBaseScrollerItem {
public:
  COdysseyTrackInfoScrollerItem(CScreenSystems *systems, CSprite *thumbnail, Vec2 position);
  COdysseyTrackInfoScrollerItem(CScreenSystems *systems, const std::string &folder, const std::string &file,
                                Vec2 position);
  virtual ~COdysseyTrackInfoScrollerItem();
  virtual void Draw(int layer);
  virtual void Update(const float &dt);
  void Init(CGameSystemPointers *game);            // 0x50a6c8
  void SetName(boost::shared_ptr<CFont> font, const std::string &name);    // 0x50afd4, names are guesses
  void SetPrize(boost::shared_ptr<CFont> font, const std::string &text);    // 0x50b108
  bool IsArriving() const;                         // 0x50b44c
  void DrawLabels();                               // 0x50b4a8
  float ShowArrived(bool now);                     // 0x50b684

  // The glow and the ship are seen once the ship is in: its own animation over, the end one more than half done.
  bool HasArrived() const {
    return (!ship || !ship->timeline->state) &&
           (!end || !end->timeline->state || IsAfter((end->timeline->length - 0.0001f) * 0.5f, end->timeline->time));
  }

  CBuildingName *extra, *badge;                    // +0xe8, the map's name and its prize, owned
  CBasePositionableObject *holder;                 // +0xf8, everything stands on it
  CSprite *island;                                 // +0x100
  CSprite *picture;                                // +0x108
  CCompoundSprite *end;                            // +0x110, the picture of the last one
  CCompoundSprite *trail, *ship, *glow;            // +0x118
  CSprite *tick;                                   // +0x130
  bool clips;                                      // +0x138, to the list
  bool isCurrent, isDone, isFirst, isLast, isSecondLast, isSailing;  // +0x139
  Vec2 clipMargin;                                 // +0x140
  Vec2 at;                                         // +0x148
  CScreenSystems *systems;                         // +0x150
};

COdysseyTrackInfoScrollerItem::COdysseyTrackInfoScrollerItem(CScreenSystems *systems, CSprite *thumbnail, Vec2 position)
    : extra(NULL), badge(NULL), holder(NULL), island(NULL), picture(thumbnail), end(NULL), trail(NULL), tick(NULL),
      clips(false), isCurrent(false), isDone(false), isFirst(false), isLast(false), isSecondLast(false),
      isSailing(false), clipMargin(0, 0), at(0, 0), systems(systems) {
  at = position;
  holder = new CBasePositionableObject();
  holder->SetPosition(at);
  holder->SetParent(this);
  if (picture) picture->SetParent(holder);
}

COdysseyTrackInfoScrollerItem::COdysseyTrackInfoScrollerItem(CScreenSystems *systems, const std::string &folder,
                                                             const std::string &file, Vec2 position)
    : extra(NULL), badge(NULL), holder(NULL), island(NULL), trail(NULL), tick(NULL),
      clips(false), isCurrent(false), isDone(false), isFirst(false), isLast(false), isSecondLast(false),
      isSailing(false), clipMargin(0, 0), at(0, 0), systems(systems) {
  picture = end = new CCompoundSprite(Vec2(0, 0), systems->textures->GetCompoundSprite(folder, file, true), NULL);
  at = position;
  holder = new CBasePositionableObject();
  holder->SetPosition(at);
  holder->SetParent(this);
  if (picture) picture->SetParent(holder);
}

void COdysseyTrackInfoScrollerItem::Init(CGameSystemPointers *game) {
  isFirst = index == 0;
  isLast = index == scroller->GetCount() - 1;
  isSecondLast = index == scroller->GetCount() - 2;
  float width = picture->GetScaledWidth();
  if (isLast) {
    island = NULL;
    end->SetPosition(80, -at.y);
  } else {
    picture->MoveZ(-4);
    island = new CSprite(Vec2(0, 0), game->textures->GetSpriteInfoPtr("odyssey_assets", "odyssey_map_island"), false);
    island->SetParent(holder);
    if (isSecondLast) {
      trail = new CCompoundSprite(Vec2(0, -5),
                                  game->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/",
                                                                    "odyssey_island_trail_end.json", true),
                                  NULL);
      trail->SetParent(holder);
    } else {
      trail = new CCompoundSprite(Vec2(0, 0),
                                  game->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/",
                                                                    "odyssey_island_trail.json", true),
                                  NULL);
      trail->SetParent(holder);
    }
    if (at.y < 0) trail->SetScale(1, -1);
    trail->SetPosition(0, 0);
  }
  tick = new CSprite(Vec2((int)width / 2, picture->half.y),
                     game->textures->GetSpriteInfoPtr("odyssey_assets", "odyssey_tick"), false);
  tick->SetParent(holder);
  int offset = (int)(picture->GetScaledHeight() * 0.25f);
  if (at.y < 0) offset = -offset;
  if (isFirst) {
    ship = new CCompoundSprite(Vec2(picture->GetScaledWidth() * -2, 0),
                               game->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/",
                                                                 "odyssey_ship_start.json", true),
                               NULL);
    ship->SetParent(holder);
  } else if (isLast) {
    ship = new CCompoundSprite(Vec2(80 - at.x, -offset),
                               game->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/",
                                                                 "odyssey_ship_move_end.json", true),
                               NULL);
    ship->SetParent(holder);
  } else {
    ship = new CCompoundSprite(Vec2(6, offset),
                               game->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/",
                                                                 "odyssey_ship_move_2.json", true),
                               NULL);
    ship->SetParent(holder);
  }
  glow = new CCompoundSprite(Vec2(0, offset),
                             game->textures->GetCompoundSprite("Assets/JSON/UILayout/Odyssey Mode/",
                                                               "odyssey_map_glow.json", true),
                             NULL);
  glow->SetParent(holder);
  glow->timeline->Loop(false);
  if (at.y > 0) ship->SetScale(1, -1);
}

COdysseyTrackInfoScrollerItem::~COdysseyTrackInfoScrollerItem() {
  if (extra) {
    delete extra;
    extra = NULL;
  }
  if (badge) {
    delete badge;
    badge = NULL;
  }
}

void COdysseyTrackInfoScrollerItem::Draw(int layer) {
  vf41(0);
  holder->vf41(0);
  if (isShown && picture) {
    if (clips) {
      Vec3 p = scroller->GetTotalPosition();
      float x = p.x - scroller->half.x + clipMargin.x;
      float y = p.y - scroller->half.y + clipMargin.x;
      float width = scroller->GetScaledWidth() - clipMargin.x * 2;
      SetScissor(x, y, width, scroller->GetScaledHeight() - clipMargin.y * 2);
    }
    if (island && isLast) island->Draw(1);
    if (isCurrent && (!ship || !ship->timeline->state) &&
        (!end || !end->timeline->state || IsAfter((end->timeline->length - 0.0001f) * 0.5f, end->timeline->time)) && !isLast && glow) glow->Draw(1);
    if (end)
      end->Draw(layer & 1);
    else
      picture->Draw(layer & 1);
    if (trail) trail->Draw(1);
    if (island && !isLast) island->Draw(1);
    if (isDone) tick->Draw(1);
    if (isCurrent && isSailing) ship->Draw(1);
    if (clips) ClearScissor();
  }
}

void COdysseyTrackInfoScrollerItem::Update(const float &dt) {
  if (ship->timeline->state) ship->UpdateAll(dt);
  if (isCurrent && HasArrived() && glow) glow->UpdateAll(dt);
  if (end) end->UpdateAll(dt);
  if (extra) extra->Update(dt);
  if (badge) badge->Update(dt);
}

void COdysseyTrackInfoScrollerItem::SetName(boost::shared_ptr<CFont> font, const std::string &name) {
  if (extra) {
    delete extra;
    extra = NULL;
  }
  extra = new CBuildingName(font, systems->transitions, 0);
  extra->SetPosition(0, -30);
  extra->SetParent(ship->parent);
  extra->SetName(name);
  extra->HideLetters();
}

void COdysseyTrackInfoScrollerItem::SetPrize(boost::shared_ptr<CFont> font, const std::string &text) {
  if (badge) {
    delete badge;
    badge = NULL;
  }
  badge = new CBuildingName(font, systems->transitions, 0);
  badge->SetPosition(0, 30);
  badge->SetParent(ship->parent);
  badge->SetName(text);
  badge->HideLetters();
}

bool COdysseyTrackInfoScrollerItem::IsArriving() const {
  if (ship && ship->timeline->state) return true;
  if (end && end->timeline->state && !IsAfter((end->timeline->length - 0.0001f) * 0.5f, end->timeline->time))
    return true;
  return false;
}

void COdysseyTrackInfoScrollerItem::DrawLabels() {
  if (isShown && picture) {
    if (clips) {
      Vec3 p = scroller->GetTotalPosition();
      float x = p.x - scroller->half.x + clipMargin.x;
      float y = p.y - scroller->half.y + clipMargin.x;
      float width = scroller->GetScaledWidth() - clipMargin.x * 2;
      SetScissor(x, y, width, scroller->GetScaledHeight() - clipMargin.y * 2);
    }
    if (extra) extra->Draw(1);
    if (badge) badge->Draw(1);
    if (clips) ClearScissor();
  }
}

float COdysseyTrackInfoScrollerItem::ShowArrived(bool now) {
  if (!end) return 0;
  float time = end->timeline->length - 0.0001f;
  if (now)
    end->timeline->SetTime(time, false);
  else
    end->timeline->SetStart(time);
  return time;
}
