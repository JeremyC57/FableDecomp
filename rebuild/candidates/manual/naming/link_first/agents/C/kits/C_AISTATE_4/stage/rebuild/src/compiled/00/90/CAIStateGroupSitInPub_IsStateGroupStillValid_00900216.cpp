// CAIStateGroup_SitInPub::IsStateGroupStillValid() const -- as long as it is pub time
// Leaf: ?IsStateGroupStillValid@CAIStateGroup_SitInPub@@MBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00900216, 5 bytes: a jump to IsPubTime 0x0094B730; slot 14 of the class table 0x0128BF04. Name and access: Ego_r.pdb and FableWin.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_SitInPub.h, in place of a stand-in function or class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_SITINPUB
#include "engine/CAIStateGroup_SitInPub.h"

bool CAIStateGroup_SitInPub::IsStateGroupStillValid() const
{
    return IsPubTime();
}
