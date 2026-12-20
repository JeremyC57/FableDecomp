// CAIStateGroup_NonVillageGuardPatrol::IsRunnable() -- runnable when a "MoveTrack" track node lies in the 10m square around the creature:
//   latch the nearest one as the patrol node
// Leaf: ?IsRunnable@CAIStateGroup_NonVillageGuardPatrol@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093CC60, length 336 bytes (+ int3 padding).
// Callees: CThing::GetPos @ 0x004C73D0 (five times), __ftol2 @ 0x00BFEA70, CCharString(const char*, long) @ 0x0099EBF0 ("MoveTrack"
//   @ 0x012925BC) / copy ctor @ 0x0099EC30 (the filter's TrackName) / ~CCharString @ 0x0099EAE0, CAIStateGroupBase::PeekThingSearchTools
//   @ 0x008FD000, CThingSearchTools::GetPBestThingInRoughArea<CThingFilter_HasTrackName, CThingCompare_Nearest, CThingTrackNode> @ 0x0093CDB0
//   (Ego_r.pdb + FableWin.pdb), CBaseIntelligentPointer ctor / SetPItem / GetPItem / dtor (the temporary, vtable 0x0125A894).
// Globals: 5.0f @ 0x012462A8.
// Shape: the box's four truncated bounds evaluate right to left with the creature loaded once; the track name is a named CCharString
//   copied into the filter temporary; arguments right to left (the comparator copies the position, then the filter); the hit is latched
//   through a CIntelligentPointer temporary.
// B3 (group 2, binder of 0x0093CDB0): was a local model (CAIStateGroupBase / CAIBrain / C2DBoxI / filter / comparator / pointer stand-ins)
//   whose same-TU noinline stand-in ?GetPBestThingInRoughArea@CThingSearchTools@@QBE_NABVC2DBoxI@@...@Z called a sink. Now on the shared
//   headers (engine/CAIStateGroup_NonVillageGuardPatrol.h, engine/CThingFilter_HasTrackName.h, landed c08aa7a7c9): the template body is the header's
//   (BESTROUGH_BODY, the opt-ins of row 0x0093CDB0, so this TU's pick-any copy is identical to the row's), the comparator's operator() is
//   visible but out of line (CTHINGCOMPARE_NEAREST_OUTOFLINE_BODY: needed for the Pos load order, and its copy is retail 0x0093C9A0's), and
//   the pointer temporary's constructor / ??_G copies are retail's size-built ones (..._POINTER_OWNER).
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_CTHINGTRACKNODE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL
#define FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_POINTER_OWNER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CThingTrackNode.h"
#include "engine/CThingFilter_HasTrackName.h"
#include "engine/CAIStateGroup_NonVillageGuardPatrol.h"
bool CAIStateGroup_NonVillageGuardPatrol::IsRunnable()
{
    C2DBoxI area((long)(GetCreature().GetPos().X - 5.0f), (long)(GetCreature().GetPos().Y - 5.0f),
                 (long)(GetCreature().GetPos().X + 5.0f), (long)(GetCreature().GetPos().Y + 5.0f));
    CThingTrackNode* node = 0;
    bool found;
    {
        CCharString track("MoveTrack");
        found = PeekThingSearchTools().GetPBestThingInRoughArea(area, CThingFilter_HasTrackName(track),
            CThingCompare_Nearest(GetCreature().GetPos()), &node);
    }
    if (found) {
        CurrentGuardpostThing = CIntelligentPointer<const CThingTrackNode>(node);
        return true;
    }
    return false;
}
