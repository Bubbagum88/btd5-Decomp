// What the engine asks the phone for. The Java method names are in the binary, the C++ names are ours.
#pragma once
#include <stdint.h>
#include <string>
#include <vector>

double GetTime();  // 0x77c5a0, seconds
bool OpenURL(const std::string &url);  // 0x77c64c
void CopyToClipboard(const std::string &text);  // 0x77c76c
bool HasClipboardText();  // 0x77c820
bool CanPaste();  // 0x77c8a0
std::string PasteFromClipboard();  // 0x77c8a8
bool CanShare();  // 0x77c9d4
void ShareText(const std::string &title, const std::string &text);  // 0x77c9dc
void StopSharing();  // 0x77cadc
std::string GetDeviceModel();  // 0x77cae0
int64_t GetBootTime();  // 0x77cc7c
std::string GetSystemVersion();  // 0x77ccf8
void ShowMessageBox(const std::string &title, const std::string &text);  // 0x77cea0
std::string GetUniqueID();  // 0x77cf80
std::string GetLanguageCode();  // 0x77d170
void SetScreenCanTimeout(bool can);  // 0x77d2e4
int GetPlatform();  // 0x77d368, 0x30 on Android
void SetThreadName(const char *name);  // 0x77d370
std::string GetUnknownText();  // 0x77d388
int GetUnknownNumber();  // 0x77d390
int GetCount1(const std::vector<std::string> &v);  // 0x77d398
int GetCount2(const std::vector<std::string> &v);  // 0x77d3b4
int GetCount3(const std::vector<std::string> &v);  // 0x77d3d0
