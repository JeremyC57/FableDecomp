// std::vector<std::pair<C3DVector, CCharString> >::erase(iterator first, iterator last) -- the tail goes down onto the gap, what stays behind it is destroyed (STLport 4.6 _vector.h, stlport/fable_containers.h), explicit instantiation
// Leaf: ?erase@?$vector@U?$pair@VC3DVector@@VCCharString@@@std@@V?$allocator@U?$pair@VC3DVector@@VCCharString@@@std@@@2@@std@@QAEPAU?$pair@VC3DVector@@VCCharString@@@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656837, 55 bytes, thiscall, `ret 8`, compiled for size with a frame pointer; two calls, at 0x0064DDB2 in CDrawMiniMap::UpdateRegionExitNames 0x0064DD9A and at 0x00656D05 in 0x00656CAA. Callees: __copy 0x00655828 and __destroy_aux 0x00440BD0.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Inline-budget: __declspec(noinline) on __destroy_aux -- 0x0065685D, the one call in this row, is a call in Fable.exe.
// VC7.1 compiles every template instance with the settings at the end of the file. __destroy_aux 0x00440BD0 has the default ones in Fable.exe, so it stands here with
// the template's own text as an explicit inline specialization. erase must see its body: with a declaration only the tag of that call gets another byte of the
// stack, `lea eax, [ebp + 0Fh]` in place of `lea eax, [ebp + 0Bh]` at 0x00656857.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
typedef std::pair<C3DVector, CCharString> TPositionAndName;

#ifdef _MSC_VER
template<> inline __declspec(noinline)
#else
template<> inline
#endif
void FABLE_FASTCALL std::__destroy_aux(TPositionAndName* first, TPositionAndName* last, const std::__false_type&)
{
    for (; first != last; ++first)
        _Destroy(&*first);
}
#pragma optimize("s", on)
template TPositionAndName* std::vector<TPositionAndName>::erase(TPositionAndName*, TPositionAndName*);
