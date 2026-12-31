# Shop screens, tower info and hall of fame (matching notes)

Sources are in `tools/match/src/shop/` and `src/hud/`. All functions are exact except those under "Not exact".

| File | Class | Exact |
| --- | --- | --- |
| shop/InfoBoxPopUp.cpp | CInfoBoxPopUp | all |
| shop/CurrencyRewardScreen.cpp | CCurrencyRewardScreen | all |
| shop/BuyPopup.cpp, BuyPopupCard.cpp | CBuyPopup, CBuyPopupCard | all |
| shop/ShopItemCard.cpp | CShopItemCard | all |
| shop/TowerInfoScreen.cpp, TowerInfoItem.cpp, TowerUpgradeItem.cpp | the tower almanac | all |
| shop/ShopPopUp.cpp | CShopPopUp, CShopPopUpButton | all written ones but one |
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

- Shop pop-up: the data's `kind` is 0 Monkey Money, 1 tokens, 2 cash and lives. Store products are only bought when the
  store state is 4. The setting `settings.disabledStoreProducts` hides products. Cash costs Monkey Money and gives 10,000
  cash; lives give 200 lives.

- Money and token pages: the products are `Premiums` in `ScreenDefinitions/MainMenu/PremiumShop.json`, by `ProductType`
  (`MonkeyMoney` or `Token`). A block named after the store (`gplay`) can replace `BackupPrice`. The amount shown is the
  total times multiplier 101 (money) or 111 (tokens); with 101 at 2 or more a line of text 421 is added. A sale of kind 113
  lists product types, which then use the product `<Type>Sale` and show the old price struck through. A product without
  `ActiveIfNoSKU` shows only when the server's `disabledStoreProducts` setting was read. With more than four products only
  those flagged at +0x3b0 get a place.

## Not exact
- 0x66ab70 `OnMiddle` and 0x66b284 `OnScores` (leaderboards): order of instructions, about 1,000 variants tried.
- 0x4e3a60 `CDeck::OnButton`: order of instructions.
- 0x6be910 `CShopPopUp::ShowBuyPopup`: one stack slot number (2 words).
- 0x6b73b0 `CShopPopUp::CreateCashDisplay`: written and behaves the same as far as read, 12 bytes short (stack slots).
- 0x6b8ccc `CShopPopUp::CreateMonkeyMoneyDisplay` and 0x6bc02c `CShopPopUp::CreateTokenDisplay`: written, the same calls,
  152 and 156 bytes short. Behaviour is read from the code, not tested.
- Cash costs 500 Monkey Money and lives 300.

## Source hints that gave exact code
- `Vec2(const float &, const float &)` makes float temporaries whose lifetime ends are cleanup scopes: every call after one
  gets its own landing pad. A local declared before such a call does the same; write the expression inline.
- A pad that only resumes before any real cleanup: an unused `std::string` local declared there.
- A `bool` compared with `== 1` (`cmp #1`) was an `unsigned char`.
- An unsigned index (`ldrsw` in the original, `ldr w` in ours): `array[(unsigned)member]`.
- `switch` with cases 1, 2, 3 compares in that order and lays the blocks out 3, 2, 1; an `if` chain does not.
- A function object `binder1st<mem_fun1_t<void, C, int>>` in the RTTI: `std::bind1st(std::mem_fun(&C::F), this)`.
- `const unsigned &price = button->price;` gives a 64-bit compare with the zero-extended value; a plain local does not.
- `switch` cases written 2, 1, 0 were needed for the block order of the three pages in `Init`.
- `size() > 0` gives `cmp end, begin`; `!empty()` gives `cmp begin, end`.
