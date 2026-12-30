// Leaf: ?SetTargetable@CTCChest@@AAEX_N@Z
// CThingOwner_007504e0::SetInterface9Flag(bool value) -- writes a flag byte (+0x10) on the owned thing's interface-9 component when the thing has that interface
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007504E0, length 63 bytes.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (landed callers).
// The manifest label "CAIStateGroupBase::SetPushableByHero" is propagated and rejected: here
// +0x04 of `this` is the thing itself (CAIStateGroupBase::PBrain would need another hop to the
// creature, as 0x0097E330 does). The body is the thing's inline GetInterface(type, &out) of the
// landed 0x007BEA08 family: the presence bitset at +0x20 is tested on the raw masked word
// (type 9 -> word 0, bit 9: `test ch,2`), the sorted interface map at +0x44 is searched with
// LowerBound (end or a larger key -> the end entry), the component goes to the out pointer (eax)
// and `true` folds the caller's `if`. The type key lives in the `push ecx` frame slot and the
// map pointer is a named local (esi). A direct `it->component->flag = value` allocates the
// component in ecx instead; the out-parameter form is what keeps it in eax.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCCHEST_MEMBERS
#define FABLE_RETAIL_CTCCHEST_SETTARGETABLE_ONE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCChest.h"
#include "engine/CTCTargeted.h"

void CTCChest::SetTargetable(bool targetable)
{
    CTCTargeted* targeted;
    if (ParentThing->GetTC(TCI_TARGETED, &targeted))
        targeted->SetTargetable(targetable);
}
