// std::__copy_backward_ptrs(first, last, result, const __false_type&) over CScriptGameResourceObjectScriptedThingBase -- the non-trivial-assignment path: forward to the random-access __copy_backward with a distance pointer of 0
// Leaf: ??$__copy_backward_ptrs@PAVCScriptGameResourceObjectScriptedThingBase@@PAV1@@std@@YIPAVCScriptGameResourceObjectScriptedThingBase@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD3119, 21 bytes, __fastcall (first ecx and last edx pass straight through; result and the tag on the stack), `ret 8`; size
//   mode with a frame pointer. No direct caller.
// Identity: the only callee is __copy_backward<CScriptGameResourceObjectScriptedThingBase*, .., int> 0x00CD2C7C (landed under this element); the form and the name are those of the
//   landed STLport 4.6 row 0x0048563D (__copy_backward_ptrs<CDateAndTime*, ..>).
// Shape: the empty random_access_iterator_tag temporary lives in the high byte of the dead tag slot (`lea eax,[ebp+0Bh]`).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
typedef CScriptGameResourceObjectScriptedThingBase* TIter;
template TIter FABLE_FASTCALL std::__copy_backward_ptrs<TIter, TIter>(TIter, TIter, TIter, const std::__false_type&);
#ifdef _MSC_VER
#pragma optimize("y", on)                            // the copy of the loop, written at the end of the file, has no frame pointer in Fable.exe
#endif
