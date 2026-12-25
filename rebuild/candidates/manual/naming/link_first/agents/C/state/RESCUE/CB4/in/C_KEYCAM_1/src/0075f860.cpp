// std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::_M_insert_overflow(...) -- STLport 4.6 _vector.h
// Leaf: ?_M_insert_overflow@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@IAEXPAVCKeyCamera@CTCCameraPointScriptedSpline@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075F860, 281 bytes, `ret 14h`. Callees: malloc, free, the copy constructor 0x0075F1F0, __uninitialized_copy 0x0075F3E0 (the tail), ~CCharString 0x0099EAE0.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "engine/CTCCameraPointScriptedSpline.h"

template void std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::_M_insert_overflow(CTCCameraPointScriptedSpline::CKeyCamera*, const CTCCameraPointScriptedSpline::CKeyCamera&,
    const std::__false_type&, unsigned int, bool);
