// CTCVolumeContainmentTracker::OnCreate() -- fetch the CTCVolumeContainmentTrackerDef from the parent thing's base def into PDef
// Leaf: ?OnCreate@CTCVolumeContainmentTracker@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00785150.
// Retail bytes:  lea eax, [ecx + 0x1c] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x785010 ; ret 
// Callee: CDefClassBase::GetSubDef<CTCVolumeContainmentTrackerDef> @ 0x00785010 (Ego_r / FableWin ??$GetSubDef@VCTCVolumeContainmentTrackerDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTCVolumeContainmentTrackerDef@@@@@Z), on the parent thing's base def
//   (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnCreate@CTCVolumeContainmentTracker@@UAEXXZ (release tc_volume_containment_tracker.obj, 19 bytes in Ego_r), the CTCBase slot-4 override
//   (??_7CTCVolumeContainmentTracker@@6B@ 0x0126B66C slot 4 = 0x00785150, rtti-vtables-full.tsv; Ego_r CTCVolumeContainmentTracker::PDef +0x1C, CDefPointer<CTCVolumeContainmentTrackerDef const>); was ?OnCreate@CTCVolumeContainmentTracker@@QAEXXZ.
//   The class is the shared engine/CTCVolumeContainmentTracker.h (opt-ins FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE); the generated local tiny-body model is gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCVolumeContainmentTracker.h"

void CTCVolumeContainmentTracker::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}
