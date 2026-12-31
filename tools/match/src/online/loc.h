// The game's texts in the player's language. CLoc, SLanguage and the functions with an address and "name in the binary" are in the
// binary (error texts), the other names are ours.
#pragma once
#include <istream>
#include <map>
#include <string>
#include <vector>
#include "../proj/colour.h"

typedef unsigned uint32;
class CBaseFileIO;
namespace ticpp { class Element; }

// One text of a language file.
struct SText {
  unsigned short id;                               // its number, the same in every language
  std::string key;                                 // +0x8, "LOC_.."
  unsigned short maxLength;                        // +0x20
  std::string text;                                // +0x28
};

// How a font of the game looks in a language.
struct SLanguageFont {
  SLanguageFont(const std::string &i, const std::string &f, float s, bool g, bool r, bool o, const CColour &c, float t)
      : id(i), file(f), scale(s), isGray(g), reverseLineSplit(r), hasOutline(o), outlineColour(c), outlineThickness(t) {}
  std::string id, file;
  float scale;                                     // +0x30
  bool isGray, reverseLineSplit, hasOutline;       // +0x34
  CColour outlineColour;                           // +0x38
  float outlineThickness;                          // +0x3c
};

struct SLessText {
  bool operator()(const std::string *a, const std::string *b) const { return *a < *b; }
};

struct SLanguage {
  SLanguage() : isLoaded(false) {}
  std::string code;                                // "en", "pt-BR"
  std::string file;                                // +0x18, without its end
  std::string name;                                // +0x30
  std::string path;                                // +0x48
  std::vector<SLanguageFont> fonts;                // +0x60
  bool isLoaded;                                   // +0x78
  std::map<unsigned short, SText *> texts;         // +0x80
  std::map<const std::string *, SText *, SLessText> keys;  // +0x98
};

class CLoc {
public:
  CLoc(CBaseFileIO *files);                                            // 0x7d20f0
  virtual ~CLoc();                                                     // 0x7d42ac
  bool AddLanguages(const std::string &folder);                        // 0x7d25b0, name in the binary
  bool LoadLanguage(const std::string &code, bool similar);            // 0x7d2b70, name in the binary
  bool SetLanguage(const std::string &code, bool similar);             // 0x7d39e0, name in the binary
  SLanguage *GetLanguage(std::string code, bool similar);              // 0x7d3b1c
  bool AddLanguage(SLanguage *language);                               // 0x7d4a34, name in the binary
  bool UnloadLanguage(const std::string &code, bool similar);          // 0x7d5200, name in the binary
  SText *Find(const std::string &key, const SLanguage *language);      // 0x7d532c
  std::string GetText(const std::string &key, const SLanguage *language = 0);  // 0x7d56e8, name in the binary
  std::map<std::string, std::string> GetLanguageNames();               // 0x7d5970, by code
  SText *Find(unsigned short id, const SLanguage *language);           // 0x7d5a1c
  std::string GetText(uint32 id, const SLanguage *language = 0);     // 0x7d5b10, name in the binary
  bool HasText(const std::string &key);                                // 0x7d5e10
  const std::vector<SLanguageFont> *GetFonts(const SLanguage *language);  // 0x7d5e2c
  std::string FormatTime(time_t seconds);                              // 0x7d5ecc, its two biggest units
  std::string FormatDuration(int seconds, bool isShort);               // 0x7d6094, its biggest unit
  std::string FormatDuration(int seconds, bool isShort, int units);    // 0x7d6854

private:
  void ClearTexts(SLanguage *language);                                // 0x7d43d4
  bool AddText(SLanguage *language, SText *text);                      // 0x7d4db0
  void ReplaceNewLines(std::string &text);                             // 0x7d4f78
  void LoadFormats();                                                  // 0x7d5478
  void SetPrefix(const std::string &s) { prefix = s; }

  CBaseFileIO *files;                                                  // +0x8
  std::vector<SLanguage *> languages;                                  // +0x10
  SLanguage *current, *english;                                        // +0x28
  std::string newLine;                                                 // +0x38
  bool showKeys, showMarks, showEnglish;                               // +0x50, for tests
  int lookups;                                                         // +0x54
  std::string prefix, suffix;                                          // +0x58, with showMarks
  int characterCount, wordCount, textCount;                            // +0x88, of the English texts
  std::string formatDaysHours, formatHoursMinutes, formatMinutesSeconds, formatSeconds;  // +0x98
  std::string dateDisplay;                                             // +0xf8
};
