// std::__copy<CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, int>(...) -- STLport 4.6 _algobase.h, random access
// Leaf: ??$__copy@PAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@H@std@@YIPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075F130, 71 bytes, `ret 0Ch`; `__fastcall`. Callee: CKeyCamera::operator= 0x0075EF00.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "engine/CTCCameraPointScriptedSpline.h"

template CTCCameraPointScriptedSpline::CKeyCamera* std::__copy<CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, int>(CTCCameraPointScriptedSpline::CKeyCamera*,
    CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, const std::random_access_iterator_tag&, int*);
