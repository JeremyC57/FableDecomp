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
// Naming (wfr3 C06): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCHeroCentreDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHeroCentreDef@@@@@Z, the target's own self (was the stand-in ?Register_0077e430@CRegistry@@QAEXPAUSEntry@@@Z
//   over the generated CRegistry / SEntry stand-ins). CHeroCentreDef is only named here (forward declaration).
//   The generated shape is CTCHeroCentre::OnCreate's sub-def fetch: the owner at +0x4 is the parent thing, its +0x70 the thing's
//   def class, the member at +0xc the component's CDefPointer<const CHeroCentreDef>; the bool result is dropped.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
class CHeroCentreDef;

struct COwner {
    unsigned char _pad[0x70];
    CDefClassBase* m_pRegistry;            // +0x70 (the thing's def class)
};

class CTCHeroCentre { public:
    unsigned char _pad0[0x4];
    COwner* m_pOwner;                      // +0x4
    unsigned char _pad1[0x4];
    CDefPointer<const CHeroCentreDef> m_entry;   // +0xc
    void OnCreate();
};

void CTCHeroCentre::OnCreate()
{
    m_pOwner->m_pRegistry->GetSubDef(&m_entry);
}