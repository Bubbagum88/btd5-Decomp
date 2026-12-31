// BTD5
// MATCH 0x784fcc __cxx_global_array_dtor
// MATCH 0x7850f0 _GLOBAL__sub_I_DroidKeyboard.cpp
// MATCH 0x785250 _Z11GetKeyboardP6CInput
// MATCH 0x785298 _Z10NK_KeyDownP7_JNIEnvP8_jobjectii
// MATCH 0x7853a4 _Z12NK_BackSpaceP7_JNIEnvP8_jobject
// MATCH 0x7853c0 _Z19NK_InputTextChangedP7_JNIEnvP8_jobjectP8_jstring
// MATCH 0x785428 _Z17NK_KeyboardHiddenP7_JNIEnvP8_jobject
// MATCH 0x78543c _ZN14CDroidKeyboardC2Ev
// MATCH 0x7856c0 _ZN14CDroidKeyboardD2Ev
// MATCH 0x785820 _ZN14CDroidKeyboardD0Ev
// MATCH 0x785838 _ZN14CDroidKeyboard26ApplyKeyboardCustomisationEv
// MATCH 0x7859f4 _ZN14CDroidKeyboard4OpenEv
// MATCH 0x785b38 _ZN14CDroidKeyboard5CloseEv
// MATCH 0x785b54 _ZN12StringHelper6FormatIcEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x785d4c _ZN14CDroidKeyboard8IsClosedEv
// MATCH 0x7852b0 _ZN14CDroidKeyboard7KeyDownEii
// MATCH 0x785a28 _ZN14CDroidKeyboard4ShowEb
// MATCH 0x785d5c _ZNSt6__ndk16__treeINS_12__value_typeIjbEENS_19__map_value_compareIjS2_NS_4lessIjEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// The on-screen keyboard of Android: the Java side shows it and calls back with what was typed. CDroidKeyboard, its
// ApplyKeyboardCustomisation and the NK_ functions are in the binary, the other names are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "assert_reporter.h"
#include "java_class.h"
#include "keyboard.h"
#include "string_helper.h"

#define KEYBOARD_FILE "Platform/Droid/DroidKeyboard.cpp"

bool _NKAssert(bool condition, const char *message, const char *file, const char *function, int line);  // 0x752920
jclass GetActivityClass();                         // 0x781a9c
class CInput;

class CDroidKeyboard : public CBaseKeyboard {
public:
  CDroidKeyboard();                                // 0x78543c
  virtual ~CDroidKeyboard();                       // 0x7856c0
  virtual void Open();                             // 0x7859f4
  virtual void Close();                            // 0x785b38
  virtual bool IsClosed() { return !open; }        // 0x785d4c
  virtual void ApplyKeyboardCustomisation();       // 0x785838
  void Hidden() { open = false; }
  void KeyDown(int action, int key);               // 0x7852b0
  void Show(bool show);                            // 0x785a28
};

CJavaClass *sActivity;                             // 0xbe5d58
CDroidKeyboard *sKeyboard;                         // 0xbe5d60

IKeyboard *GetKeyboard(CInput *input) {
  if (sKeyboard) return sKeyboard;
  return new CDroidKeyboard;
}

void NK_KeyDown(JNIEnv *env, jobject activity, int action, int key) {
  if (sKeyboard) sKeyboard->KeyDown(action, key);
}

// `action` isn't read.
void CDroidKeyboard::KeyDown(int action, int key) {
  if (key > 0 && key < 0x80) {
    OnKey(StringHelper::Format("%c", (char)key), std::map<unsigned, bool>());
  }
}

void NK_BackSpace(JNIEnv *env, jobject activity) {
  if (sKeyboard) sKeyboard->OnBackspace();
}

void NK_InputTextChanged(JNIEnv *env, jobject activity, jstring text) {
  const char *chars = env->GetStringUTFChars(text, 0);
  if (sKeyboard) sKeyboard->OnPaste(chars);
  env->ReleaseStringUTFChars(text, chars);
}

void NK_KeyboardHidden(JNIEnv *env, jobject activity) {
  if (sKeyboard) sKeyboard->Hidden();
}

CDroidKeyboard::CDroidKeyboard() {
  if (sKeyboard) {
    _NKAssert(false, "Should only create one software keyboard at a time, otherwise badness.", KEYBOARD_FILE, __PRETTY_FUNCTION__, 0x5a);
  }
  sKeyboard = this;
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    NKAssertReporter::Instance().Report(KEYBOARD_FILE, __PRETTY_FUNCTION__, 0x62, "CDroidKeyboard() No JNI Environment");
    return;
  }
  jobject activity = GetActivity();
  sActivity = new CJavaClass(activity);
  JNINativeMethod methods[] = {
      {"nativeKeyDown", "(II)V", (void *)NK_KeyDown},
      {"nativeBackSpace", "()V", (void *)NK_BackSpace},
      {"nativeInputTextChanged", "(Ljava/lang/String;)V", (void *)NK_InputTextChanged},
      {"nativeKeyboardHidden", "()V", (void *)NK_KeyboardHidden},
  };
  int result = env->RegisterNatives(GetActivityClass(), methods, 4);
  if (result != 0) {
    NKAssertReporter::Instance().Report(KEYBOARD_FILE, __PRETTY_FUNCTION__, 0x75,
                                        "CDroidKeyboard Failed to link native methods with java methods. Result: %d", result);
    if (sActivity) {
      delete sActivity;
      sActivity = 0;
    }
    return;
  }
  sActivity->Call("setAllowNativeKeyDown", "(Z)V", (void *)0, true);
}

CDroidKeyboard::~CDroidKeyboard() {
  sActivity->Call("setAllowNativeKeyDown", "(Z)V", (void *)0, false);
  if (open) Close();
  sKeyboard = 0;
  if (sActivity) {
    delete sActivity;
    sActivity = 0;
  }
}

void CDroidKeyboard::ApplyKeyboardCustomisation() {
  CJavaClass activity(GetActivity());
  activity.Call("SetKeyboardInputType", "(I)V", (void *)0, inputType);
  activity.Call("SetKeyboardMaxCharacters", "(I)V", (void *)0, maxCharacters);
  NKAssertReporter::Instance().Report(KEYBOARD_FILE, __PRETTY_FUNCTION__, 0xa8, "Unhandled return key type: %d.", returnKeyType);
}

void CDroidKeyboard::Show(bool show) {
  CJavaClass activity(GetActivity());
  activity.Call("ShowKeyboard", "(Z)V", (void *)0, show);
}

void CDroidKeyboard::Open() {
  ApplyKeyboardCustomisation();
  Show(true);
  open = true;
}

void CDroidKeyboard::Close() {
  Show(false);
  open = false;
}
