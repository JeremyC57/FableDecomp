// std::__copy_backward(CKeyCamera* first, CKeyCamera* last, CKeyCamera* result, std::random_access_iterator_tag const&, int*) -- STLport 4.6 _algobase.h: random-access counted backward copy `for (n = last - first; n > 0; --n) *--result = *--last`, return the moved-back result
// Leaf: ??$__copy_backward@PAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@H@std@@YIPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075F0E0, 72 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 0xc`.
// Identity: caller 0075fae0 std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::insert; callee 0075ef00 CTCCameraPointScriptedSpline::CKeyCamera::operator=
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CKeyCamera.
// Flags: /Gr
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"

template CTCCameraPointScriptedSpline::CKeyCamera* std::__copy_backward<CTCCameraPointScriptedSpline::CKeyCamera*,CTCCameraPointScriptedSpline::CKeyCamera*,int >(CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, std::random_access_iterator_tag const&, int*);
