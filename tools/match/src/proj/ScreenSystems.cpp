// BTD5
// MATCH 0x75b000 __cxx_global_array_dtor.23
// MATCH 0x75b124 __cxx_global_array_dtor.45
// MATCH 0x75aedc __cxx_global_array_dtor
// MATCH 0x75b3b0 _GLOBAL__sub_I_ScreenSystems.cpp
// MATCH 0x75b8f4 _ZN14CScreenSystemsC2Ev
// MATCH 0x75b91c _ZN14CScreenSystemsaSERKS_
// What a screen gets from the app. The file's name is ours.
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "base_screen.h"

CScreenSystems::CScreenSystems()
    : textures(0), textureLoader(0), input(0), app(0), fonts(0), files(0), screens(0), sounds(0), music(0), transitions(0), store(0),
      achievements(0), debugXml(0), licensing(0), connection(0), legacyConnections(0), platform(0), http(0), unknowna8(0), loc(0),
      unknownc0(0), events(0), unknownd0(0), unknownd8(0) {}

void CScreenSystems::operator=(const CScreenSystems &o) {
  textures = o.textures;
  textureLoader = o.textureLoader;
  input = o.input;
  app = o.app;
  fonts = o.fonts;
  files = o.files;
  screens = o.screens;
  sounds = o.sounds;
  music = o.music;
  transitions = o.transitions;
  store = o.store;
  achievements = o.achievements;
  debugXml = o.debugXml;
  licensing = o.licensing;
  connection = o.connection;
  legacyConnections = o.legacyConnections;
  connections = o.connections;
  platform = o.platform;
  http = o.http;
  unknowna8 = o.unknowna8;
  loc = o.loc;
  unknownc0 = o.unknownc0;
  events = o.events;
  unknownd0 = o.unknownd0;
  unknownd8 = o.unknownd8;
}
