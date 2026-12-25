// std::__uninitialized_copy(const CShoveHaPennyRegionDef* first, const CShoveHaPennyRegionDef* last, CShoveHaPennyRegionDef* result, const __false_type&) -- STLport copy-construct a range of shove-ha'penny region defs into raw storage (base def copy, vptr, Start, Score); returns the end of the copies
// Leaf: ??$__uninitialized_copy@PBVCShoveHaPennyRegionDef@@PAV1@@std@@YIPAVCShoveHaPennyRegionDef@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D22F0, 64 bytes, /Gr __fastcall (first in ecx, last in edx, result and the
//   tag reference on the stack, `ret 8`).
// Identity: the 48-byte element's copy writes vtable 0x0124383C, which rtti-vtables.tsv gives to
//   CShoveHaPennyRegionDef (Ego_r.pdb: 48 bytes, CDefClassBase then float Start +0x28, float Score +0x2c). Callers are
//   the vector<CShoveHaPennyRegionDef> growth paths 0x007D23B0 / 0x007D24F0. The catalog label
//   "_Copy_backward<CBrainUpdateZone*,CBrainUpdateZone*>" (and the callers' "CBrainUpdateZone" labels) are propagated.
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C.
// Layout: engine/CShoveHaPennyRegionDef.h with its whole class table.
// Shape: STLport `for (; __first != __last; ++__first, ++__cur) _Construct(&*__cur, *__first); return __cur;` (no EH:
//   the try/unwind is compiled out) -- placement-new null test, the implicit copy constructor (base copy call, vptr,
//   the two floats moved as dwords).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CShoveHaPennyRegionDef.h"

#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail. Never called. VC7.1 writes the deleting destructor with the setting of the first function that uses the class table;
// the one of Fable.exe is written for size.
CShoveHaPennyRegionDef* FirstUse(const CShoveHaPennyRegionDef& other) { return new CShoveHaPennyRegionDef(other); }
}
#pragma optimize("", on)

inline void* operator new(unsigned int, void* p) { return p; }

namespace std {
struct __false_type { __false_type() { } };
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }

template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result,
                                             const __false_type&)
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}

template CShoveHaPennyRegionDef* __fastcall __uninitialized_copy<const CShoveHaPennyRegionDef*, CShoveHaPennyRegionDef*>(
    const CShoveHaPennyRegionDef*, const CShoveHaPennyRegionDef*, CShoveHaPennyRegionDef*, const __false_type&);
}