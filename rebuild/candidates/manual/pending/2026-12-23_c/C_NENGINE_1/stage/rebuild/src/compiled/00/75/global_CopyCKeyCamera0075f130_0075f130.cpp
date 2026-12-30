// std::__copy(CKeyCamera* first, CKeyCamera* last, CKeyCamera* result, const random_access_iterator_tag&, int*) -- STLport 4.6: counted forward assignment of the 56-byte keys, returns the end of the written range
// Leaf: ??$__copy@PAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@H@std@@YIPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F130, 71 bytes, __fastcall `ret 0Ch` (first in ecx, last in edx; result, the tag reference and the null
//   distance pointer on the stack).
// Name: STLport's helper on the element that Ego_d.pdb and FableWin.pdb name; in no PDB. Called at 0x0075E3C0, 0x0075F3BC and 0x0075F48A, in functions
//   that are no rows yet.
// Callee: CKeyCamera::operator= 0x0075EF00.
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
template CTCCameraPointScriptedSpline::CKeyCamera* __fastcall std::__copy(CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, CTCCameraPointScriptedSpline::CKeyCamera*, const std::random_access_iterator_tag&, int*);
