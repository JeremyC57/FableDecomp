// CTCWillEnflame::SetPTarget(CThing* target, bool isZTargetting) -- point PTarget at the target through a temporary CIntelligentPointer<CThing>, then record IsZTargetting
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A4350, length 78 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90 (on
// the temporary, then on PTarget), GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10.
// Vtable 0x01238C6C = CIntelligentPointer<CThing> (rtti-vtables.tsv): the inlined derived constructor's store.
// Identity: Ego_r.pdb CTCWillEnflame (byte packed): IsZTargetting +0x20 (a bool), PTarget +0x21 (CIntelligentPointer<CThing>, unaligned); no other class has an intelligent pointer at +0x21. Caller 0x008BA2BA. The manifest label "CTCAssassinRush::SetPTarget" is propagated.
// Shape: the landed AssignTarget family (0x007C76D0): an 8-byte stack CIntelligentPointer<CThing> built by
// the inline default constructor, pointed at the argument, read back into the member pointer and
// destroyed; the byte argument is stored after the temporary's destructor, so the temporary lives in
// an inner scope and the flag assignment follows it.
class CThing;
class CBaseObject;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


#pragma pack(push, 1)
class CTCWillEnflame { public:
    unsigned char           _pad00[0x20];                   // vptr, CTCBase, EnflameActionInitialised .. PItemRemoved
    bool                    IsZTargetting;                  // +0x20
    CBaseIntelligentPointer PTarget;                        // +0x21
    void SetPTarget(CThing* target, bool isZTargetting);
};
#pragma pack(pop)

void CTCWillEnflame::SetPTarget(CThing* target, bool isZTargetting)
{
    {
        CIntelligentPointer<CThing> pointer;
        pointer.SetPItem((CBaseObject*)target);
        PTarget.SetPItem(pointer.GetPItem());
    }
    IsZTargetting = isZTargetting;
}