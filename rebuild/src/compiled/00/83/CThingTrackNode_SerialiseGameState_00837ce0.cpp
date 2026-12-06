// CThingTrackNode::SerialiseGameState(CPersistContext&) -- outside the save modes make sure the village-member component exists, serialise the
//   CThingPhysical base; on success (again outside the save modes) make sure the standard-physics component exists, then transfer the two node
//   UIDs, the two node thing-file IDs, the start / end flags (defaults 0 / false) and TrackName
// Leaf: ?SerialiseGameState@CThingTrackNode@@UAE_NAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00837CE0, 349 bytes, `ret 4`. ??_7CThingTrackNode 0x01272CE4 slot 3.
//   Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 (the AddTC name temporaries), CThing::AddTC 0x004C9D60,
//   CThingPhysical::SerialiseGameState 0x006A5AF0, CPersistContext::Transfer<unsigned __int64> 0x0044BB00 / <long> 0x00410BE0 / <bool>
//   0x004045C0 (name, value, default) and the two-argument Transfer<CCharString> 0x00411010.
// Respell (agent BEH25, 2026-12-06, the 0x00837C70 unit): was the made-up non-virtual ?SerialiseGameState@CThingTrackNode@@QAE_NPAVCPersistContext@@@Z
//   over local CPersistContext / CThingPhysical / CThingTrackNode models; now Ego_r.pdb (0x0082B900) + FableWin.pdb (0x027FC450)
//   ?SerialiseGameState@CThingTrackNode@@UAE_NAAVCPersistContext@@@Z (public virtual, engine/CThingTrackNode.h _OVERRIDES) on the shared
//   engine/CThing.h / CThingPhysical.h / CPersistContext.h. The base call binds 0x006A5AF0's self ?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z
//   (Ego_r + FableWin) qualified; the two-argument TrackName transfer binds Ego_r + FableWin ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_CTOR
#define FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_string.h"
#include "engine/CThingTrackNode.h"
#include "engine/CPersistContext.h"

bool CThingTrackNode::SerialiseGameState(CPersistContext& context)
{
    if (!context.IsSaving())
        AddTC("CTCVillageMember", false, 0);
    if (CThingPhysical::SerialiseGameState(context)) {
        if (!context.IsSaving())
            AddTC("CTCPhysicsStandard", false, 0);
        context.Transfer<unsigned __int64>("NextNodeUID", NextNodeUID, 0);
        context.Transfer<unsigned __int64>("PreviousNodeUID", PreviousNodeUID, 0);
        context.Transfer<long>("NextNodeThingFileID", NextNodeThingFileID, 0);
        context.Transfer<long>("PreviousNodeThingFileID", PreviousNodeThingFileID, 0);
        context.Transfer<bool>("IsStart", IsStart, false);
        context.Transfer<bool>("IsEnd", IsEnd, false);
        context.Transfer("TrackName", TrackName);
        return true;
    }
    return false;
}
