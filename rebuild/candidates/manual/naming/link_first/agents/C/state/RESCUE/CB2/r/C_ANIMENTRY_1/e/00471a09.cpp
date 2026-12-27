// CAnimationEntry::operator=(const CAnimationEntry&) -- memberwise copy: three plain dwords, then the counted pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00471A09, length 70 bytes.
// Name: compiler-generated: neither class record has an operator=, and FableWin.pdb has no lines for it (0x019F9EFB, definition_manager.obj).
// Callees: virtual slot 1 (+0x04) of the old component map when its count reaches zero.
// Shape: `and dword ptr [esi+0Ch],0` for the null store marks a size-optimised translation unit: #pragma optimize("s", on). The counted pointer's
//   operator= and Release are expanded.
// Leaf: ??4CAnimationEntry@@QAEAAV0@ABV0@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#include "engine/CAnimationEntry.h"
#pragma optimize("s", on)

// A helper that Fable.exe does not have: the assignment makes the compiler write the implicit operator out, which is this row.
namespace {
template<class T> void assign(T* to, const T* from) { *to = *from; }
template void assign<CAnimationEntry>(CAnimationEntry*, const CAnimationEntry*);
}
