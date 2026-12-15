// CTCHeroCentre::OnCreate() -- passes the member at +0xc by address to the method @ 0x0077E430 of the object at +0x70 of the object at +0x4
// Leaf: ?OnCreate@CTCHeroCentre@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077D3D0, oracle length 16 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  lea eax, [ecx + 0xc] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x77e430 ; ret 
// Tiny-body shape `RegisterWith` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
// Name fix (PLAN3 S2_SPLIT26): the callee 0x0077E430 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCHeroCentreDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHeroCentreDef@@@@@Z
//   (was the generated stand-in ?Register_0077e430@CRegistry@@QAEXPAUSEntry@@@Z). Letters only: the row keeps its tiny-body model; the def side takes the
//   shared headers (CDefClassBase's GetSubDef member template, declared with no body here, so this object emits no copy and calls the
//   home; CDefPointer; CThingBaseDef as the parent thing's PBaseDef at +0x70) and the +0xc member is the Ego_r CTCHeroCentre::PDef,
//   CDefPointer<const CHeroCentreDef>.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
class CHeroCentreDef;

struct COwner {
    unsigned char _pad[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;   // +0x70 (Ego_r CThing::PBaseDef)
};

class CTCHeroCentre { public:
    unsigned char _pad0[0x4];
    COwner* m_pOwner;                      // +0x4
    unsigned char _pad1[0x4];
    CDefPointer<const CHeroCentreDef> PDef;   // +0xc (Ego_r CTCHeroCentre::PDef)
    void OnCreate();
};

void CTCHeroCentre::OnCreate()
{
    m_pOwner->PBaseDef->GetSubDef(&PDef);
}