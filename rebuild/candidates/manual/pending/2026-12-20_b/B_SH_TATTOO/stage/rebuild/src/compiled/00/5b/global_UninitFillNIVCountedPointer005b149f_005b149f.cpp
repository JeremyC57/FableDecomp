// _global::UninitFillN_IVCountedPointer_005b149f(SIVCountedPointer_005b149f* first, unsigned int n, const SIVCountedPointer_005b149f& x, const __false_type&) -- STLport __uninitialized_fill_n<CIVCountedPointer<T>*> in a size-optimised TU: copy-construct n intrusive counted pointers (add-ref each), return first + n
// Leaf: ??$__uninitialized_fill_n@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@IV1@@std@@YIPAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B149F, length 36 bytes, `ret 8`.
// Callers: one site, 0x005B32EA in the vector reallocate-and-copy helper 0x005B3275 (catalog "Tattoo_ReallocateAndCopy";
//   `push &tag ; push &x ; mov ecx,first ; call`). Both functions start at unaligned addresses: a size-optimised TU.
// Identity: the catalog label `_Uninit_fill_n<pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>>*, ...>` is
//   propagated. The 4-byte element is a CIVCountedPointer<T> (intrusive count at +4 of the pointee); T is not named here.
//   Byte twin of 0x005F7A1D (another size-optimised TU).
// Shape: STLport 4.x `__uninitialized_fill_n(first, n, x, const __false_type&)`, `__fastcall` (first in ecx -> eax as `cur`,
//   n in edx -> ecx counted down, &x and the tag reference on the stack). Under `#pragma optimize("s", on)` no callee-saved
//   register is opened, so &x is re-read from its argument slot every iteration (`mov edx,[esp+4] ; mov edx,[edx]`) and
//   the loop head is not aligned; the pointer's user copy constructor adds the reference; placement-new null test.
// B_SH_TATTOO (2026-12-22): renamed to std::__uninitialized_fill_n over CDefPointer<const CThingBaseDef> and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;
template CDefPointer<const CThingBaseDef>* __fastcall std::__uninitialized_fill_n(CDefPointer<const CThingBaseDef>*, unsigned int, const CDefPointer<const CThingBaseDef>&, const std::__false_type&);
