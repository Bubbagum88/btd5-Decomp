# Store (Android 1.13)

How the store is loaded from `Assets/JSON/City/StoreItems.json`, which items a store tab shows, how
sale offers swap in, and what a purchase grants. Addresses are image offsets. Store code is not part
of the simulator; this is a reference doc only.

## Load: `CPremiumItemsManager::Load` (0x75c7a0)

Reads `Items` in file order into a vector at manager +0x10 (item stride 0xf8). Keys read, with the
item offset:

| Key | Off | Notes |
|---|---|---|
| `_ID` | +0x00 | |
| `show_in_store` | +0x18 | bool |
| `show_title_in_store` | +0x19 | bool |
| `is_premium` | +0x1a | bool |
| `consumable` | +0x1b | bool; false = one-time purchase |
| `value_bloonstones` | +0x1c | obfuscated int |
| `value_bloonstones_sku_key` | +0x30 | remote-config key used when `value_bloonstones` ≤ 0 |
| `value_citycash` | +0x48 | obfuscated int |
| `value_mk_pack`, `value_ancient_mk_pack`, `value_wildcard_mk_pack` | | obfuscated ints |
| `offer_time` | +0x88 | seconds |
| `store_type` | +0x8c | tab: 0 currency, 1 buildings/walls, 2 Monkey Knowledge |
| `minLevel` | +0x90 | city level |
| `offer_iap` | +0x98 | id of the sale item that replaces this one |
| `price` | +0xb0 | fallback text only |
| `requiredEvent` | +0xc8 | server event id |
| `building_rewards` | +0xe0 | a JSON **string**, parsed into a list of (`fnv1a32(building_id)`, `quantity`) |
| `platform_id_google` | | product SKU |

Not read on Android: `name`, `description`, `platform_id_ios/amazon/winrt/steam`. Titles come from
localisation (`LOC_STORE_<id>`, 0x75f3b8). Every item with a Google SKU is registered with the store
backend (0x75e3d0: id, SKU, consumable, price); the price shown later is the platform's localized
price (product +0x48), not the JSON `price` (a platform price of `"0"` shows a localized "free" text).
Item lookup by id: 0x75e658 (returns a sentinel when missing, 0x75e640 tests it).

## Tab build: `CStorePanel::BuildItems` (0x9f1968)

For each item in file order, it is listed when **all** hold:
1. the store backend knows the product (0xc795c0);
2. `show_in_store`;
3. `store_type` == the open tab (panel +0x390);
4. `minLevel` ≤ city level (obfuscated u32 at city +0x30);
5. hardcoded: `starter_pack` only while `C_AdHandler::IsPromoActive(1)`, `king_pack` only while
   `IsPromoActive(2)`, `panel_merchandise` only if remote settings give a merchandise URL (0x9f2240);
6. `requiredEvent` is empty or the event is live (0xc7501c).

Tiles are built by 0x9f2438 (art `store_<id>`, `store_<id>_bonus`, `store_<id>_text`; title
`LOC_STORE_<id>`, `LOC_STORE_NON_EN_TITLE_<id>`; `banana_farmer` has a special case). When the store
opens because of a Bloonstone shortfall `need` (argument), it returns the index of the pack with the
smallest Bloonstone value ≥ `need`, else the largest pack, so the list scrolls there. The amount of a
pack with `value_bloonstones` ≤ 0 is `AdRewards::get_bloonstones_reward_amount(sku_key, 1)`.

## Sale offers: `CStorePanel::vf64` (0x9f6324)

For each listed item with a non-empty `offer_iap`, the tile shows the `offer_iap` item's price and a
countdown instead of its own when either:
- a timed offer is running: profile +0x160 map (keyed by item id) holds a start time at +0x38 and
  `offer_time + start − now ≥ 1` (starter/king packs 604800 s, medium Bloonstones 14400 s); or
- the offer item's `requiredEvent` server event is live (0xc7516c); the countdown is the event end.

Not traced: who writes the profile +0x160 offer start times.

## Purchase: `CPremiumItemsManager::UnlockIap` (0x75e8a8)

Called with the item id after the platform confirms (`CStoreInterface::BuyProduct` →
`SProductPurchased`). For the item:
1. Non-consumable: if the profile already owns it (0x7fec1c) return; else record it (0x7fec10,
   saved as `PurchasedPrems`).
2. Bloonstones: `value_bloonstones`, or the remote-config amount for `value_bloonstones_sku_key`
   (`rv_bloonstones` for the free ad pack) when ≤ 0. Adds and shows a reward popup.
3. City cash: `value_citycash` added to the current city (0x7e7f18).
4. Monkey Knowledge packs: profile +0xb90 (`value_mk_pack`), +0xba0 (ancient), +0xbb0 (wildcard),
   obfuscated ints.
5. Each `building_rewards` entry → building inventory (0x7fecdc(profile, hash, quantity)).
6. Analytics event.

## 1.13 data notes
- `city_cash_pack`, all `*_offer` items, `santas_grotto_pack`, `cny_pack` have `show_in_store` false;
  the two holiday packs also have no Google SKU, so they cannot be bought.
- Ancient / wildcard MK packs need live events `bmc_amkp_iap` / `bmc_wmkp_iap`; all MK packs need
  city level 12.
