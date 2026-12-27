// CAIStateGroup_SitInPub::IsPubTime() const -- always true
// Leaf: ?IsPubTime@CAIStateGroup_SitInPub@@ABE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0094B730, 3 bytes, thiscall. Name and access: Ego_r.pdb 0x0096FA60 and FableWin.pdb 0x02BC6130; its only caller is IsStateGroupStillValid 0x00900216, a jump to it in Ego_r.exe (0x0091D321) too.
// Class (account C, 2026-12-26): engine/CAIStateGroup_SitInPub.h, in place of a stand-in function or class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_SITINPUB
#include "engine/CAIStateGroup_SitInPub.h"

bool CAIStateGroup_SitInPub::IsPubTime() const
{
    return true;
}
