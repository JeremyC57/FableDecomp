// std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::push_back(const CKeyCamera&) -- copy-construct the key at the end when there is room, else grow by one
// Leaf: ?push_back@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@QAEXABVCKeyCamera@CTCCameraPointScriptedSpline@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075FAA0, 59 bytes.
// Callees: CKeyCamera copy constructor 0x0075F1F0, _M_insert_overflow 0x0075F860 (one element, at the end; its empty __false_type tag is homed in the
//   dead argument slot).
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

template void std::vector<CTCCameraPointScriptedSpline::CKeyCamera>::push_back(const CTCCameraPointScriptedSpline::CKeyCamera&);
