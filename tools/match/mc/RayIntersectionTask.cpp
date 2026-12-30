// Hits what is on a line from the tower.
// MATCH 0xa3f1e8 _ZN20CRayIntersectionTaskC2Ev
// MATCH 0xa3f6d4 _ZN20CRayIntersectionTask6UpdateERKf
// MATCH 0xa3f6dc _ZN20CRayIntersectionTaskD0Ev
// MATCH 0xa3f700 _ZNK20CRayIntersectionTask5CloneEv
// MATCH 0xa3f6d8 _ZN20CRayIntersectionTask4vf55Ev
#include "weapon_task.h"

CRayIntersectionTask::CRayIntersectionTask() {}

void CRayIntersectionTask::Update(const float &dt) {}
void CRayIntersectionTask::vf55() {}

CWeaponTask *CRayIntersectionTask::Clone() const { return new CRayIntersectionTask(*this); }
