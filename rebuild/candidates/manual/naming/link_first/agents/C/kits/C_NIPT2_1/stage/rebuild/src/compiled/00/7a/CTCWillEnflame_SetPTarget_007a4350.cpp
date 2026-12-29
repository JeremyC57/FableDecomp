// CTCWillEnflame::SetPTarget(CThing* target, bool isZTargetting) -- point PTarget at the target through a temporary CIntelligentPointer<CThing>, then record IsZTargetting
// Leaf: ?SetPTarget@CTCWillEnflame@@QAEXPAVCThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A4350, length 78 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90 (on
// the temporary, then on PTarget), GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10.
// Vtable 0x01238C6C = CIntelligentPointer<CThing> (rtti-vtables.tsv): the inlined derived constructor's store.
// Identity: Ego_r.pdb CTCWillEnflame (byte packed): IsZTargetting +0x20 (a bool), PTarget +0x21 (CIntelligentPointer<CThing>, unaligned); no other class has an intelligent pointer at +0x21. Caller 0x008BA2BA. The manifest label "CTCAssassinRush::SetPTarget" is propagated.
// Shape: the assignment of a CThing* builds a temporary CIntelligentPointer<CThing> (base constructor, class table 0x01238C6C, SetPItem),
//   the inline operator= copies it (GetPItem, SetPItem) and the temporary is destroyed by the base destructor
//   before the flag is stored.
// The class and its members come from the shared header.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CTCWILLENFLAME_SETPTARGET
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CTCWillEnflame.h"

void CTCWillEnflame::SetPTarget(CThing* target, bool isZTargetting)
{
    PTarget = target;
    IsZTargetting = isZTargetting;
}
