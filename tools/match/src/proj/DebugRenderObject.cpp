// BTD5
// MATCH 0x3610b8 _ZN23CBasePositionableObject6UpdateERKf
// MATCH 0x3610bc _ZN23CBasePositionableObject7HitTestE4Vec2f
// MATCH 0x3610f0 _ZN23CBasePositionableObject6MoveToE4Vec3
// MATCH 0x361100 _ZN23CBasePositionableObject6MoveToE4Vec2
// MATCH 0x36110c _ZN23CBasePositionableObject6MoveToEff
// MATCH 0x361118 _ZN23CBasePositionableObject4SetXEf
// MATCH 0x361120 _ZN23CBasePositionableObject4SetYEf
// MATCH 0x361128 _ZN23CBasePositionableObject4SetZEf
// MATCH 0x361130 _ZN23CBasePositionableObject6MoveByE4Vec3
// MATCH 0x361150 _ZN23CBasePositionableObject6MoveByE4Vec2
// MATCH 0x361164 _ZN23CBasePositionableObject7MoveXByEf
// MATCH 0x361174 _ZN23CBasePositionableObject7MoveYByEf
// MATCH 0x361184 _ZN23CBasePositionableObject7MoveZByEf
// MATCH 0x361194 _ZN23CBasePositionableObject8SetScaleEff
// MATCH 0x3611a0 _ZN23CBasePositionableObject8SetScaleE4Vec2
// MATCH 0x3611ac _ZN23CBasePositionableObject9SetScaleXEf
// MATCH 0x3611b4 _ZN23CBasePositionableObject9SetScaleYEf
// MATCH 0x3611bc _ZN23CBasePositionableObject8SetAngleEf
// MATCH 0x3611c4 _ZN23CBasePositionableObject7SetSizeE4Vec2
// MATCH 0x3611e4 _ZN23CBasePositionableObject8SetWidthEf
// MATCH 0x361200 _ZN23CBasePositionableObject9SetHeightEf
// MATCH 0x36121c _ZN23CBasePositionableObject9SetAnchorEi
// MATCH 0x361224 _ZN23CBasePositionableObject10SetAnchorYEi
// MATCH 0x36122c _ZN23CBasePositionableObject10SetAnchorsEii
// MATCH 0x361234 _ZNK23CBasePositionableObject12GetPosition3Ev
// MATCH 0x361240 _ZNK23CBasePositionableObject11GetPositionEv
// MATCH 0x361248 _ZNK23CBasePositionableObject4GetXEv
// MATCH 0x361250 _ZNK23CBasePositionableObject4GetYEv
// MATCH 0x361258 _ZNK23CBasePositionableObject4GetZEv
// MATCH 0x361260 _ZNK23CBasePositionableObject13GetScaledSizeEv
// MATCH 0x361274 _ZNK23CBasePositionableObject14GetScaledWidthEv
// MATCH 0x361284 _ZNK23CBasePositionableObject15GetScaledHeightEv
// MATCH 0x361294 _ZN23CBasePositionableObject14UpdateVerticesEv
// MATCH 0x361298 _ZN23CBasePositionableObject16OnDeleteChildrenEv
// MATCH 0x778b54 _GLOBAL__sub_I_DebugRenderObject.cpp
// MATCH 0x778c90 _ZN18CDebugRenderObjectC2Ev
// MATCH 0x778cc0 _ZN18CDebugRenderObjectD2Ev
// MATCH 0x778cf0 _ZN18CDebugRenderObjectD0Ev
// Base of the shapes without a texture.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "debug_shapes.h"

CDebugRenderObject::CDebugRenderObject() : vertices(0), count(0) { kind = 2; }

CDebugRenderObject::~CDebugRenderObject() { Release(); }
