// A text whose letters are text objects of their own, so that each can move. CExplodedTextObject is in the binary,
// member names are ours.
#pragma once
#include <vector>
#include "text_object.h"

class CExplodedTextObject : public CTextObject {
public:
  virtual ~CExplodedTextObject();                                             // 0x79b088
  virtual void Draw(bool withChildren);                                       // 0x79b318
  virtual void DeleteChildren();                                              // 0x79b1a8
  virtual void SetAlpha(float alpha);                                         // 0x79b1e8
  virtual void SetColour(const CColour &colour, int from);                    // 0x79b24c
  virtual void SetColour(const CColour &colour, const std::string &part) {}   // 0x79b2a8
  virtual void SetGradient(const CColour &top, const CColour &bottom, int from);  // 0x79b2ac
  virtual void RefreshVertices();                                             // 0x79b398

  CBasePositionableObject *holder;     // +0x1a8, parent of the letters
  std::vector<CTextObject *> letters;  // +0x1b0
};
