// CTCDecapitation::OnCreate() -- passes the member at +0x10 by address to the method @ 0x007EFC50 of the object at +0x70 of the object at +0x4
// Leaf: ?OnCreate@CTCDecapitation@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EF700, oracle length 16 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  lea eax, [ecx + 0x10] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x7efc50 ; ret 
// Tiny-body shape `RegisterWith` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
// Name fix (PLAN3 S2_SPLIT26): the callee 0x007EFC50 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCDecapitationDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCDecapitationDef@@@@@Z
//   (was the generated stand-in ?Register_007efc50@CRegistry@@QAEXPAUSEntry@@@Z). Letters only: the row keeps its tiny-body model; the def side takes the
//   shared headers (CDefClassBase's GetSubDef member template, declared with no body here, so this object emits no copy and calls the
//   home; CDefPointer; CThingBaseDef as the parent thing's PBaseDef at +0x70) and the +0x10 member is the Ego_r CTCDecapitation::PDef,
//   CDefPointer<const CDecapitationDef>.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
class CDecapitationDef;

struct COwner {
    unsigned char _pad[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;   // +0x70 (Ego_r CThing::PBaseDef)
};

class CTCDecapitation { public:
    unsigned char _pad0[0x4];
    COwner* m_pOwner;                      // +0x4
    unsigned char _pad1[0x8];
    CDefPointer<const CDecapitationDef> PDef;   // +0x10 (Ego_r CTCDecapitation::PDef)
    void OnCreate();
};

void CTCDecapitation::OnCreate()
{
    m_pOwner->PBaseDef->GetSubDef(&PDef);
}