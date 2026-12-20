// std::deque<CBezierCurve>::_M_push_back_aux_v(const CBezierCurve& t) -- STLport 4.6 push_back slow path: reserve a map slot at the back,
//   allocate the next node, copy-construct the curve at the old finish, step finish into the new node
// Leaf: ?_M_push_back_aux_v@?$deque@VCBezierCurve@@V?$allocator@VCBezierCurve@@@std@@@std@@IAEXABVCBezierCurve@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00913D60, 272 bytes (+ int3 padding), thiscall `ret 4`.
// Callees: deque::_M_reallocate_map(nodes_to_add, add_at_front) 0x00913A80, malloc 0x00BFEA0E.
// Identity (STLport 4.6 _deque.c deque<_Tp, _Alloc>::_M_push_back_aux_v, protected; no PDB name set holds a STLport deque member, so the
//   spelling is the std one its callers use): its callers CAIStateGroup_FlyingThingBase::AddRandomBezierCurveToPath 0x00912840,
//   CalculatePrettyPath 0x00912BA0, AIAction_RandomFlyToPos 0x009130D0 and deque::push_back 0x00913E70 spell this instance; the first
//   three emit it as a pick-any COMDAT of their own.
// Shape: stlport/fable_deque.h (FABLE_STLPORT_DEQUE_PUSH_BACK_AUX_NOINLINE) under the STLport opt-ins of 0x009130D0, with the
//   __fastcall _Construct (FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL; the CBezierCurve specialisation 0x009130D0 spells, the 48-byte copy
//   expanded in place). Explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL to the three callers' copies.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_STLPORT_DEQUE_PUSH_BACK_AUX_NOINLINE
#define FABLE_RETAIL_STLP_DEQUE_CLEAR
#define FABLE_RETAIL_STLP_DEQUE_PASS22_POP
#define FABLE_RETAIL_STLP_DEQUE_MSUBTRACT_BODY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CBEZIERCURVE
#include "engine/C3DVector.h"
#include "engine/CBezierCurve.h"
#include "stlport/fable_deque.h"
namespace std {
template<> FABLE_FORCEINLINE void FABLE_FASTCALL _Construct<CBezierCurve,CBezierCurve>(CBezierCurve* p,const CBezierCurve& v) { new(p) CBezierCurve(v); }
}
template void std::deque<CBezierCurve>::_M_push_back_aux_v(const CBezierCurve&);
