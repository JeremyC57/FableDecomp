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
// Verifier probe (C06 verify): the owner at +0x4 is the engine/CThing.h thing; its def is read in place through PeekBaseDef (+0x70).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
class CHeroCentreDef;

class CTCHeroCentre { public:
    unsigned char _pad0[0x4];
    CThing* m_pOwner;                      // +0x4
    unsigned char _pad1[0x4];
    CDefPointer<const CHeroCentreDef> m_entry;   // +0xc
    void OnCreate();
};

void CTCHeroCentre::OnCreate()
{
    m_pOwner->PeekBaseDef().GetSubDef(&m_entry);
}
