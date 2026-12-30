// CAIStateGroup_MinionFindPersonalSpace::IsSpaceInvader(const CThingCreatureBase&) const -- a live thing standing still (its motion block's
// Leaf: ?IsSpaceInvader@CAIStateGroup_MinionFindPersonalSpace@@ABE_NABVCThingCreatureBase@@@Z
// current and previous positions agree within 1e-4 on every axis) that is not in creature mode 8 or 9.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092E890, length 179 bytes (+ int3 padding). `ret 4`, `this` unused.
// Callees: CVectorMap::LowerBound @ 0x004365B0 (inlined HasTC + entry lookup, type 0x31 = CTCCreatureModeManager,
// bit 17 of the bitset dword at +0x24), CTCCreatureModeManager::IsModeActive @ 0x0073A8A0 (twice); 1e-4f @ 0x0129BA3C.
// Shape: `(float)fabs(a - b) <= 1e-4f` gives `fcomp ; test ah,41h ; jp`; the motion block is the thing's +0x60
// pointer with two C3DVectors at +0x0c / +0x18. The lookup key is stored in the dead argument slot ([esp+8]).
// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound @ 0x004365B0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include <math.h>
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
#include "engine/CAIStateGroup_MinionFindPersonalSpace.h"

bool CAIStateGroup_MinionFindPersonalSpace::IsSpaceInvader(const CThingCreatureBase& creature) const
{
    if (&creature && !creature.IsDead()) {
        const CTCPhysicsBase* physics = creature.GetPhysicsTC();
        if ((float)fabs(physics->GetPosition().X - physics->GetLastPosition().X) <= 1e-4f
            && (float)fabs(physics->GetPosition().Y - physics->GetLastPosition().Y) <= 1e-4f
            && (float)fabs(physics->GetPosition().Z - physics->GetLastPosition().Z) <= 1e-4f) {
            const CTCCreatureModeManager* modes;
            if (creature.PeekTC(&modes) && !modes->IsModeActive(NCreatureMode::MODE_SIT_CHAIR) && !modes->IsModeActive(NCreatureMode::MODE_SIT_BENCH))
                return true;
        }
    }
    return false;
}
