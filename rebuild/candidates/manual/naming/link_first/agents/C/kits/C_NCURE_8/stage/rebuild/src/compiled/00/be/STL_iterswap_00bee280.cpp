// std::iter_swap(CDecalEntry* a, CDecalEntry* b) -- swap two ((long, long), CEngineTextureDecal) entries through a temporary copy
// Leaf: ??$iter_swap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE280, 146 bytes, `ret` (both pointers in ecx/edx).
// Callees: vector<CCompositeBlendDesc> copy constructor @ 0x005BB346 (out of line here), operator= @ 0x006CADE0 (twice),
// free @ 0x00BFEA14 (the temporary's blend vector).
// Label: the manifest's "swap<CEngineTextureDecal>" is the Ego_r.pdb (Dinkumware) name of a different helper; retail is
// STLport's iter_swap (caller: __unguarded_partition @ 0x00BEEC60, this chunk). Element: see 0x00BEE320.
// Shape: STLport 4.6 iter_swap with __iter_swap inline (`__forceinline`: VC7.1 keeps it out of line otherwise): `T tmp =
// *a; *a = *b; *b = tmp;`.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY   // retail calls the blend vector copy 0x005BB346
#include "fable_compiler.h"
#include <new>
#include <stddef.h>
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, long> CDecalKey;
typedef std::pair<CDecalKey, CEngineTextureDecal> CDecalEntry;   // 0x1c bytes

typedef CKeyPairCompareLess<CDecalKey, CEngineTextureDecal> CDecalEntryLess;

namespace std {
template <class ForwardIter1, class ForwardIter2, class T>
FABLE_FORCEINLINE void __iter_swap(ForwardIter1 a, ForwardIter2 b, T*)
{
    T tmp = *a;
    *a = *b;
    *b = tmp;
}

template <class ForwardIter1, class ForwardIter2>
void iter_swap(ForwardIter1 a, ForwardIter2 b)
{
    __iter_swap(a, b, (CDecalEntry*)0);
}
}   // namespace std

template void std::iter_swap(CDecalEntry*, CDecalEntry*);