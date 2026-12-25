// std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::push_back(const CKeyCamera&) -- STLport 4.6 _vector.h
// Leaf: ?push_back@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@QAEXABVCKeyCamera@CTCCameraPointScriptedSpline@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075FAA0, 59 bytes, `ret 4`. Callees: the copy constructor 0x0075F1F0, _M_insert_overflow 0x0075F860.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "engine/CTCCameraPointScriptedSpline.h"

template void std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::push_back(const CTCCameraPointScriptedSpline::CKeyCamera&);
