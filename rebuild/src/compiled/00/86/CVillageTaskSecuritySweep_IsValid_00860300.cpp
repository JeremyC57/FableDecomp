// CVillageTaskSecuritySweep::IsValid() const -- the sweep task is valid until it has been marked invalid
// Leaf: ?IsValid@CVillageTaskSecuritySweep@@UBE_NXZ
// Name fix (PLAN3 S2_E2Y, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CVillageTaskSecuritySweep);
//   the local model declares it public virtual const through the shared header's polymorphic branch (FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP, the define block of
//   the landed sibling 0x00860410), in place of the flat donor plus a derived plain member (HasBecomeInvalid stays at +0x30).
// Retail: Fable.exe @ 0x00860300, 11 bytes, thiscall plain `ret`, bool in al.
// Identity (proven): vtable slot 3 (+0x0C) of CVillageTaskSecuritySweep 0x0125A868 (read from Fable.exe); slots 2 and 4..8
// are the landed GetTaskType / IsTaskAvailable / IsThingInvolvedWithTask / RemoveThingFromTask / IsCreatureAssignedToTask /
// AssignCreatureToTask, and the only remaining no-argument bool virtual in Ego_r.pdb's name set for the class is
// ?IsValid@CVillageTaskSecuritySweep@@UBE_NXZ (its partner ?SetInvalid@CVillageTaskSecuritySweep@@QAEXXZ sets the flag).
// Callees: none.
// Layout: engine/CVillageTaskSecuritySweep.h (HasBecomeInvalid +0x30), its polymorphic FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP branch, which
// declares IsValid as the slot-3 virtual (retail `UBE`).
// Shape: `xor eax,eax ; test dl,dl ; sete al` is `!bool` of a byte member loaded into dl.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#include "engine/CThing.h"
#include "engine/CVillageTaskSecuritySweep.h"

bool CVillageTaskSecuritySweep::IsValid() const
{
    return !HasBecomeInvalid;
}