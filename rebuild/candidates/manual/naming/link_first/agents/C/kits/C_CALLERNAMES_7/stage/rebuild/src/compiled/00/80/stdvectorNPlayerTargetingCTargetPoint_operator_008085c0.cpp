// std::vector<CTargetPoint>::operator=(const vector& x) -- STLport copy assignment of a player-targeting candidate vector (28-byte {PThing, Index, TargetingPosition, FrameRejected} entries): reallocate and copy-construct when x outgrows the capacity, else assign over the live prefix (destroying the surplus) or assign the prefix and copy-construct the tail
// Leaf: ??4?$vector@VCTargetPoint@NPlayerTargeting@@V?$allocator@VCTargetPoint@NPlayerTargeting@@@std@@@std@@QAEAAV01@ABV01@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008085C0, 325 bytes, thiscall, `ret 4`.
// Identity (sweep2, 2026-10-25): 28-byte stride (`imul 0x92492493`, /0x1C); the element helpers copy a
//   CIntelligentPointer<CThing> at +0 (vptr 0x01238C6C + pointer, 0x00A01B10/0x00A01B50/0x00A01B90) and five dwords
//   +8..+0x18 = Ego_r.pdb NPlayerTargeting::CTargetPoint {CIntelligentPointer<CThing> PThing, long Index, C3DVector
//   TargetingPosition, long FrameRejected}, 28 bytes; all four callers are in the player-targeting update 0x00804020.
//   Ego_r.pdb name set: ??4?$vector@VCTargetPoint@NPlayerTargeting@@V?$allocator@VCTargetPoint@NPlayerTargeting@@@std@@@std@@QAEAAV01@ABV01@@Z.
//   The landed name CCombatWheel_AssignFrom was propagated; the model was a nested VectorAssignment_008085c0::std over
//   `unsigned[7]` (owner 2026-10-25: top-level std).
// Callees: __uninitialized_copy @ 0x00807980, __copy @ 0x00806EA0, _Destroy @ 0x004DFBC6, _M_clear @ 0x00808580, malloc @ 0x00BFEA0E.
// Shape: STLport 4.6 vector::operator= over a class element (__type_traits all __false_type): _M_allocate_and_copy
//   inlined (allocate + __uninitialized_copy), __copy_ptrs inlined to its random-access __copy call. __copy and
//   __uninitialized_copy carry same-TU __declspec(noinline) stand-in bodies (retail's are 0x00806EA0 / 0x00807980):
//   with declarations only, VC7.1 gives the iterator tag its own frame byte where retail reuses x's dead argument slot.
#define FABLE_RETAIL_C3DVECTOR
#include "rebuild_abi.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_DESTROY_RANGE_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/NPlayerTargeting.h"
typedef NPlayerTargeting::CTargetPoint TTargetPoint;
template std::vector<TTargetPoint>& std::vector<TTargetPoint>::operator=(const std::vector<TTargetPoint>&);
