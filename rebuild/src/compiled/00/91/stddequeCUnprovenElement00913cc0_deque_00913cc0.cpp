// std::deque<CBezierCurve>::~deque() -- STLport deque destructor: destroy every element, then free the node buffers and the map
// Leaf: ??1?$deque@VCBezierCurve@@V?$allocator@VCBezierCurve@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00913CC0, 150 bytes, thiscall, plain `ret`.
// Identity (FableWin.pdb ??1?$deque@VCBezierCurve@@V?$allocator@VCBezierCurve@@@std@@@std@@QAE@XZ): its caller is
//   CAIStateGroup_FlyingThingBase::AIAction_RandomFlyToPos 0x009130D0 (a local deque<CBezierCurve> pretty_path), which spells
//   this destructor and emits the same pick-any copy.
// Callees: __destroy_aux(first, last, const __false_type&) 0x00913930 (__fastcall: the two 16-byte iterators by value, the tag
//   in ecx), _Deque_base::_M_destroy_nodes 0x00913690, free 0x00BFEA14.
// Shape: STLport 4.6 `~deque() { _Destroy(_M_start, _M_finish); }` with the inline ~_Deque_base, from stlport/fable_deque.h
//   under the STLport opt-ins 0x009130D0 uses, so this row's COMDAT (the home; a template member is pick-any) is comdat_cmp
//   IDENTICAL to the caller's copy.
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
template std::deque<CBezierCurve>::~deque();
