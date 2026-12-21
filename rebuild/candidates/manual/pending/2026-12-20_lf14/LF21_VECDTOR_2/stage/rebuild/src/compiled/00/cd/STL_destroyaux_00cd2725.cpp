// std::__destroy_aux<CScriptGameResourceObjectScriptedThingBase*>(first, last, const __false_type&) -- STLport range destructor: run the
//   virtual destructor of each 0x10-byte scripted-thing handle in [first, last)
// Leaf: ??$__destroy_aux@PAVCScriptGameResourceObjectScriptedThingBase@@@std@@YIXPAVCScriptGameResourceObjectScriptedThingBase@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2725, 28 bytes, size-optimised TU, /Gr `__fastcall` (first in ecx, last in edx, the tag
//   by reference on the stack), `ret 4`: `mov eax,[esi] ; push 0 ; mov ecx,esi ; call [eax] ; add esi,10h` per element.
// Identity (LF21; was the row-local ??$__destroy_aux@PAVCScriptRecord16@@@std@@YIXPAVCScriptRecord16@@0ABU__false_type@0@@Z, which nothing else
//   defines or binds): the landed vector<CScriptGameResourceObjectScriptedThingBase>::erase 0x00CD3228 (compiled from the shared headers) binds
//   this spelling here, and the ~vector 0x00CD319B (this kit; Ego_r.pdb + FableWin.pdb) calls it. The stride 0x10 and the slot-0 virtual call
//   are the shared header's class (0x10 bytes, implicit virtual destructor). Body unique in .text (identscan). STLport template instance name:
//   no PDB set holds it (Ego_r / FableWin are Dinkumware builds), so it is listed in descriptive_names (one-source:caller-binding).
// Shape: the shared stlport/fable_containers.h body in the /Gr __fastcall convention (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL, the landed
//   0x005BBF80 form), explicitly instantiated.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#pragma optimize("s", on)

template void __fastcall std::__destroy_aux<CScriptGameResourceObjectScriptedThingBase*>(CScriptGameResourceObjectScriptedThingBase* first, CScriptGameResourceObjectScriptedThingBase* last, const std::__false_type&);
