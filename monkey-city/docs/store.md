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
| `value_mk_pack`, `value_ancient_mk_pack`, `value_wildcard_mk_pack` | +0x58, +0x68, +0x78 | obfuscated ints |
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
The whole read is inside one `try`: a parse error logs "Failed to parse store data" and the items
read so far are still registered. `is_premium` is the only flag that defaults to true.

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
   (`rv_bloonstones` for the free ad pack) when ≤ 0. Quirk: with `value_bloonstones` ≤ 0 and no
   sku key the code still grants **1** Bloonstone, so every building, wall and MK pack gives +1.
   Adds via 0x7ffd8c and shows a reward popup.
3. City cash: `value_citycash` added to the current city (0x7e7f18, no capacity cap).
4. Monkey Knowledge packs: profile +0xb90 (`value_mk_pack`), +0xba0 (ancient), +0xbb0 (wildcard),
   obfuscated ints.
5. Each `building_rewards` entry → building inventory (0x7fecdc(profile, hash, quantity)).
6. Analytics event.

## 1.13 data notes
- `city_cash_pack`, all `*_offer` items, `santas_grotto_pack`, `cny_pack` have `show_in_store` false;
  the two holiday packs also have no Google SKU, so they cannot be bought.
- Ancient / wildcard MK packs need live events `bmc_amkp_iap` / `bmc_wmkp_iap`; all MK packs need
  city level 12.

## Bloonstone sinks (not in StoreItems.json)

Every Bloonstone spend goes through `CPlayerProfile::SpendBloonstones` 0x7ffe1c (37 call sites).
Prices:

| Purchase | Site | Price |
|---|---|---|
| Top up city cash (`TopupCityCash`) | 0xa00a74 | missing = min(request, capacity − cash) (capacity 0x721e70); stones = 0x6816f8: `missing / 40` (unsigned floor), 1 if that is 0 and missing > 0. 40 = obfuscated global 0x1573f20 set in a static init (`mov w21, #0x28`). Cash added with 0x7e7f18. |
| Fill Bloontonium (`TopupBloontoniumPanel`) | 0x9f9524 | missing = capacity (city manager +0x240) − current (city +0x1f0); stones = `(int)(0.5f * missing)` (obfuscated float global 0x16351c0 = 0.5). No minimum. |
| Finish a timer now (building, building upgrade, tower/bloon research) | 0x8e4e08, 0x9c60e8, … | 0x6815d8 band table, see [research.md](research.md) |
| Supply crate before an attack / on restart | 0x9207ac, 0xaf7bdc | 5 (globals 0x16015a0, 0x1673e10) |
| Bonus tower before an attack / on restart | 0x9207ac, 0xaf7bdc | 10 (globals 0x16015b0, 0x1673e20) |
| Bloon Beacon on retry | 0xafcdb0 | 20 (global 0x1676820) |
| Fight boss | 0x9447e4, 0x9450fc | 5 (global 0x160e7d0) |
| MvM theme reroll | 0x9a7d08, 0x9b4634 | 10 (global 0x16212b0); 0x9b3a34 uses 0x16212a0 = 10 |
| Launch fireworks | 0x950450 | 10 (immediate) |
| Research a tier | 0x8e4e08 | tier `bloonstoneCost` (TowerUpgrades.json) |
| Buy a building with a Bloonstone price | 0xac5da4, 0xaca568 | building definition +0x70 |

The globals marked 5/10/20 are set in static initializers; the value was found by tracing the stored
register back to its `mov` in the same init function (likely, not fully verified: the register could
be reused in between). The 40 and 0.5 are direct. Not priced: mini-event 0x8bf804 (uses 0x78333c
with 21600), MvM Bloontonium refill 0x9a51b8, bloon research 0x888760 (tier cost at +0x14 and skip).

## Where real-money prices come from
The shown price is the platform product's localized price string (product +0x48 from the store
backend, 0xc795c0), set in the Play Console, not in the app. The JSON `price` is only a fallback
label. An item without a platform product is not listed.

## Festival Bloonstones event
While the event runs and the city level is at least its `minLevel`, spent Bloonstones count up (0x800264). Every `costs.pack` of
them gives a Monkey Knowledge pack, every `costs.ancientPack` an ancient pack, and the rest stays for later (0x8004f4).

## Steam
The Steam build has the same `CPremiumItemsManager`. Only the ten building/path/wall packs carry
`platform_id_steam` (`DLC_<appid>`), sold as Steam DLC (`CPremiumPurchaseConfirmationPanel`). There
are no BTD5-style premium tower upgrades in Monkey City on either build.

Ported in BTD5-bot `monkey-city/sim/src/store.rs`.
