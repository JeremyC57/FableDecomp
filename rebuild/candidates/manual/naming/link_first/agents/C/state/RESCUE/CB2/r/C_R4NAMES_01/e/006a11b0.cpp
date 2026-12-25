// public: bool __thiscall CTCCarrying::HasCarrySlot(long) const
// Leaf: ?HasCarrySlot@CTCCarrying@@QBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A11B0, oracle length 51 bytes.
// Callees: CVectorMap<long,CIntelligentPointer<CThing>>::LowerBound(const long&) @ 0x006A2A10 (manifest).
// Identity: the manifest label "C3DMeshStats::HasDummyObject" is propagated and rejected. The neighbours
// (0x006A1120 CTCCarrying::GetCarriedThing(long), 0x006A1330 CTCCarrying::IsSlotPrimarySlot(long)) and the PDB
// layout (struct_layouts_egor.tsv: CTCCarrying +0xC CarrySlots = CVectorMap<long,CIntelligentPointer<CThing>>)
// fix the class; the signed `jge` is the long key compare. The leaf is descriptive (the PDB has no function names).
//
// Retail bytes:  push esi ; push edi ; mov edi,ecx ; lea eax,[esp+0Ch] ; lea esi,[edi+0Ch] ; push eax ; mov ecx,esi ; call LowerBound ;
//                mov esi,[esi+4] ; cmp eax,esi ; je E ; mov ecx,[esp+0Ch] ; cmp ecx,[eax] ; jge K ; E: mov eax,esi ; K: mov ecx,[edi+10h] ;
//                xor edx,edx ; cmp eax,ecx ; setne dl ; pop edi ; mov al,dl ; pop esi ; ret 4
// Shape: the map's Find() is inlined -- lower bound, then "not found" when the bound is end() or the key
// sorts before the element's key -- and the result is compared with end() (re-read from the map, the
// retail vector's `last` pointer at +4) to give the bool.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"

bool CTCCarrying::HasCarrySlot(long slot) const
{
    return CarrySlots.Find(slot) != CarrySlots.end();
}
