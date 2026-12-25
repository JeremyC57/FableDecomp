// std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::insert(iterator, const CKeyCamera&) -- STLport 4.6 _vector.h
// Leaf: ?insert@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@QAEPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV34@ABV34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075FAE0, 230 bytes, `ret 8`. Callees: the copy constructor 0x0075F1F0, __copy_backward 0x0075F0E0, operator= 0x0075EF00, ~CCharString 0x0099EAE0, _M_insert_overflow
//   0x0075F860. Called by EditUpdateInsert 0x0075E460 on the member KeyCameras.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "engine/CTCCameraPointScriptedSpline.h"

template CTCCameraPointScriptedSpline::CKeyCamera* std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::insert(CTCCameraPointScriptedSpline::CKeyCamera*,
    const CTCCameraPointScriptedSpline::CKeyCamera&);
