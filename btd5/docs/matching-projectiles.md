# Matched: projectiles, movements, targeting (Android 4.8)

Sources: `tools/match/src/proj/`. Class names come from the binary, member names are ours.

## Movements
All ten classes match, together with their start-up functions: bee, bee swarm, forward, go to target, motion curve,
move to touch, return to sender, rotate around tower, target, and their base class CWeaponTaskMovement
(0x58b750-0x595cfc). The rules are in `mechanics/projectiles.md`.

## The rest
| Files | Functions | Exact |
|---|---|---|
| Projectile, RBELimitedProjectile | CProjectile, CRBELimitedProjectile | all |
| WeaponTaskManager | the list of all shots and tasks under way | all |
| AABoundingBox, BoundingCircle, ShapeHelper, SpatialHashing | hit shapes, screen partition | all but 3 |
| BezierCurve, MathHelper, Geometry, Angles | curves and maths | all |
| TargetingFilter | bloon and tower filters | all but 1 |
| Aircraft, PursuitInfo, AircraftManager, LaunchAircraftTask | planes and helicopters | all |
| RayIntersectionTask | hits on a line | all |

Near misses, with what differs. Many variants were tried, so start from a new idea:
- `AABoundingBox2D::MeetsRay` 0x745c30: 12 bytes too long.
- `BoxMeetsCircle` 0x760da8: the right size; the selects for the nearest corner are placed later here.
- `LineMeetsCircle` 0x760f40: the right size; the original writes the point as a pair when it adds it.
- `CBloonTargetingFilter::Get` 0x4390bc: 8 bytes short, clang merges two returns that the original keeps apart.

## Aircraft
- The path is one of three shapes of 201 points for each circle, made in 0x3fc7f0: two circles of radius 0.5 above each
  other, two beside each other, and one circle of radius 0.75. The size of the path (+0x3d8) scales them.
- Modes (+0x2f8): 1 path, 2 patrol, 4 stays, 8 follows, 0x10 carries a tower, 0x20 hunts.
- A new aircraft that spreads (0x574650) goes into the first gap between the others on the path that is over
  1.2 times (path length / most aircraft), or that distance behind the last one.
- The generator of an aircraft (+0x2e8, 48271) is seeded from a second one in the launch task (+0x1f4, 16807),
  which is seeded with a draw of the tower on every launch.
- A Chinook turns off byte +0x137 of the tower that it carries and restores it at the end; its meaning isn't known.

## Screen partition
`CSpatialHashing::Find` (0x70ce7c) only takes a child when the search in that child finds nothing, and the cells
store a size that the test uses as the other corner. This is in the original's code; it is kept as it is.

## What the bytes say about the original source
- `Vec2(const float &, const float &)`, and structs such as `FilterRule` are passed by const reference.
- `CTargetingFilter` has no virtual destructor (0x3c639c); its only virtual function is `Get`.
- `CObserver<T>` slot 4 (`On(T *, bool *)`) calls slot 5 (`On(T *)`), which is empty.
- Members with virtual functions are reached through a getter that returns a reference. Direct use lets clang
  call the function directly, and the original calls through the vtable.
- `push_back` of a named variable compares the capacity with `b.eq`/`b.ne`, of a temporary with `b.hs`/`b.lo`.
- Random generators are `boost::random::minstd_rand` (0) with 32 bits of state; the `std` ones have 64 here.
- Loops are mostly `for (unsigned i = 0, n = v.size(); i < n; ++i)`.

## Layouts
| Class | Members |
|---|---|
| CWeaponTask | weapon +0xc8, tower +0xd0, done +0xd8, enabled subtasks +0xe0, kind +0x118, layer +0x11c, source +0x120, path +0x140, systems +0x158, weapons of this side +0x160, movement +0x168, modifiers +0x170, can target camo +0x198 |
| battle systems | screens +0x38, events +0xc8, bloons +0xe0, weapons +0x140 (one for each side), track +0x1b0 |
| CBaseTower | users +0xfc, spotter +0x140, aim +0x21c, side +0x2f4 |
| CAircraft | mode +0x2f8, path +0x310, distance on it +0x320, centre +0x32c, home +0x338, patrol points +0x368, pursuit +0x380, tower that it came from +0x3d0, path scale +0x3d8, speed +0x3dc |
| CLaunchAircraftTask | type +0x1a0, path +0x1c4, spreads +0x1c8, own path +0x1e8, most at once +0x1ec, homing +0x1f0, generator +0x1f4 |
| CWeaponTaskManager | tasks +0x8, added during an update +0x28, updating +0x40 |

## Engine objects under them

Same folder, second batch: everything on the screen is a `CBasePositionableObject` (0x75bb6c), then
`CRenderableTextureObject` (0x82b5dc), then `CSprite` (0x8360dc). `CThickLines` (0x859844) and the debug shapes
(0x777764 to 0x778b54) hang off the same base. Matrices are at 0x7d962c, colours at 0x879990.

- The children are a `boost::intrusive::list` with auto-unlink hooks: a child leaves its parent when it is deleted.
  `constant_time_size<false>` is needed.
- An object keeps its matrix until it or a parent moves. Matrix = move, then turn, then scale; the scale is skipped at 1.
- `InsertAfter` (0x75c578) never ends when the sibling given is the last child.
- Anchors: 0 is the middle, 1 and 2 are left and right, 3 and 4 top and bottom, 5 takes +0x4c. With whole-pixel snapping
  on, a middle anchor moves a sprite of odd size by half a screen pixel.
- A vertex colour has red in its lowest byte. A sprite has 6 vertices: corners are 0+5, 1, 4 and 2+3.
- Colour setters take `unsigned char`: with `int` parameters the masks fold into other instructions.
- `size_t` against `unsigned` loop counters change the order of the increments, and `v.size()` written twice in an
  expression compiles differently from a local copy of it.
- A default shader is found by the FNV-1a hash of the word `default` (0x83d424).
- Close, not exact: `CSprite::SetColour` (0x836654), `CThickLines::AddJoint` and `AddPiece` (operand order of an add).

## The app and its services

Third batch (decomp PR 208), same folder:

- `CApp` (0x74e63c to 0x750b8c) derives from the systems block that every screen gets a copy of (`CScreenSystems`,
  constructor 0x75b8f4). Its `Init` creates the services in a fixed order: files, textures, input, fonts, sounds, music, transitions, store,
  achievements, debug switches, licensing, HTTP, localisation, events, then the screen manager.
- The developer console (0x76dd58 to 0x76e8bc, `Console/ConsoleCommand.cpp`): commands and variables are two linked
  lists that fill themselves at start-up. `list_var`, `list_cmd`, `help`, `print` and `set` exist, but what they
  printed was compiled out. A command that runs moves to the front of the list. A line is cut into at most 32 words.
- The store (0x83a8b8 to 0x83bfd4, `IAP/StoreInterface.cpp`): `GetProduct` (0x83afb8) compares an id with both the
  game's id and the platform's id of each product, without case. `BuyProduct` (0x83abc0) needs a connection, reports
  `Purchase Started` to analytics with `ID` and `Originating Screen`, then hands over to the platform. State
  (0x83ab24) is 0 to 4: three flags at +0x28 to +0x2a, then 3 offline or 4 online.
- The message box (0x77cea0) takes the text first and the title second.
- `CDebugXml` (0x778fac) loads nothing in this build, so every debug switch reads false.
- `HackDetect::Report` (0x76f9e4) posts `CEvent_HackDetected` at most three times per run.
- The Android keyboard (0x78543c): Java calls `NK_KeyDown`, `NK_BackSpace`, `NK_InputTextChanged` and
  `NK_KeyboardHidden`; only key codes 1 to 127 reach the game as text.
- Close, not exact: `CApp::SetupSprites` (0x74fb94, two registers swapped in the clean-up code) and the console's line
  splitter (0x76e518, same instructions in another block order).
