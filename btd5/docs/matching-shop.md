# Shop screens, tower info and hall of fame (matching notes)

Sources are in `tools/match/src/shop/` and `src/hud/`. All functions are exact except the three under "Not exact".

| File | Class | Exact |
| --- | --- | --- |
| shop/InfoBoxPopUp.cpp | CInfoBoxPopUp | all |
| shop/CurrencyRewardScreen.cpp | CCurrencyRewardScreen | all |
| shop/BuyPopup.cpp, BuyPopupCard.cpp | CBuyPopup, CBuyPopupCard | all |
| shop/ShopItemCard.cpp | CShopItemCard | all |
| shop/TowerInfoScreen.cpp, TowerInfoItem.cpp, TowerUpgradeItem.cpp | the tower almanac | all |
| shop/HallOfFameScreen.cpp | CHallOfFameScreen | all |
| shop/HallOfFameLeaderboardsScreen.cpp | CHallOfFameLeaderboardsScreen | 49 of 51 |
| hud/Card.cpp, CardUpgrades.cpp | CCard, CCardUpgrades | all |
| hud/Deck.cpp | CDeck | 22 of 23 |
| hud/AchievementScrollerItem.cpp, LeaderboardScrollerItem.cpp | rows of the hall of fame | all |

## Rules
- Buy pop-up: the currency is `SBuyPopupData` +0x30 (1 Cash, 2 MM, 3 Tokens, 4 GiftedMM). +0x40 set means the pop-up only
  says OK (button `BuyPopUpOk`) and the price is left out, dimmed to 0.7. A click on a button named `BuyNo` closes it.
  It reports the analytics event `BuyPopup` with `Currency`, `Cost` and `Description`.
- Leaderboards: three boards (`BTD5_Popped`, `BTD5_apopalypse`, `BTD5_deflation`), 25 rows a page, at most 100 kept
  (four pages); scrolling near an end loads the next page.

## Not exact
- 0x66ab70 `OnMiddle` and 0x66b284 `OnScores` (leaderboards): order of instructions, about 1,000 variants tried.
- 0x4e3a60 `CDeck::OnButton`: order of instructions.

## Source hints that gave exact code
- `Vec2(const float &, const float &)` makes float temporaries whose lifetime ends are cleanup scopes: every call after one
  gets its own landing pad. A local declared before such a call does the same; write the expression inline.
- A pad that only resumes before any real cleanup: an unused `std::string` local declared there.
- A `bool` compared with `== 1` (`cmp #1`) was an `unsigned char`.
- An unsigned index (`ldrsw` in the original, `ldr w` in ours): `array[(unsigned)member]`.
- `switch` with cases 1, 2, 3 compares in that order and lays the blocks out 3, 2, 1; an `if` chain does not.
- `size() > 0` gives `cmp end, begin`; `!empty()` gives `cmp begin, end`.
