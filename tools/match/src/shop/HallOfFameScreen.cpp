// CHallOfFameScreen: the achievements, with links to those of Google Play and to the leaderboards.
// MATCH 0x66e4f8 _GLOBAL__sub_I_HallOfFameScreen.cpp
// MATCH 0x66eb84 _ZN17CHallOfFameScreenC2EP19CGameSystemPointers
// MATCH 0x66ec6c _ZN17CHallOfFameScreenD2Ev
// MATCH 0x66ecf0 _ZThn392_N17CHallOfFameScreenD1Ev
// MATCH 0x66ed78 _ZThn1032_N17CHallOfFameScreenD1Ev
// MATCH 0x66ee00 _ZN17CHallOfFameScreenD0Ev
// MATCH 0x66ee8c _ZThn392_N17CHallOfFameScreenD0Ev
// MATCH 0x66ee94 _ZThn1032_N17CHallOfFameScreenD0Ev
// MATCH 0x66ee9c _ZN17CHallOfFameScreen10LoadAssetsEv
// MATCH 0x66f0d4 _ZN17CHallOfFameScreen6UninitEv
// MATCH 0x66f0d8 _ZN17CHallOfFameScreen4InitEP11IScreenData
// MATCH 0x66f78c _ZN17CHallOfFameScreen16AddSocialButtonsEv
// MATCH 0x66fcc4 _ZN17CHallOfFameScreen18CreateAchievementsEv
// MATCH 0x671a94 _ZN17CHallOfFameScreen4GoToENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x671c5c _ZN16SAchievementTextC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_S6_S6_b
// MATCH 0x671d58 _ZN17CHallOfFameScreen4DrawEv
// MATCH 0x671dd4 _ZN17CHallOfFameScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6722fc _ZN17CHallOfFameScreen8ShowHelpEi
// MATCH 0x672790 _ZN17CHallOfFameScreen14ShowChallengesEi
// MATCH 0x672850 _ZN17CHallOfFameScreen16ChallengeFriendsEi
// MATCH 0x6729c0 _ZN17CHallOfFameScreen16ShowLeaderboardsEi
// MATCH 0x672a90 _ZThn392_N17CHallOfFameScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x672a98 _ZN17CHallOfFameScreen11UpdateInputERKf
// MATCH 0x672b68 _ZN17CHallOfFameScreen11UpdateNamesEv
// MATCH 0x672c58 _ZN17CHallOfFameScreen6OnBackEv
// MATCH 0x672d2c _ZN17CHallOfFameScreen6UpdateERKf
// MATCH 0x672ec0 _ZN17CHallOfFameScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x673054 _ZThn1024_N17CHallOfFameScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x67305c _ZN17CHallOfFameScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x673070 _ZThn1024_N17CHallOfFameScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x673084 _ZN17CHallOfFameScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x67315c _ZThn1024_N17CHallOfFameScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x673164 _ZN17CHallOfFameScreen12OnChallengesEv
// MATCH 0x673614 _ZThn1032_N17CHallOfFameScreen12OnChallengesEv
// MATCH 0x67361c _ZN17CHallOfFameScreen9OnFriendsERKNSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE20SAchievementProgress
// MATCH 0x673924 _ZN26SFriendSelectionScreenDataC2ENSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE20SAchievementProgressb
// MATCH 0x673a50 _ZThn1032_N17CHallOfFameScreen9OnFriendsERKNSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE20SAchievementProgress
// MATCH 0x673a58 _ZN17CHallOfFameScreen11OnNoFriendsEv
// MATCH 0x673a64 _ZThn1032_N17CHallOfFameScreen11OnNoFriendsEv
// MATCH 0x673a78 _ZN17CHallOfFameScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x673a84 _ZN17CHallOfFameScreen9OnRefreshEv
// MATCH 0x673aa0 _ZN17CHallOfFameScreen10OnLoggedInEv
// MATCH 0x673bac _ZThn1032_N17CHallOfFameScreen10OnLoggedInEv
// MATCH 0x673bb4 _ZN17CHallOfFameScreen11OnLoggedOutEv
// MATCH 0x673c94 _ZThn1032_N17CHallOfFameScreen11OnLoggedOutEv
// MATCH 0x673c9c _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv17CHallOfFameScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x673d4c _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv17CHallOfFameScreeniEEEEviE6invokeERNS1_15function_bufferEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../bloon/json_wrapper.h"
#include "../bloon/string_helper.h"
#include "../coop/transition_screen.h"
#include "../hud/animation_system.h"
#include "../hud/info_box_pop_up.h"
#include "../hud/logger.h"
#include "achievement_ids.h"
#include "hall_of_fame_screen.h"

extern const CColour kColourButton;                // 0xb8521c

CHallOfFameScreen::CHallOfFameScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("HallOfFameScreen", systems), helpButton(0), achievements(0), leaderboardButton(0), achievementsButton(0),
      challengesButton(0), playIcon(0), friendsButton(0), badge(0), badgeText(0), unknown460(0), unknown468(0),
      isTouched(false), unknown47c(0), middle(0), closesName(false), ignoresTap(false), timeLeft(0), nameTime(2) {
  flags |= STOPS_INPUT;
}

CHallOfFameScreen::~CHallOfFameScreen() { systems->social->RemoveDelegate(this); }

void CHallOfFameScreen::LoadAssets() {
  StartUsingAsset(CAssetBag::TEXTURE, "achievements");
  StartUsingAsset(CAssetBag::TEXTURE, "achievements_background");
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
}

void CHallOfFameScreen::Uninit() { CPopupScreenBase::Uninit(); }

void CHallOfFameScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  unknown1fc = true;
  unknown1fd = true;
  layout.at = Vec2(0, CScreen::Instance()->height / 2 - 30);
  layout.cell = Vec2(150, 80);
  layout.columns = 3;
  style.sheet = "newshared";
  style.iconSheet = "achievements";
  style.colour = kColourButton;
  if (!systems->profile->HasSeenHelp(name)) waitsForHelp = true;
  CSprite *left = AddCornerBehind("achievements_background", "curtains_01", 0, 1, 1, 0);
  CSprite *right = AddCornerBehind("achievements_background", "curtains_01", 1, 1, 1, 1);
  CSprite *leftEnd = new CSprite(0, left->GetScaledHeight(), textures->GetSpriteInfoPtr("achievements_background", "curtains_02"), false);
  leftEnd->SetAnchors(1, 3);
  leftEnd->SetParent(left);
  CSprite *rightEnd = new CSprite(0, right->GetScaledHeight(), textures->GetSpriteInfoPtr("achievements_background", "curtains_02"), false);
  rightEnd->SetAnchors(1, 3);
  rightEnd->SetParent(right);
  SetTitle(192);
  AddCloseButton(0, "");
  helpButton = AddHelpButton(this, "Help");
  AddSocialButtons();
  systems->social->AddDelegate(this);
  spinner = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "loading_spinner.json", true), 0);
  spinner->visible = false;
  spinner->timeline->Loop(false);
  CreateAchievements();
  systems->social->LoadChallenges();
  if (data) {
    GoTo(static_cast<SHallOfFameScreenData *>(data)->achievement);
    delete data;
  }
  timeLeft = nameTime;
  Layout();
  OnMiddle(achievements, achievements->GetMiddle());
}

void CHallOfFameScreen::AddSocialButtons() {
  if (!achievementsButton && systems->social->HasAchievements()) {
    bool loggedIn = social->IsLoggedIn();
    style.iconSheet = "newshared";
    achievementsButton = CreateButtonIn(content, "AchievementsView", "newshared_button_mid", "", "", Vec2(0, 0));
    achievementsButton->MoveTo(
        RoundToInteger(Vec2(-CScreen::Instance()->width / 2 + CScreen::Instance()->height / 6, layout.at.y)));
    style.iconSheet = "achievements";
    playIcon = new CSprite(0, 0, textures->GetSpriteInfoPtr("newshared", loggedIn ? "google_play_achievements" : "google_play_controller"), false);
    playIcon->SetParent(achievementsButton);
  }
  if (systems->social->IsLoggedIn() && systems->social->HasLeaderboards() && !leaderboardButton && systems->deviceInfo->GetConnection() != 0) {
    leaderboardButton = CreateButton("Leaderboard", "newshared_button_wide", "", systems->loc->GetText(394, 0), Vec2(0, 0));
  }
}

void CHallOfFameScreen::CreateAchievements() {
  boost::shared_ptr<CFont> smallStroke = fonts->GetFont("oetztype_22_black_stroke");
  boost::shared_ptr<CFont> titleFont = fonts->GetFont("oetztype_24");
  boost::shared_ptr<CFont> stroke = fonts->GetFont("oetztype_24_black_stroke");
  int height = CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_med_parch.json", true), 0)
                   .GetScaledHeight();
  achievements = new CDeck(this, Vec2(0, 0), Vec2(CScreen::Instance()->unknown44[0], height));
  achievements->AddDelegate(this);
  AddOnTop(achievements, 0, true, true);
  achievements->AddArrows(this);
  achievements->SetCountsClicks(true);
  try {
    CJSONWrapper json(files);
    json_spirit::mObject all = json.ReadObject("Assets/JSON/ScreenDefinitions/MainMenu/HallOfFame.json");
    json_spirit::mArray items;
    JSON_PropertyReader reader;
    reader.SetObject(all);
    reader.Read(items, "Achievements");
    for (unsigned i = 0; i < items.size(); i++) {
      reader.SetArray(items);
      json_spirit::mObject object;
      reader.ReadElement(object, i);
      reader.SetObject(object);
      std::string type, icon, completedIcon, title, textBefore, textAfter;
      bool replayable = false;
      reader.Read(type, "Type");
      reader.Read(icon, "Icon");
      reader.Read(completedIcon, "CompletedIcon");
      std::string key;
      reader.Read(key, "BackupTitle");
      title = systems->loc->GetText(key, 0);
      reader.Read(key, "BackupDescriptionUnAchieved");
      textBefore = systems->loc->GetText(key, 0);
      reader.Read(key, "BackupDescriptionAchieved");
      textAfter = systems->loc->GetText(key, 0);
      reader.Read(replayable, "Replayable");
      const SAchievementId *achievement = FindAchievement(type);
      if (!achievement) {
        Logger::Get().Log("Game/Screens/Generic/Menu/HallOfFameScreen.cpp", "void CHallOfFameScreen::CreateAchievements()", 277,
                          "Unknown achievement info: %s", type.c_str());
      }
      std::string id = achievement->id;
      CCompoundSprite *background =
          new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_large_parch.json", true), 0);
      SCompoundSpriteDef *picture = textures->GetCompoundPtr("Assets/JSON/UILayout/Achievements/" + completedIcon + ".json", false);
      if (!picture) picture = textures->GetCompoundSprite("Assets/JSON/UILayout/Achievements/", completedIcon + ".json", true);
      CCompoundSprite *sprite = new CCompoundSprite(Vec2(0, 0), picture, 0);
      sprite->SetY(sprite->GetScaledHeight() * 0.5f);
      if (systems->profile->GetAchievementProgress(id) < 100) {
        CAchievementScrollerItem *item =
            new CAchievementScrollerItem(sprite, SAchievementText(id, title, textBefore, textAfter, false), title,
                                         systems->profile->GetAchievementProgress(id), titleFont, background, systems, 0, i, stroke);
        item->SetBackText(textBefore, Vec2(0, 0));
        item->button->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, this));
        item->backButton->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, this));
        achievements->Add(item);
      } else {
        CAchievementScrollerItem *item = new CAchievementScrollerItem(
            sprite, SAchievementText(id, title, textBefore, textAfter, false), title, 100, titleFont, background, systems, 0, i, stroke);
        item->SetBackText(textAfter, Vec2(0, 0));
        achievements->Add(item);
      }
    }
  } catch (std::exception &e) {
    Logger::Get().Log("Game/Screens/Generic/Menu/HallOfFameScreen.cpp", "void CHallOfFameScreen::CreateAchievements()", 350, "%s", e.what());
  }
  achievements->ScrollTo(0);
  if ((unsigned)achievements->GetItems().size()) {
    CAchievementScrollerItem *item = static_cast<CAchievementScrollerItem *>(achievements->GetItem(0));
    std::string description;
    SAchievementText text = item->text;
    if (systems->profile->GetAchievementProgress(text.id) < 100) {
      description = text.textBefore;
    } else {
      description = text.textAfter;
    }
    if (friendsButton) {
      SetupFontObject(&badgeText, 0, smallStroke, Vec2(0, 0), 0, 0, "0", kColourButton);
      badgeText->visible = false;
    }
  }
}

void CHallOfFameScreen::GoTo(std::string achievement) {
  for (int i = 0; i < (int)achievements->GetItems().size(); i++) {
    CAchievementScrollerItem *item = static_cast<CAchievementScrollerItem *>(achievements->GetItem(i));
    if (SAchievementText(item->text).id == achievement) achievements->ScrollTo(achievements->offset - item->GetOffset());
  }
}

void CHallOfFameScreen::Draw() {
  CPopupScreenBase::Draw();
  for (size_t i = 0; i < names.size(); i++) names[i]->Draw(true);
  if (badgeText) badgeText->Draw(true);
}

void CHallOfFameScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (achievements) achievements->OnButton(button, event);
  if (button == closeButton) {
    ClosePopup();
  } else if (button == helpButton) {
    HideAllButtons(std::bind1st(std::mem_fun(&CHallOfFameScreen::ShowHelp), this));
  } else if (button == challengesButton) {
    HideAllButtons(std::bind1st(std::mem_fun(&CHallOfFameScreen::ShowChallenges), this));
  } else if (button == friendsButton && !spinner->visible) {
    if (static_cast<CMainButton *>(button)->looksEnabled) {
      HideAllButtons(std::bind1st(std::mem_fun(&CHallOfFameScreen::ChallengeFriends), this));
      spinner->visible = true;
    }
  } else if (button->name == "CardButton") {
    if (!closing) {
      SAchievementText text = static_cast<CAchievementScrollerItem *>(achievements->GetItem(achievements->GetMiddle()))->text;
      SAchievementProgress progress;
      progress.id = text.id;
      progress.value = 100;
      systems->social->ShareAchievement(progress);
      ignoresTap = true;
    }
  } else if (button->name == "InfoButton") {
    if (!closing) OnTap(achievements, achievements->GetMiddle());
  } else if (button == leaderboardButton) {
    HideAllButtons(std::bind1st(std::mem_fun(&CHallOfFameScreen::ShowLeaderboards), this));
  } else if (button == achievementsButton) {
    if (social->HasAchievements()) {
      if (social->IsLoggedIn()) {
        social->ShowAchievements();
      } else {
        social->LogIn(true);
      }
    }
  }
}

void CHallOfFameScreen::ShowHelp(int) {
  CSprite *left = new CSprite(0, 0, textures->GetSpriteInfoPtr("achievements", "trophy_01"), false);
  left->MoveTo(Vec2(0, 130));
  left->SetScale(Vec2(0.5f, 0.5f));
  left->SetAnchors(0, 4);
  CSprite *middle = new CSprite(0, 0, textures->GetSpriteInfoPtr("achievements", "trophy_03"), false);
  middle->SetParent(left);
  middle->MoveTo(Vec2(left->halfSize.x + middle->halfSize.x + 2, 0));
  middle->SetAnchors(0, 4);
  CSprite *right = new CSprite(0, 0, textures->GetSpriteInfoPtr("achievements", "trophy_02"), false);
  right->SetParent(middle);
  right->MoveTo(Vec2(middle->halfSize.x + right->halfSize.x + 5, 0));
  right->SetAnchors(0, 4);
  left->SetX(-50);
  SInfoBoxPopUpData data;
  data.title = 80;
  data.text = 81;
  data.icon = left;
  Add(CreateScreen("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
  input->Reset();
}

void CHallOfFameScreen::ShowChallenges(int) {
  SChallengeSelectionScreenData data(true);
  Add(CreateScreen("ChallengeSelectionScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CHallOfFameScreen::ChallengeFriends(int) {
  SAchievementText text = static_cast<CAchievementScrollerItem *>(achievements->GetItem(achievements->GetMiddle()))->text;
  SAchievementProgress progress;
  progress.id = text.id;
  progress.value = 100;
  systems->social->LoadFriends(progress);
}

void CHallOfFameScreen::ShowLeaderboards(int) {
  STransitionScreenData data;
  Add(CreateScreen("HallOfFameLeaderboards", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CHallOfFameScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  helpButton->UpdateTouches(dt);
  if (leaderboardButton) leaderboardButton->UpdateTouches(dt);
  if (achievementsButton) achievementsButton->UpdateTouches(dt);
  if (challengesButton) challengesButton->UpdateTouches(dt);
  if (friendsButton) friendsButton->UpdateTouches(dt);
  if (achievements) {
    if (achievements->IsDragged()) {
      isTouched = false;
      UpdateNames();
    } else if ((unsigned)achievements->GetItems().size()) {
      middle = achievements->GetMiddle();
    }
  }
}

void CHallOfFameScreen::UpdateNames() {
  if (timeLeft <= 0 && closesName) {
    closesName = false;
    timeLeft = nameTime;
    for (size_t i = 0; i < names.size(); i++) names[i]->Close();
  } else {
    for (size_t i = 0; i < names.size(); i++) {
      if (i == (unsigned)achievements->GetMiddle()) {
        if (closesName && names[i]->IsHidden()) names[i]->Open();
      } else if (names[i]->IsShown()) {
        names[i]->Close();
      }
    }
  }
}

void CHallOfFameScreen::OnBack() {
  CBaseScreen::OnBack();
  if (!children.empty()) return;
  CBaseScreen *loading = screens->FindAny("LoadingScreen");
  if (!loading && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CHallOfFameScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 6 && !systems->profile->HasSeenHelp(name)) {
    systems->profile->SetSeenHelp(name, true);
    systems->profile->Save(files, true, true);
    ShowHelp(0);
  }
  static_cast<CSprite *>(helpButton)->Update(dt);
  for (size_t i = 0; i < names.size(); i++) names[i]->Update(dt);
  spinner->Update(dt);
  if (leaderboardButton) static_cast<CSprite *>(leaderboardButton)->Update(dt);
  if (achievementsButton) static_cast<CSprite *>(achievementsButton)->Update(dt);
  if (challengesButton) static_cast<CSprite *>(challengesButton)->Update(dt);
  if (friendsButton) static_cast<CSprite *>(friendsButton)->Update(dt);
  if (!social->HasPictures()) social->LoadPictures();
  if (closesName) timeLeft -= dt;
  UpdateNames();
}

void CHallOfFameScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item < 0) return;
  static_cast<CDeck *>(scroller)->DisableButtons(true);
  if (scroller->visible && !static_cast<CDeck *>(scroller)->IsBusy()) static_cast<CCard *>(scroller->GetItem(item))->DisableButtons(false);
  if ((unsigned)achievements->GetItems().size()) {
    SAchievementText text = static_cast<CAchievementScrollerItem *>(achievements->GetItem(item))->text;
    float progress = systems->profile->GetAchievementProgress(text.id);
    if (!(progress >= 100) && !text.replayable) {
      if (friendsButton) friendsButton->SetLooksEnabled(false);
    } else {
      if (friendsButton) friendsButton->SetLooksEnabled(true);
    }
  }
  UpdateNames();
}

void CHallOfFameScreen::OnTouch(CDynamicScroller *scroller, int item) {
  if (scroller->animating) ignoresTap = true;
}

void CHallOfFameScreen::OnTap(CDynamicScroller *scroller, int item) {
  CAchievementScrollerItem *card = static_cast<CAchievementScrollerItem *>(achievements->GetItem(achievements->GetMiddle()));
  if (card && achievements->GetMiddle() == item) {
    if (card->IsBusy()) return;
    if (ignoresTap) {
      ignoresTap = false;
      return;
    }
    card->Turn();
    return;
  }
  if (achievements->GetMiddle() == item && !isTouched) {
    if (names[item]->IsHidden()) {
      names[item]->Open();
      closesName = true;
      timeLeft = nameTime;
    } else {
      names[item]->Close();
      closesName = false;
    }
  }
  UpdateNames();
}

void CHallOfFameScreen::OnChallenges() {
  if (badge) {
    delete badge;
    badge = 0;
  }
  if (systems->social->GetChallenges().size() > 0 && challengesButton) {
    badge = new CSprite(challengesButton->halfSize.x + -10, challengesButton->halfSize.y / -3,
                        textures->GetSpriteInfoPtr("achievements", "notification_icon"), false);
    badge->SetParent(challengesButton);
    badgeText->visible = true;
    std::string count;
    if (systems->social->GetChallenges().size() >= 100) {
      count = "99";
    } else {
      count = StringHelper::Format("%d", systems->social->GetChallenges().size());
    }
    UpdateTextObject(badgeText, count.c_str());
    badgeText->SetParent(badge);
    badgeText->SetColour(kColourButton, 0);
  }
}

void CHallOfFameScreen::OnFriends(const std::vector<std::string> &friends, SAchievementProgress a) {
  spinner->visible = false;
  SFriendSelectionScreenData data(friends, a, true);
  Add(CreateScreen("FriendSelectionScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CHallOfFameScreen::OnNoFriends() {
  spinner->visible = false;
  ShowAllButtons();
}

void CHallOfFameScreen::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}

void CHallOfFameScreen::OnRefresh() {
  achievements->Refresh();
  CPopupScreenBase::OnRefresh();
}

void CHallOfFameScreen::OnLoggedIn() {
  if (achievementsButton) playIcon->SetSprite(textures->GetSpriteInfoPtr("newshared", "google_play_achievements"), true);
}

void CHallOfFameScreen::OnLoggedOut() {
  if (achievementsButton) playIcon->SetSprite(textures->GetSpriteInfoPtr("newshared", "google_play_controller"), true);
}
