// CAnimationEntry::operator=(const CAnimationEntry&) -- memberwise copy: three plain dwords, then the intrusive counted pointer
// Leaf: ??4CAnimationEntry@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00471A09, length 70 bytes.
// Callees: virtual slot 1 (+0x04) of the old component map (Destroy) when its count reaches zero.
// Layout: PDB CAnimationEntry (0x10): BankIndex, CDefString AnimName, CDefString GroupName,
// CIVCountedPointer<CAnimComponentMap> Components at +0x0c.
// Shape: the implicit memberwise assignment written out (so the symbol is emitted out of line); the counted
// pointer's operator= is `if (p != o.p) { Release(); p = o.p; if (p) ++p->count; }` with Release inlined
// (`dec [ecx+4] ; jne ; call [eax+4]`, then the null store). `and dword ptr [esi+0Ch],0` for the null store
// marks a size-optimised translation unit: #pragma optimize("s", on).
// Intrusive counted pointer (4 bytes): the pointee carries the count at +4.
// Unit: the member written out in engine/CAnimationEntry.h (FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY); the rows that use it hold an equal copy, so
// this copy is a pick-any COMDAT too.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#include "engine/CAnimationEntry.h"

namespace {
// Fidelity: scaffolding, not retail. It takes the member's address so that the compiler emits the inline body as a
// COMDAT. Internal to this TU (hashed name), never called.
CAnimationEntry& (CAnimationEntry::* ReferenceAssignment())(const CAnimationEntry&)
{
    return &CAnimationEntry::operator=;
}
}
