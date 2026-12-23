// std::__uninitialized_fill_n for CDefPointer<const CThingBaseDef> -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@IV1@@std@@YIPAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B149F, length 36 bytes, `ret 8`.
// Callers: one site, 0x005B32EA in the vector reallocate-and-copy helper 0x005B3275 (catalog "Tattoo_ReallocateAndCopy";
//   `push &tag ; push &x ; mov ecx,first ; call`). Both functions start at unaligned addresses: a size-optimised TU.
// Identity: the catalog label `_Uninit_fill_n<pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>>*, ...>` is
//   propagated. The 4-byte element is a CIVCountedPointer<T> (intrusive count at +4 of the pointee); T is not named here.
//   Byte twin of 0x005F7A1D (another size-optimised TU).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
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
