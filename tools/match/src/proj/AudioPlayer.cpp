// BTD5
// MATCH 0x78ea80 _ZN12CAudioPlayerC2Ev
// MATCH 0x78eab8 _ZN12CAudioPlayerD2Ev
// MATCH 0x78eae4 _ZN12CAudioPlayerD0Ev
//
// A player of the Android sound library. See audio_stream.h for the names.
#include "audio_stream.h"
#include "sound_context.h"

static int nextId;

CAudioPlayer::CAudioPlayer()
    : state(STOPPED), id(0), object(0), play(0), unknown20(0), unknown28(0), volume(0), queue(0), context(0) {
  id = nextId++;
}

CAudioPlayer::~CAudioPlayer() {
  if (context) {
    delete context;
    context = 0;
  }
}
