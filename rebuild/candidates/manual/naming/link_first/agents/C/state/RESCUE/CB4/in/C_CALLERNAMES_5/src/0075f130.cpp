// std::__copy(CKeyCamera* first, CKeyCamera* last, CKeyCamera* result, const std::random_access_iterator_tag&, int*), CTCCameraPointScriptedSpline::CKeyCamera -- counted forward assignment of 56-byte elements, returns the advanced result
// Leaf: ??$__copy@PAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@H@std@@YIPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F130, length 71 bytes (+ int3 padding), `ret 0Ch`.
// Callees: CKeyCamera::operator= @ 0x0075EF00.
// Shape: STLport 4.x `__copy(first, last, result, const random_access_iterator_tag&, _Distance*)` -- the signed element
// count `last - first` is computed once (imul 0x92492493 ; add ; sar 5 (/56)), then one out-of-line assignment per element (`push esi ; mov ecx,edi ; call`),
// both pointers stepped by 0x38; the advanced result is returned (the untouched result for an empty range).
// /Gr algorithm TU: __fastcall, first in ecx, last in edx, result + the tag reference + the null distance pointer on
// the stack (callers push `0`, `lea` of a dead slot, result).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"

template CTCCameraPointScriptedSpline::CKeyCamera* __fastcall std::__copy<CTCCameraPointScriptedSpline::CKeyCamera*,CTCCameraPointScriptedSpline::CKeyCamera*,int >(CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, const std::random_access_iterator_tag&, int*);
