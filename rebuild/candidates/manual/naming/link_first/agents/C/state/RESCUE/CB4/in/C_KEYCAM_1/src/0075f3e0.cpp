// std::__uninitialized_copy<CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*>(...) -- STLport 4.6 _uninitialized.h
// Leaf: ??$__uninitialized_copy@PAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@@std@@YIPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075F3E0, 46 bytes, `ret 8`; `__fastcall`. Callee: the copy constructor 0x0075F1F0. Called by _M_insert_overflow 0x0075F860.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "engine/CTCCameraPointScriptedSpline.h"

template CTCCameraPointScriptedSpline::CKeyCamera* std::__uninitialized_copy<CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*>(CTCCameraPointScriptedSpline::CKeyCamera*,
    CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, const std::__false_type&);
