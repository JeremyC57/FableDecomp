// std::__linear_insert<CTargetPoint*, CTargetPoint, CThingCompare_BestForTargeting2>(CTargetPoint*, CTargetPoint*, CTargetPoint, CThingCompare_BestForTargeting2) -- STLport insertion-sort step: if val beats *first, shift [first,last) up one and put val at first, else the unguarded linear insert from last
// Leaf: ??$__linear_insert@PAVCTargetPoint@NPlayerTargeting@@V12@VCThingCompare_BestForTargeting2@@@std@@YIXPAVCTargetPoint@NPlayerTargeting@@0V12@VCThingCompare_BestForTargeting2@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080AA60, 219 bytes, __fastcall (first in ecx, last in edx; the 0x1C-byte value
//   and the 0x34-byte comparator by value on the stack, `ret 50h`). Catalogued std_insert_WithComparison.
// Types (Ego_r.pdb): NPlayerTargeting::CTargetPoint (28 bytes) = PThing CIntelligentPointer<CThing> +0, Index +8,
//   TargetingPosition C3DVector +0xC, FrameRejected +0x18; CThingCompare_BestForTargeting2 (52 bytes), as the landed
//   copy constructor 0x007F9730.
// Callees: CThingCompare_BestForTargeting2::operator()(const CTargetPoint&, const CTargetPoint&) @ 0x008098B0,
//   __copy_backward (fastcall, manifest _Move_backward<CTargetPoint*,...>) @ 0x008076D0, CBaseIntelligentPointer
//   GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / ctor 0x00A01B10 / dtor 0x00A01C10, the comparator copy constructor
//   0x007F9730, __unguarded_linear_insert (fastcall; manifest NPlayerTargeting_InsertTargetPoint) @ 0x0080A340.
// Shape: (1) the empty random_access_iterator_tag of copy_backward is homed in the LIVE `__val` argument slot
//   (`lea ecx,[esp+10h]` = &__val) only with the real __copy_backward body out of line in the TU (an extern
//   declaration gives it its own `push ecx` frame word); the tag needs a user constructor (no zero byte store).
//   (2) `*__first = __val` is CTargetPoint's assignment: SetPItem(GetPItem()) then Index, the C3DVector through
//   `lea ecx,[esi+0Ch]` (implicit C3DVector assignment) and FrameRejected; (3) the by-value copy for the else arm is
//   CTargetPoint's copy constructor expanded in the argument area: CBaseIntelligentPointer() + the derived vtable
//   store + SetPItem, then direct dword stores -- the C3DVector user copy constructor gives the direct stores, and
//   the CTargetPoint / CIntelligentPointer copy and assignment must be __forceinline (VC7.1 otherwise calls an
//   out-of-line copy); the comparator copy is the out-of-line 0x007F9730. Only `__val` is destroyed here (the
//   comparator's destructor is trivial); the derived pointer declares no destructor, so no vtable reset.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_TARGETING_COMPARATOR_OUT_OF_LINE_COPY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/CThingCompare_BestForTargeting2.h"
using NPlayerTargeting::CTargetPoint;
template void __fastcall std::__linear_insert(CTargetPoint*, CTargetPoint*, CTargetPoint, CThingCompare_BestForTargeting2);
