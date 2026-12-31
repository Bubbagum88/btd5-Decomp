# Bloon spawner of the game (`BloonSpawningScreen`)
The game has a screen that sends any bloon by a tap. All of it is matched: `tools/match/src/spawner/`.

- Made by the screen factory (0x59bfd8). It picks `CBloonSpawningScreen_Phone5` (0x719dbc) on a wide phone and
  `CBloonSpawningScreen_Phone` (0x718424) otherwise. The factory's code shows no use of the plain (tablet) class 0x5a2824
  other than as their base.
- `CreateButtons` 0x5a3c6c makes one button per bloon type name. `IsShown` 0x5a4260 leaves out `TestBloon`, `Bloonarius`,
  `Blastapopoulos`, `Vortex`, `Dreadbloon` and `Golden`.
- A tap (`OnButton` 0x5a396c) calls `CBloonFactory::Make("<type>.bloon", 0)`, adds the camo and regrow status if their
  toggles are on, and hands the bloon to `CBloonManager::Add`. No round, cash or mode is checked there.
- The two toggles are static, so they stay as they were until the app closes.
- The phone version slides in from above in 0.2 s and takes taps only once it has stopped.

Not traced: which rule makes the HUD (`CGameHudScreen_Phone` 0x720350) show the button for it. The picture names
(`sandbox_camo`, `sandbox_regen`) say it belongs to `Modes/Sandbox.mode`.
