// CTCAssassinRush::SetPTarget(CThing* target, bool isZTargetting) -- point PTarget at the target through a temporary CIntelligentPointer<CThing>, then record IsZTargetting
// Leaf: ?SetPTarget@CTCAssassinRush@@QAEXPAVCThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A9AB0, length 81 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90 (on
// the temporary, then on PTarget), GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10.
// Vtable 0x01238C6C = CIntelligentPointer<CThing> (rtti-vtables.tsv): the inlined derived constructor's store.
// Identity: Ego_r.pdb CTCAssassinRush: PTarget +0xc, IsZTargetting PDB +0xa1 = retail +0x9d (ItemAlphaList is a 12-byte vector in retail). Called from 0x008CD4DC.
// Shape: the assignment of a CThing* builds a temporary CIntelligentPointer<CThing> (base constructor, class table 0x01238C6C, SetPItem),
//   the inline operator= copies it (GetPItem, SetPItem) and the temporary is destroyed by the base destructor
//   before the flag is stored.
// The class and its members come from the shared header.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CTCASSASSINRUSH_SETPTARGET
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
class CSpecialAbilitiesAssassinRushDef;
class CCreatureActionBase;
class CThingCreatureBase;
class CTCPhysicsBase;
#include "engine/CTCAssassinRush.h"

void CTCAssassinRush::SetPTarget(CThing* target, bool isZTargetting)
{
    PTarget = target;
    IsZTargetting = isZTargetting;
}
