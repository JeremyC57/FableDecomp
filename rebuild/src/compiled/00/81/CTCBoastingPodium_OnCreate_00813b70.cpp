// CTCBoastingPodium::OnCreate() -- passes the member at +0x28 by address to the method @ 0x008148C0 of the object at +0x70 of the object at +0x4
// Leaf: ?OnCreate@CTCBoastingPodium@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00813B70, oracle length 16 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  lea eax, [ecx + 0x28] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x8148c0 ; ret 
// Tiny-body shape `RegisterWith` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
// Name fix (PLAN3 S2_SPLIT26): the callee 0x008148C0 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCBoastingPodiumDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCBoastingPodiumDef@@@@@Z
//   (was the generated stand-in ?Register_008148c0@CRegistry@@QAEXPAUSEntry@@@Z). Letters only: the row keeps its tiny-body model; the def side takes the
//   shared headers (CDefClassBase's GetSubDef member template, declared with no body here, so this object emits no copy and calls the
//   home; CDefPointer; CThingBaseDef as the parent thing's PBaseDef at +0x70) and the +0x28 member is the Ego_r CTCBoastingPodium::PDef (Ego_r +0x2C, the vector 4 bytes larger),
//   CDefPointer<const CBoastingPodiumDef>.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
class CBoastingPodiumDef;

struct COwner {
    unsigned char _pad[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;   // +0x70 (Ego_r CThing::PBaseDef)
};

class CTCBoastingPodium { public:
    unsigned char _pad0[0x4];
    COwner* m_pOwner;                      // +0x4
    unsigned char _pad1[0x20];
    CDefPointer<const CBoastingPodiumDef> PDef;   // +0x28 (Ego_r CTCBoastingPodium::PDef, +0x2C there: the retail CVectorMap at +0x0C is 4 bytes smaller)
    void OnCreate();
};

void CTCBoastingPodium::OnCreate()
{
    m_pOwner->PBaseDef->GetSubDef(&PDef);
}