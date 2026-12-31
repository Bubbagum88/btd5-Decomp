# Settings, friends, cloud save and ads (Android 4.8)

The exact source is in `tools/match/src/menu/`. Class names come from the binary, most member names are ours.

## Settings pop-up (`CSettingsScreen` 0x6b278c-0x6b4e78)
* Buttons: `Audio` and `SFX` (switch the two sound managers), `Cloud` (opens `SaveDataScreen`), `Everyplay` (only if the
  recorder is there), `Control` (next input mode, then the profile is saved), `Language` (opens `LanguageScreen`).
* Input mode names: text 185 for mode 1, 3173 for mode 2, 184 for any other.
* `Cloud` is grey and off while the cloud save can't be used. It is checked every frame.
* The version line is `<version> <store letter><build letter> (22593)`. 22593 is a literal, the number of the build.

## Friend selection (`CFriendSelectionScreen` 0x649afc-0x64c318, items 0x4e8ad4-0x4e8ebc)
* Sends a challenge for an achievement and/or a score to every ticked friend. It closes only if something was sent.
* Friends without a name are left out. Names are cut to 22 characters.
* A swipe of 500 px/s or more goes one friend on. The list moves by `clamp(-5 * dt * offset, +-|offset|)`.
* Pictures that were not drawn since the last check are unloaded, except the player's own and `shared_sheet`.

## Cloud save (`CCloudSaveSystem`, 0x76074c-0x760b48)
This class is the base and has no cloud: `SignIn` answers no, `Upload` and `Download` do nothing. A store's class derives from it.
* `Update` calls `Synchronise` each time the wait runs out.
* `UploadFile` sends a file and writes what it sent to the local copy of the cloud's file. **Leak in the game:** if the file has no
  bytes, or none can be read, the file object is never freed.

## Ads
### Manager (`C_AdManager`, 0x746f38-0x74b398)
* One list of interfaces per reward key (`monkeymoney`, `interstitial`, ...). The settings give for each key a `providerList`, or one
  provider directly. Per provider: `name`, `appID`, `adID`, `enabled`, `coppa`, `defaultPlacementName`, `placementNameMapping`
  (`local`, `remote`).
* A provider without a name or an appID is ignored. It is used only if its `coppa` equals that of the player's privacy data. If it is
  not `enabled` it is still used when both are `coppa`.
* Only `IronSource` makes an interface. `Tapjoy` is known but makes none, any other name is reported.
* States: NULL, INIT, FETCHING, NOFILL, ADREADY, PLAYING. An ad can be fetched in INIT and NOFILL.
* After a fetch an interface waits 20 s with connection type 1, else 40 s. With `fetchOnLoad` and connection type 1 every key is
  queued at the start. The queue tries one key every 2 s, and puts it at the end again if nothing could be fetched.
* Privacy data starts as: consent denied, audience children, `coppa` true.

### Pop-up (`CRewardedAdPopup`, 0x7031b0-0x704894)
States: waits for the screen, starts, loads, failed, no ad, shows, started, done.
* If no ad is ready it fetches one. It gives up after 10 s of loading or showing. Once the ad has started, it gives up after 10 s only
  on a touch.
* If it gives up it posts `CAdWillNotShow`. A message is shown for a failure (not for `interstitial`), and for no ad only if the
  key is `monkeymoney`.
* **Bug in the game:** after an `interstitial` the tracking event `videoWatchEnd` gets `completed = !completed`.

### ironSource (`C_IronSourceInterface`, `C_IronSourceNative`, 0x7b04bc-0x7b194c)
A thin layer over a Java class: rewarded, interstitial and offerwall ads each have one C++ interface, and the static calls go
through one shared native object.

## For the debug app
* No ads: call `C_AdManager::Setup` (0x7484b0) with 0 as the allowed providers. `AddAdSystem` then makes nothing,
  so no fetch and no Java call happens. Not tested in the app.

## Not verified
* Which value of the consent enum is "given" and which "denied" (order of the names only).
* Connection type 1 is probably wifi.
