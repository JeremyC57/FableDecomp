// std::vector<CTargetPoint>::_M_insert_overflow(CTargetPoint* position, const CTargetPoint& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport vector growth for the player-targeting target points: allocate old_size + max(old_size, fill_len), copy the head, construct the fill_len copies of x, copy the tail unless inserting at the end, destroy (release each thing pointer) and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@VCTargetPoint@NPlayerTargeting@@V?$allocator@VCTargetPoint@NPlayerTargeting@@@std@@@std@@IAEXPAVCTargetPoint@NPlayerTargeting@@ABV34@ABU__false_type@2@I_N@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008092D0, 256 bytes, thiscall `ret 14h`.
// Identity: the overflow path of the landed push_back 0x00809970 (`push 1 ; push 1 ; push &tag ; push x ; push
//   finish`) and three more NPlayerTargeting sites (0x008044C6, 0x00804615, 0x00804C94). The element is the 28-byte
//   NPlayerTargeting::CTargetPoint of the landed __uninitialized_copy 0x00806C00. The catalog's "Vector_Insert_Range" is
//   descriptive.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy(first, last, result, const __false_type&) 0x00806C00 (__fastcall,
//   both copies out of line), CTargetPoint(const CTargetPoint&) 0x00806AE0 (out of line: the fill_len == 1 _Construct),
//   __uninitialized_fill_n(first, n, x, const __false_type&) 0x00806C80 (__fastcall), ~CBaseIntelligentPointer
//   0x00A01C10 (the implicit ~CTargetPoint: PThing's base destructor, called directly), free 0x00BFEA14.
// Layout (Ego_r.pdb): CTargetPoint = PThing CIntelligentPointer<CThing> +0, Index +8, TargetingPosition C3DVector +0xC,
//   FrameRejected +0x18.
// Shape: STLport 4.6 `_M_insert_overflow` verbatim (`(max)` by reference, the old size in the `push ecx` word, the new
//   block on the dead fill_len slot, the tags and the saved finish of the _Destroy loop on the dead atend slot); the
//   two out-of-line helpers are same-TU `auto_inline(off)` + noinline template bodies (declared-only, VC7.1 gives the
//   new block its own frame word).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/NPlayerTargeting.h"
typedef NPlayerTargeting::CTargetPoint TTargetPoint;
template void std::vector<TTargetPoint>::_M_insert_overflow(TTargetPoint*, const TTargetPoint&, const std::__false_type&, unsigned int, bool);
