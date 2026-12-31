// The part of the screen that shows a track. Names are ours.
#pragma once

struct TrackBounds {
  float left, right, top, bottom;
};

class CTrackScreen {
public:
  TrackBounds GetBounds(const int &side) const;    // 0xadc944
  void ShowSmoke(class CBaseTower *t);             // 0xae19f4

  char pad0[0x580];
  bool unknown580;
};
