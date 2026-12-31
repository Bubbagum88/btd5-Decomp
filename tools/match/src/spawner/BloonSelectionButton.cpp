// CBloonSelectionButton: a bloon in the list of the spawner.
// MATCH 0x4c4140 _GLOBAL__sub_I_BloonSelectionButton.cpp
// MATCH 0x4c4684 _ZN21CBloonSelectionButtonC2EP11CTouchInputP11SSpriteInfoRKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEP6CBloonffff
// MATCH 0x4c4814 _ZN21CBloonSelectionButtonD2Ev
// MATCH 0x4c4864 _ZThn264_N21CBloonSelectionButtonD1Ev
// MATCH 0x4c48b8 _ZN21CBloonSelectionButtonD0Ev
// MATCH 0x4c4910 _ZThn264_N21CBloonSelectionButtonD0Ev
// MATCH 0x4c496c _ZN21CBloonSelectionButton4DrawEb
// MATCH 0x4c49cc _ZThn264_N21CBloonSelectionButton4DrawEb
// MATCH 0x4c4a2c _ZN21CBloonSelectionButton6UpdateERKf
// MATCH 0x4c4ac8 _ZThn264_N21CBloonSelectionButton6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../ability/status_effect.h"
#include "spawner.h"

CBloonSelectionButton::CBloonSelectionButton(CTouchInput *input, SSpriteInfo *box, const std::string &name, CBloon *b, float x,
                                             float y, float least, float most)
    : CSpriteButton(input, name, x, y, box, false), bloon(b), type(name) {
  if (bloon) {
    bloon->RecalculateExtents(false);
    bloon->UseMatrixOf(this);
    float height = bloon->GetBottomRight().y - bloon->GetTopLeft().y;
    if (height < least) {
      float k = least / height;
      bloon->SetScale(Vec2(k, k));
    } else if (height > most) {
      float k = most / height;
      bloon->SetScale(Vec2(k, k));
    }
    float middle = (bloon->GetBottomRight().y + bloon->GetTopLeft().y) * 0.5f;
    bloon->SetY(-middle);
  }
}
CBloonSelectionButton::~CBloonSelectionButton() {
  if (bloon) {
    delete bloon;
    bloon = 0;
  }
}
void CBloonSelectionButton::Draw(bool pass) {
  UpdateMatrix(0);
  CSpriteButton::Draw(pass);
  if (bloon) {
    bloon->sprite68();
    bloon->Draw();
  }
}
void CBloonSelectionButton::Update(const float &dt) {
  if (bloon) {
    for (std::map<unsigned, CStatusEffect *>::iterator i = bloon->statuses.begin(), end = bloon->statuses.end(); i != end; ++i)
      i->second->Update(dt);
  }
}
