// std::vector<CKeyCamera>::insert(CKeyCamera* position, const CKeyCamera& x) -- STLport single-element insert of a scripted-camera key: construct at the end, or shift the tail up one slot and assign x into position, or grow; return the iterator at the insert index
// Leaf: ?insert@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@QAEPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV34@ABV34@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075FAE0, 230 bytes (+int3 pad to 240), thiscall `ret 8`, the iterator (a plain pointer)
//   returned in eax.
// Caller: CLipSyncDataBank::Close-labelled 0x0075E460 (call site 0x0075E49C; the landed CLipSyncDataBank::InsertSample
//   twin 0x0075E460 sits in the CTCCameraPointScriptedSpline key-camera TU).
// Callees: CKeyCamera copy constructor 0x0075F1F0 (three sites: end construct, back-element construct, the x_copy
//   local), __copy_backward 0x0075F0E0 (first, last, result, random_access_iterator_tag&, null distance),
//   CKeyCamera::operator= 0x0075EF00, ~CCharString 0x0099EAE0 (x_copy's EventName: the implicit ~CKeyCamera),
//   _M_insert_overflow(pos, x, __false_type&, 1, false) 0x0075F860.
// Identity: the 0x38 stride (`imul 92492493h` + `sar edx,5`) and every callee are the landed CKeyCamera vector helpers
//   (CKeyCamera from Ego_r.pdb, 56 bytes, EventName +0x30).
// Shape: STLport 4.x `vector::insert(position, x)` verbatim: n = position - begin() first; room: at end ->
//   `_Construct(_M_finish, x)`, else `_Construct(_M_finish, *(_M_finish - 1))`, `_Tp x_copy = x`,
//   `__copy_backward_ptrs(position, _M_finish - 2, _M_finish - 1, __false_type)` (inline, forwarding to the
//   out-of-line __copy_backward with a fresh tag homed in the dead `x` slot), `*position = x_copy`; no room ->
//   `_M_insert_overflow(position, x, __false_type(), 1UL)`; then `return begin() + n` duplicated into each tail.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"

typedef CTCCameraPointScriptedSpline::CKeyCamera TKeyCamera;
template std::vector<TKeyCamera>::iterator std::vector<TKeyCamera>::insert(std::vector<TKeyCamera>::iterator, const TKeyCamera&);
