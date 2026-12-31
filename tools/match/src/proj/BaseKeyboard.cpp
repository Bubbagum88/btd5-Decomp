// BTD5
// MATCH 0x75ab64 __cxx_global_array_dtor
// MATCH 0x75ac88 _GLOBAL__sub_I_BaseKeyboard.cpp
// MATCH 0x75adc4 _ZN13CBaseKeyboardC2Ev
// MATCH 0x75adf0 _ZN13CBaseKeyboardD2Ev
// MATCH 0x75ae14 _ZN13CBaseKeyboardD0Ev
// MATCH 0x75ae18 _ZN13CBaseKeyboard11AddListenerEP17IKeyboardListener
// MATCH 0x75ae20 _ZN13CBaseKeyboard5OnKeyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIjbNS0_4lessIjEENS4_INS0_4pairIKjbEEEEEE
// MATCH 0x75ae38 _ZThn8_N13CBaseKeyboard5OnKeyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIjbNS0_4lessIjEENS4_INS0_4pairIKjbEEEEEE
// MATCH 0x75ae50 _ZN13CBaseKeyboard11OnBackspaceEv
// MATCH 0x75ae68 _ZThn8_N13CBaseKeyboard11OnBackspaceEv
// MATCH 0x75ae80 _ZN13CBaseKeyboard7OnPasteEPKc
// MATCH 0x75ae98 _ZThn8_N13CBaseKeyboard7OnPasteEPKc
// MATCH 0x75aeb0 _ZN13CBaseKeyboard6IsOpenEv
// MATCH 0x75aeb8 _ZN13CBaseKeyboard7CanOpenEv
// MATCH 0x75aec0 _ZN13CBaseKeyboard8IsClosedEv
// MATCH 0x75aec8 _ZN13CBaseKeyboard7GetRectEv
// The part of the keyboard that is the same on every system.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "keyboard.h"

CBaseKeyboard::CBaseKeyboard() : listener(0), unknown30(0), inputType(0), returnKeyType(0), maxCharacters(-1), open(false) {}

CBaseKeyboard::~CBaseKeyboard() {}

void CBaseKeyboard::AddListener(IKeyboardListener *l) { listener = l; }

void CBaseKeyboard::OnKey(const std::string &key, const std::map<unsigned, bool> &keys) {
  if (listener) listener->OnKey(key, keys);
}

void CBaseKeyboard::OnBackspace() {
  if (listener) listener->OnBackspace();
}

void CBaseKeyboard::OnPaste(const char *text) {
  if (listener) listener->OnPaste(text);
}
