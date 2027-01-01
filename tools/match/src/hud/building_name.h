// A line of text whose letters pop in and out one by one. The class name is in the binary, the other names are ours.
#pragma once
#include "../transition/transitions.h"
#include "text_object.h"

class CBuildingName : public CTextObject {
public:
  CBuildingName(boost::shared_ptr<CFont> font, CTransitions *transitions, float wait);  // 0x4cd734
  virtual ~CBuildingName();                        // 0x4cd7f4
  virtual void Update(const float &dt);            // 0x4cde14
  bool IsHidden() const;                           // 0x4cd8f0
  bool IsShown() const;                            // 0x4cd92c
  void Close();                                    // 0x4cdb44, letter by letter
  void Open();                                     // 0x4ce044
  void SetName(const std::string &name);           // 0x4ce2ac, these three names are guesses
  void Reset();                                    // 0x4cd9ec
  void Pop();                                      // 0x4ce57c
  bool IsWaiting() const { return order.empty() || order[0] == -1; }
  char pad1a8[0x1e8 - 0x1a8];
  std::vector<int> order;                          // +0x1e8, name is a guess
};
