// CTCVolumeContainmentTracker::OnCreate() -- passes the member at +0x1c by address to the method @ 0x00785010 of the object at +0x70 of the object at +0x4
// Leaf: ?OnCreate@CTCVolumeContainmentTracker@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00785150, oracle length 16 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  lea eax, [ecx + 0x1c] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x785010 ; ret 
// Tiny-body shape `RegisterWith` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
// Name fix (PLAN3 S2_SPLIT26): the callee 0x00785010 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCTCVolumeContainmentTrackerDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTCVolumeContainmentTrackerDef@@@@@Z
//   (was the generated stand-in ?Register_00785010@CRegistry@@QAEXPAUSEntry@@@Z). Letters only: the row keeps its tiny-body model; the def side takes the
//   shared headers (CDefClassBase's GetSubDef member template, declared with no body here, so this object emits no copy and calls the
//   home; CDefPointer; CThingBaseDef as the parent thing's PBaseDef at +0x70) and the +0x1c member is the Ego_r CTCVolumeContainmentTracker::PDef,
//   CDefPointer<const CTCVolumeContainmentTrackerDef>.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
class CTCVolumeContainmentTrackerDef;

struct COwner {
    unsigned char _pad[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;   // +0x70 (Ego_r CThing::PBaseDef)
};

class CTCVolumeContainmentTracker { public:
    unsigned char _pad0[0x4];
    COwner* m_pOwner;                      // +0x4
    unsigned char _pad1[0x14];
    CDefPointer<const CTCVolumeContainmentTrackerDef> PDef;   // +0x1c (Ego_r CTCVolumeContainmentTracker::PDef)
    void OnCreate();
};

void CTCVolumeContainmentTracker::OnCreate()
{
    m_pOwner->PBaseDef->GetSubDef(&PDef);
}