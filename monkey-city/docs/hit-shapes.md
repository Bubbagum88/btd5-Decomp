# Shapes that can be hit (Android 1.13)

Matched in `tools/match/mc/Shapes.cpp`. Read from the binary. A shape is a box (`AABoundingBox2D`, kind 0) or a
circle (`BoundingCircle2D`, kind 2).

| Test | Rule |
|---|---|
| point in box, box and box (0xb5bd58, 0xb5bebc) | strictly inside; touching sides don't count |
| point in circle (0xb72ee0, 0xb736a4) | `distance² < radius²` |
| circle and circle (0xb73640) | `distance < radius + radius` |
| box and circle (0xb73250) | see below |
| line and circle (0xb73470) | `t` from 0 to 1, both ends included; a line that only touches gives one point |

The other `CirclesTouch` at 0xb1ce28 uses `<=` on squares, so the two differ when circles just touch.

**Box and circle.** `d` is the distance of the centres.
1. No hit if `longer side / 2 + radius < d`. A hit if `shorter side / 2 + radius > d`.
2. Otherwise a hit only if the circle's edge crosses one of the four sides.

Original bug: step 1 takes half the longer side, not half the diagonal. A circle that reaches a corner from further away
is missed. For a 20 by 20 box and radius 1, a circle at (10.5, 10.5) from the centre covers the corner, but `d` = 14.8 is over 11.

**Scaling.** A circle's radius grows by the mean of the two scales (`GetScaled` 0xb72e00).

**Rays** (`MeetsRay` 0xb5bdac, 0xb72f08): the first hit after 0.001 (box) or 0.0001 (circle) along the ray, so a ray that starts
inside hits the far side. The direction for bounces is the outward one of that side, also from inside.
