// std::vector::_M_insert_overflow(CKeyCamera* position, const CKeyCamera& x, const __false_type&, unsigned int fill_len, bool atend) -- grow the scripted-camera key vector and insert fill_len copies of x
// Leaf: ?_M_insert_overflow@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@IAEXPAVCKeyCamera@CTCCameraPointScriptedSpline@@ABV34@ABU__false_type@2@I_N@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075F860, 281 bytes, `ret 0x14`.
// Label correction: catalog "Vector_InsertRange_CopyFill" -> STLport 4.x vector<CKeyCamera>::_M_insert_overflow (the
//   landed vector<CKeyCamera>::insert 0x0075FAE0 and push_back 0x0075FAA0 call it; 56-byte element: 0x92492493 /
//   `add edx,ecx ; sar edx,5`, `imul 38h`).
// Element: CKeyCamera (Ego_r.pdb, 56 bytes) with its out-of-line copy constructor 0x0075F1F0; the implicit destructor
//   is EventName's ~CCharString 0x0099EAE0 (+0x30).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, CKeyCamera::CKeyCamera(const CKeyCamera&) 0x0075F1F0, the tail
//   __uninitialized_copy 0x0075F3E0, ~CCharString 0x0099EAE0.
// Shape: STLport `_M_insert_overflow` with inline helpers: as in 0x00720F40 VC7.1 inlines the head
//   __uninitialized_copy and the __uninitialized_fill_n (placement copy-constructor calls behind their null tests) but
//   keeps the tail copy out of line; _M_clear's __destroy_aux loop is inlined (EventName's destructor per element),
//   then free and _M_set.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"

typedef CTCCameraPointScriptedSpline::CKeyCamera TKeyCamera;
template void std::vector<TKeyCamera>::_M_insert_overflow(TKeyCamera*, const TKeyCamera&, const std::__false_type&, unsigned int, bool);
