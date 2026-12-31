# App start-up

`CBloonsTD5Game::Setup` (0x384acc) runs once. Its source is `tools/match/src/screen/BloonsTD5.cpp`, byte for byte.

1. `srand(time(0))`: the C random generator starts from the clock. No later step gives it a fixed seed.
2. Opens `Assets/BTD5.jet`. Without it `Setup` returns false and nothing else runs. The archive then becomes the first place to look
   for files (0x79c108).
3. Makes every manager and factory in one `CGameSystemPointers` (0x39f084). The six factories register their types here: weapons
   0x387eb0, bloons 0x38b75c, upgrades 0x38cb9c, specialties 0x38cc9c, labs 0x38cd98, bloon abilities 0x38ce98. The name tables are in
   `factories.h`.
4. Reads the projectile and tower skins, starts Lua, loads the sprites, then opens the profile `Profile.save`
   (version = 10000 * major + 100 * minor + patch).
5. Sends "gameLoad", picks the language (the profile's, or the device's the first time, 0x38e544).
6. Offers 58 shop items (table at 0xb01fc0), makes the news, and shows `DGSplashScreen`.
7. Asks Ninja Kiwi's server for the settings of app 9, SKU 901. The names it tries, first to last: version-system-store,
   version-system, version, version number, "Default".
8. Makes `CBTD5SpecialEvents` and loads the event list that was saved last time, if there is one (0x8346c4, 0x834744).
9. Loads the daily quests and rewards, and sets `ready` (+0x248).

## Seasonal content

`SettingsLoaded` (0x38ea8c) runs when the server's settings are there. It gives the bosses, bloonvasion, preferred monkeys, monkey teams,
crucible and mix-n-match managers their data, and passes the value `events` to `CSpecialEvents::LoadSpecialEventList` (0x833448), then
saves it. So the running events come from one JSON array: the server's, or the saved copy when offline. A debug build can give its own
array at that point. `CBTD5SpecialEvents::Create` (0x39c42c) turns each entry's type into one of nine event classes.

The keys of the game's own accounts (analytics, login, advertising, store licence) are not in the source. `BINARY_TEXT(address)` stands
for them, and `match.py` reads them from the binary.

## The tasks the main menu waits for

The main menu asks for a task list (0x3a1810) and runs it one task at a time (`CompoundTask`, 0x3a1690): retrieve the
device number (0x3a2f88, waits for the answer), send the link attribution event (0x3a32e8), and the Apple attribution
task, which does nothing on Android. A finished task is dropped and the next one is started in the same call.
